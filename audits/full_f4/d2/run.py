"""F4-D2 public pilot and single protected official execution."""
import argparse
import base64
import collections
from contextlib import ExitStack
from datetime import datetime, timezone
import functools
import gzip
import hashlib
import json
from pathlib import Path
import platform
import resource
import sys
import time

from perception import Encoder
from policy import ARMS, Native, Decision
from world import Episode, FAMILIES, CAL_KEY, make_layout, seed

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
HORIZON, BUDGET = 4, 8
N_LAYOUTS = 100
PRIMARY = [(m,s) for m in ("familiar","changed") for s in ("fresh","stale")]
STRESS = [("familiar","unregistered"),("familiar","alias"),("familiar","anchor"),
          ("double","fresh"),("double","joint")]


def sha(data):
    return hashlib.sha256(data).hexdigest()


def read(path):
    return json.loads(path.read_bytes())


def save(path, obj):
    with path.open("x") as f:
        json.dump(obj,f,sort_keys=True,indent=2)
        f.write("\n")


def sources():
    names = [
        "lakefile.f4.toml","lake-manifest.json","lean-toolchain",".lake/f4/bin/f4policy",
        "audits/full_f4/PROTOCOL_DRAFT.md","audits/full_f4/d1/SOURCE_LOCK.json",
        "audits/full_f4/formal/VERIFICATION.txt", "audits/full_f4/d1/official/replay.json",
    ]
    files = [ROOT/n for n in names]
    files += list((ROOT/"src").glob("F4*.lean")) + [ROOT/"src/Target.lean"]
    files += [HERE/n for n in ("run.py","policy.py","world.py","perception.py","encoder_v1.json",
              "train_encoder.py","fit_controls.py","CONTROL_FIT.json","encoder_pilot_v1.json",
              "analysis.py","replay.py","compare_stats.py","PROTOCOL.md","PERCEPTION.md",
              "COMMITMENT.json","locality.py","locality_public.json","PILOT_DECISION.json",
              "public_history/world_before_cross_lock.py","public_pilot/execution.json",
              "public_pilot/analysis.json","public_pilot/replay.json","public_pilot/statistical_replay.json",
              "public_pilot/layouts.jsonl.gz")]
    return {str(p.relative_to(ROOT)):sha(p.read_bytes()) for p in sorted(set(files))}


def score(pub, env, arm, learned, confidence, family, fit, budget, native):
    w = env["truth"]
    symbols = env["oracle_symbols"] if arm == "oracle_symbols" else learned
    # The policy receives a public packet. The channel and scorer alone retain w and tapes.
    planner = Decision(pub,symbols,family,fit,arm,budget,native)
    data = planner.base
    trace = []
    used = collections.Counter()
    if arm == "perfect":
        costs = pub["losses"][w]
        action = costs.index(min(costs))
    else:
        while True:
            op, val = planner.next()
            if op == "act":
                action = val
                break
            if val not in pub["legal"] or len(trace) >= pub["erase_cap"]+1:
                raise ValueError("illegal check or exhausted retry allowance")
            wire = env["channels"][val]
            t = used[val]
            used[val] += 1
            delivered = wire["tape"][t]
            payload = wire["payload"] if delivered else None
            # This return value is the entire observation exposed to the controller.
            planner.deliver(payload)
            trace.append(dict(q=val,slot=t,delivered=delivered,payload=payload,price=pub["prices"][val]))
    spend = sum(p["price"] for p in trace)
    if not 0 <= spend <= budget or spend != planner.spent:
        raise ValueError("invalid spend")
    regret = pub["losses"][w][action]
    excluded = w not in data["candidates"]
    corrupt = any(env["channels"][q]["payload"] != pub["replies"][w][q] for q in pub["legal"])
    unavailable = any(not any(env["channels"][q]["tape"][:pub["erase_cap"]+1]) for q in pub["legal"])
    violation = excluded or unavailable or corrupt
    if arm in ("native","oracle_symbols","ungrouped") and not violation and regret+spend > data["certificate"]:
        raise ValueError("in-contract native bound failure")
    scale = max(max(row) for row in pub["losses"])
    if not scale:
        raise ValueError("positive per-decision score scale required")
    if planner.bayes:
        planner.bayes.cache_clear()
        planner.bayes = None
    return dict(symbols=symbols,confidence=confidence,requests=trace,action=action,
                attempts=len(trace),spend=spend,regret=regret,normalized=(regret+spend)/scale,
                absolute=regret+9-pub["losses"][w][0],wrong=int(regret>0),
                wrong_commitment=int(action!=0 and regret>0),coverage=int(action!=0),
                scale=scale,excluded=excluded,corrupt_payload=corrupt,unavailable=unavailable,
                violation=violation,certificate=data["certificate"],passive_risk=data["passive"],
                candidates=data["candidates"],fallback=data["fallback"],choice=data["choice"],
                afterReply=data["afterReply"],budget=budget,budget_after=budget-spend)


def run(directory, split, key, indices, pilot):
    encoder = Encoder.load()
    fit = read(HERE/"CONTROL_FIT.json")
    native = Native()
    started = time.monotonic()
    counts = collections.Counter()
    public_manifest = read(HERE/"encoder_pilot_v1.json")
    fields = ("geometry_sha256","asset_alias_sha256","mechanic_instance_sha256","generator_id")
    # Some keys intentionally repeat within a split, e.g. room skins.
    old = {field:set() for field in fields}
    def index_manifests(value):
        if isinstance(value,dict):
            for field in fields:
                if field in value and isinstance(value[field],str):
                    old[field].add(value[field])
            for v in value.values():
                index_manifests(v)
        elif isinstance(value,list):
            for v in value:
                index_manifests(v)
    index_manifests(public_manifest)
    index_manifests(fit)
    if not pilot:
        with gzip.open(HERE/"public_pilot"/"layouts.jsonl.gz","rt") as stream:
            for line in stream:
                index_manifests(json.loads(line))
        if not all(old.values()):
            raise ValueError("incomplete known-data manifest")
    seen_frames = set()
    geometry = set()
    # Cache perception solely on the feature inputs actually consumed by the encoder.
    @functools.lru_cache(maxsize=8192)
    def infer(rgb,previous,messages,previous_messages):
        return encoder.predict(dict(rgb=rgb,prev_rgb=previous,messages=messages,prev_messages=previous_messages))

    with ExitStack() as stack:
        stack.callback(native.close)
        def writer(name):
            out = stack.enter_context(gzip.open(directory / (name+".jsonl.gz"),"xt",encoding="utf-8",compresslevel=3))
            return lambda obj: out.write(json.dumps(obj,separators=(",",":"))+"\n")
        emit, frame, layout_record = [writer(n) for n in ("decisions","frames","layouts")]
        def public_record(pub):
            record = {k:v for k,v in pub.items() if k not in ("rgb","prev_rgb")}
            for k in ("rgb","prev_rgb"):
                raster=pub[k]
                h=sha(raster)
                record[k+"_sha256"]=h
                if h not in seen_frames:
                    seen_frames.add(h)
                    frame(dict(sha256=h,data=base64.b64encode(raster).decode("ascii")))
            return record

        for fam in FAMILIES:
            for idx in indices:
                layout=make_layout(split,fam,idx,key)
                item=layout.manifest()
                if not pilot and any(item[f] in old[f] for f in fields):
                    raise ValueError("overlapping development and evaluation split: "+str(item))
                if item["geometry_sha256"] in geometry:
                    raise ValueError("duplicate canonical geometry inside run")
                geometry.add(item["geometry_sha256"])
                layout_record(item)
                common=seed("d2-episode-v1",key,fam,idx)
                conditions = ([("familiar","fresh"),("familiar","stale")] if pilot else PRIMARY)
                if not pilot and idx < 20:
                    conditions=conditions+STRESS
                for mech,sensor in conditions:
                    for mode in ("same","closed"):
                        bench = {arm:Episode(layout,common,mech,sensor) for arm in ARMS}
                        left = dict.fromkeys(ARMS,BUDGET)
                        for t in range(HORIZON):
                            same_ref=None
                            for arm in ARMS:
                                start=time.perf_counter_ns()
                                ep=bench[arm]
                                pub, private = ep.observe()
                                symbols,confidence=infer(pub["rgb"],pub["prev_rgb"],tuple(pub["messages"]),
                                                         tuple(pub["prev_messages"]))
                                encoded=time.perf_counter_ns()
                                shared=public_record(pub)
                                if mode=="same":
                                    if same_ref is None:
                                        same_ref=(shared,private)
                                    elif (shared,private)!=same_ref:
                                        raise ValueError("unequal paired decision opportunities")
                                policy_start=time.perf_counter_ns()
                                rez=score(pub,private,arm,symbols,confidence,fam,fit,left[arm],native)
                                policy_ns=time.perf_counter_ns()-policy_start
                                left[arm]=rez["budget_after"]
                                advance=1+(t+idx)%3 if mode=="same" else rez["action"]
                                ep.step(advance)
                                duration=time.perf_counter_ns()-start
                                emit(dict(family=fam,index=idx,episode_seed=common,mode=mode,mechanics=mech,
                                          sensors=sensor,arm=arm,tick=t,public=shared,audit=private,
                                          learned_symbols=symbols,advance=advance,position_after=list(ep.here),
                                          wall_ns=duration,observe_and_infer_ns=encoded-start,policy_ns=policy_ns,**rez))
                                counts["decisions"]+=1
                        counts["arm_episodes"]+=len(ARMS)
                counts["layouts"]+=1
    usage=resource.getrusage(resource.RUSAGE_SELF)
    native_usage=resource.getrusage(resource.RUSAGE_CHILDREN)
    result=dict(public_pilot=pilot,counts=counts,wall_s=time.monotonic()-started,
                max_process_rss_native_units=usage.ru_maxrss,
                max_child_rss_native_units=native_usage.ru_maxrss,platform=platform.platform(),
                cpu_s=usage.ru_utime+usage.ru_stime,child_cpu_s=native_usage.ru_utime+native_usage.ru_stime,
                frame_count=len(seen_frames),native_input_bytes=native.input_bytes,
                native_output_bytes=native.output_bytes,native_distinct_requests=len(native.cache),
                public_manifest_cardinalities={f:len(v) for f,v in old.items()},
                digests={p.name:sha(p.read_bytes()) for p in directory.glob("*.gz")})
    save(directory/"execution.json",result)
    print(json.dumps(result,sort_keys=True),flush=True)


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    mode=ap.add_mutually_exclusive_group(required=True)
    mode.add_argument("--pilot",action="store_true")
    mode.add_argument("--freeze",type=Path)
    mode.add_argument("--heldout",type=Path)
    ap.add_argument("--output",type=Path)
    ap.add_argument("--lock",type=Path)
    args=ap.parse_args()
    if args.freeze:
        save(args.freeze,sources())
        return
    if not args.output:
        ap.error("--output must be a new directory")
    if args.heldout:
        if not args.lock or read(args.lock)!=sources():
            raise ValueError("frozen sources or weights differ")
    args.output.mkdir(exist_ok=False)
    try:
        if args.heldout:
            opening=args.heldout.read_bytes()
            if len(opening)!=32 or sha(opening)!=read(HERE/"COMMITMENT.json")["seed_sha256"]:
                raise ValueError("commitment mismatch")
            save(args.output/"opening.json",{"seed_hex":opening.hex()})
            save(args.output/"source_lock.json",sources())
            run(args.output,"test",opening.hex(),range(N_LAYOUTS),False)
        else:
            run(args.output,"cal",CAL_KEY,range(16,24),True)
    except BaseException as exc:
        save(args.output/"failure.json",dict(reason=repr(exc),time=datetime.now(timezone.utc).isoformat()))
        raise


if __name__ == "__main__":
    main()
