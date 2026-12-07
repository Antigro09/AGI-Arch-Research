"""Single-opening amended F4 benchmark. Run from the AGI project root."""
import argparse
import base64
from collections import Counter
from contextlib import ExitStack
from datetime import datetime, timezone
import functools
import gzip
import hashlib
import json
import platform
import resource
import subprocess
import time
from pathlib import Path

from cohort import ARMS, COUNT, HERE, ORIGINAL, START, PILOT_START, conditions, make_layout, world
import run as original
from perception import Encoder
from policy import Native, pack_request
from contender import proposal_tree

ROOT = HERE.parents[1]
SEED = ROOT / ".lake/f4-amend-custody/one.bin"
BINARY = ROOT / ".lake/f4tree/bin/f4tree"
READ = original.read
SAVE = original.save
DIGEST = original.sha

class Gate(Native):
    def __init__(self, audit=False):
        command = [str(BINARY), "--audit"] if audit else [str(BINARY)]
        self.child = subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                      text=True, bufsize=1)
        self.cache = {}
        self.input_bytes = self.output_bytes = 0

def proposed_observation(pub, arm):
    if arm == "no_source":
        return dict(pub, losses=pub["source_losses"])
    if arm == "ungrouped":
        return dict(pub, groups=[[i] for i in range(len(pub["expected"][0]))])
    return pub

def decide(pub, hidden, arm, learned, confidence, family, fit, budget, legacy, gate, selection):
    if arm not in ("native", "ungrouped", "no_source", "oracle_symbols", "unshielded"):
        return original.score(pub, hidden, "native" if arm=="original" else arm, learned,
                              confidence, family, fit, budget, legacy)
    symbols = hidden["oracle_symbols"] if arm == "oracle_symbols" else learned
    observed = proposed_observation(pub, arm)
    public_request = pack_request(observed, symbols, budget, "native")
    # The proposer sees the public packet and public episode clock only.
    variant = selection["unshielded"] if arm=="unshielded" else selection["variant"]
    proposal = proposal_tree(observed, symbols, family, fit, budget, max(pub["sensor_ticks"]), variant)
    verified = gate.lookup(dict(public_request, replyCount=1, plan=proposal))
    base = legacy.lookup(public_request)
    if verified["certificate"] != base["certificate"] or verified["candidates"] != base["candidates"]:
        raise ValueError("gate and original public certificate disagree")
    plan = proposal if arm=="unshielded" else verified["plan"]
    node = plan
    trace = []
    uses = Counter()
    spend = 0
    while "ask" in node:
        q = node["ask"]
        if q not in pub["legal"] or len(trace)>=pub["erase_cap"]+1:
            raise ValueError("illegal attempted contact")
        price = pub["prices"][q]
        spend += price
        if spend>budget:
            raise ValueError("tree exceeded budget")
        slot = uses[q]
        uses[q] += 1
        channel = hidden["channels"][q]
        delivered = channel["tape"][slot]
        payload = channel["payload"] if delivered else None
        trace.append(dict(q=q, slot=slot, delivered=delivered, payload=payload, price=price))
        node = node["replies"][payload] if delivered else node["erased"]
    action = node["act"]
    truth = hidden["truth"]
    if action not in range(len(pub["losses"][0])):
        raise ValueError("illegal terminal action")
    regret = pub["losses"][truth][action]
    excluded = truth not in verified["candidates"]
    corrupt = any(hidden["channels"][q]["payload"]!=pub["replies"][truth][q] for q in pub["legal"])
    unavailable = any(not any(hidden["channels"][q]["tape"][:pub["erase_cap"]+1]) for q in pub["legal"])
    violation = excluded or corrupt or unavailable
    if arm in ("native","oracle_symbols","ungrouped") and not violation and regret+spend>base["certificate"]:
        raise ValueError("native certificate violated")
    scale = max(max(r) for r in pub["losses"])
    return dict(symbols=symbols,confidence=confidence,requests=trace,action=action,attempts=len(trace),
                spend=spend,regret=regret,normalized=(regret+spend)/scale,
                absolute=regret+9-pub["losses"][truth][0],wrong=int(regret>0),
                wrong_commitment=int(action!=0 and regret>0),coverage=int(action!=0),scale=scale,
                excluded=excluded,corrupt_payload=corrupt,unavailable=unavailable,violation=violation,
                certificate=base["certificate"],passive_risk=base["passive"],candidates=base["candidates"],
                fallback=base["fallback"],choice=base["choice"],afterReply=base["afterReply"],
                budget=budget,budget_after=budget-spend,proposal=proposal,selected_plan=plan,
                accepted=verified["accepted"],treeRisk=verified["treeRisk"])

def manifests():
    fields = ("geometry_sha256","generator_id","asset_alias_sha256","mechanic_instance_sha256")
    known = {f:set() for f in fields}
    def collect(obj):
        if isinstance(obj,dict):
            for f in fields:
                if isinstance(obj.get(f),str):
                    known[f].add(obj[f])
            for v in obj.values():
                collect(v)
        elif isinstance(obj,list):
            for v in obj:
                collect(v)
    for name in ("encoder_pilot_v1.json","CONTROL_FIT.json"):
        collect(READ(ORIGINAL/name))
    for old in ("public_pilot","official"):
        with gzip.open(ORIGINAL/old/"layouts.jsonl.gz","rt") as f:
            for line in f: collect(json.loads(line))
    return known

def run(folder, key, pilot):
    model = Encoder.load()
    fit = READ(ORIGINAL/"CONTROL_FIT.json")
    selection = READ(HERE/"SELECTION.json")
    @functools.lru_cache(maxsize=8192)
    def infer(rgb,prev,messages,previous):
        return model.predict(dict(rgb=rgb,prev_rgb=prev,messages=messages,prev_messages=previous))
    known = manifests()
    if not pilot:
        with gzip.open(HERE/"pilot/layouts.jsonl.gz","rt") as stream:
            for line in stream:
                item=json.loads(line)
                for field in known:
                    known[field].add(item[field])
    seen = set()
    frames = set()
    counts = Counter()
    start = time.monotonic()
    with ExitStack() as stack:
        legacy, gate = Native(), Gate()
        stack.callback(legacy.close)
        stack.callback(gate.close)
        def writer(name):
            f = stack.enter_context(gzip.open(folder/(name+".jsonl.gz"),"xt",compresslevel=3))
            return lambda obj:f.write(json.dumps(obj,separators=(",",":"))+"\n")
        case,frame,record=map(writer,("layouts","frames","decisions"))
        for family in world.FAMILIES:
            first = PILOT_START if pilot else START
            for idx in range(first, first+(3 if pilot else COUNT)):
                layout = make_layout(family,idx,key)
                item=layout.manifest()
                if any(item[f] in values for f,values in known.items()) or item["geometry_sha256"] in seen:
                    raise ValueError("development or within-test layout overlap")
                seen.add(item["geometry_sha256"])
                case(item)
                common=world.seed("d2-episode-v1",key,family,idx)
                for mech,sensor in conditions(idx):
                    for mode in ("same","closed"):
                        episodes={a:world.Episode(layout,common,mech,sensor) for a in ARMS}
                        budgets=dict.fromkeys(ARMS,8)
                        for t in range(4):
                            same=None
                            for arm in ARMS:
                                t0=time.perf_counter_ns()
                                ep=episodes[arm]
                                pub,obs=ep.observe()
                                labels,conf=infer(pub["rgb"],pub["prev_rgb"],tuple(pub["messages"]),tuple(pub["prev_messages"]))
                                t1=time.perf_counter_ns()
                                packet={k:v for k,v in pub.items() if k not in ("rgb","prev_rgb")}
                                for keyname in ("rgb","prev_rgb"):
                                    raw=pub[keyname]
                                    h=DIGEST(raw)
                                    packet[keyname+"_sha256"]=h
                                    if h not in frames:
                                        frames.add(h)
                                        frame(dict(sha256=h,data=base64.b64encode(raw).decode("ascii")))
                                if mode=="same":
                                    if same is not None and (packet,obs)!=same:
                                        raise ValueError("arms received different fixed opportunities")
                                    same=(packet,obs)
                                t2=time.perf_counter_ns()
                                result=decide(packet,obs,arm,labels,conf,family,fit,budgets[arm],legacy,gate,selection)
                                t3=time.perf_counter_ns()
                                budgets[arm]=result["budget_after"]
                                action=1+(t+idx)%3 if mode=="same" else result["action"]
                                ep.step(action)
                                record(dict(family=family,index=idx,episode_seed=common,mode=mode,mechanics=mech,
                                            sensors=sensor,arm=arm,tick=t,public=packet,audit=obs,
                                            learned_symbols=labels,advance=action,position_after=list(ep.here),
                                            wall_ns=time.perf_counter_ns()-t0,observe_and_infer_ns=t1-t0,
                                            policy_ns=t3-t2,**result))
                                counts["decisions"]+=1
                        counts["arm_episodes"]+=len(ARMS)
                counts["layouts"]+=1
    SAVE(folder/"execution.json",dict(public_pilot=pilot,counts=counts,wall_s=time.monotonic()-start,
         frame_count=len(frames),source_lock=None if pilot else DIGEST((HERE/"LOCK.json").read_bytes()),
         digests={p.name:DIGEST(p.read_bytes()) for p in folder.glob("*.gz")},
         native_distinct_requests=len(gate.cache),native_input_bytes=gate.input_bytes,native_output_bytes=gate.output_bytes,
         rss_native_units=resource.getrusage(resource.RUSAGE_SELF).ru_maxrss,platform=platform.platform()))
    print(dict(counts), flush=True)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("action",choices=("pilot","open"))
    args=ap.parse_args()
    pilot=args.action=="pilot"
    if not pilot:
        from freeze import verify
        verify()
    folder=HERE/("pilot" if pilot else "official")
    folder.mkdir(exist_ok=False)
    try:
        if pilot:
            key="public-amend-rehearsal-v1"
        else:
            raw=SEED.read_bytes()
            if len(raw)!=32 or DIGEST(raw)!=READ(HERE/"COMMITMENT.json")["sha256"]:
                raise ValueError("opening commitment mismatch")
            key=raw.hex()
            SAVE(folder/"opening.json",dict(seed_hex=key,opened_utc=datetime.now(timezone.utc).isoformat()))
        run(folder,key,pilot)
    except BaseException as exc:
        SAVE(folder/"failure.json",dict(reason=repr(exc)))
        raise

if __name__=="__main__":
    main()

