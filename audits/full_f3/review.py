"""Independently replay the released F3 evidence without running or importing a learner."""
import argparse
from collections import Counter, defaultdict
import gzip
import hashlib
import hmac
import itertools
import json
from pathlib import Path


DIMS = [(5, 2, 2), (8, 3, 3), (12, 5, 4)]
WARM = {"native", "syndrome", "belief", "source_only"}
COLD = {"cold_grouped", "cold_truncated"}
HERE = Path(__file__).resolve().parent


def require(ok, message):
    if not ok:
        raise ValueError(message)


def reconstruct(seed, dims, index):
    a, k, c = dims
    def sample(tag, bound):
        for counter in itertools.count():
            message = "|".join(map(str, ("full-f3-v1", a, k, c, index, tag, counter)))
            value = int.from_bytes(hmac.new(seed, message.encode("ascii"), hashlib.sha256).digest(), "big")
            if value < 2**256 - 2**256 % bound:
                return value % bound

    def permutation(tag, items):
        result = list(items)
        for right in range(len(result) - 1, 0, -1):
            left = sample(f"{tag}-{right}", right + 1)
            result[left], result[right] = result[right], result[left]
        return result

    labels = permutation("labels", range(k))
    sig = permutation("signatures", range(2**c))[:k]
    members = list(range(k)) + [sample(f"extra-{i}", k) for i in range(a-k)]
    group = [labels[i] for i in permutation("actions", members)]
    return dict(labels=labels, signatures=sig, group=group, old=sample("old", 2**k))


def bit(word, i):
    return (word >> i) & 1


def expand(word, group):
    return sum(bit(word, g) << i for i, g in enumerate(group))


def reply(word, mask):
    return bin(word & mask).count("1") % 2


def review(directory, source_replay=None):
    text = lambda path: json.loads(path.read_text(encoding="utf-8"))
    summary = text(directory / "summary.json")
    stream = directory / "evidence.jsonl.gz"
    require(not summary["public_only"], "expected the held-out run")
    require(summary["failed_criteria"] == [], "frozen acceptance criteria failed")
    require(hashlib.sha256(stream.read_bytes()).hexdigest() == summary["evidence_sha256"], "raw digest")
    commitment = text(HERE / "COMMITMENT.json")
    lock = text(directory / "lock.json")
    require(text(directory / "commitment.json") == commitment and lock == text(HERE / "SOURCE_LOCK.json"),
            "source or custody lock changed")
    for name, sha in lock.items():
        require(hashlib.sha256((HERE.parents[1] / name).read_bytes()).hexdigest() == sha, name)
    seed = bytes.fromhex(text(directory / "opening.json")["seed_hex"])
    require(hashlib.sha256(seed).hexdigest() == commitment["seed_sha256"], "wrong opening")
    expected_sources = {(dims, j) for dims in DIMS for j in range(4)}
    sources, ambiguity, same, observed = set(), set(), set(), set()
    aggregates = defaultdict(Counter)
    ids = set()
    reacquired = []
    with gzip.open(stream, "rt", encoding="utf-8") as handle:
        for line in handle:
            record = json.loads(line)
            dims = a, k, c = tuple(record[name] for name in ("a", "k", "c"))
            j = record["j"]
            key = dims, j
            require(key in expected_sources, "unexpected dimensions or source")
            if record["kind"] == "source":
                require(key not in sources, "duplicate source")
                sources.add(key)
                s = reconstruct(seed, dims, j)
                require(record["latent"] == s, "seed or latent fixture mismatch")
                g, old = s["group"], s["old"]
                rows = [[bit(old, f), s["signatures"][f]] for f in g]
                ordered = list(dict.fromkeys(x[1] for x in rows))
                public_classes = [ordered.index(sig) for _, sig in rows]
                schedule = [[x, context, rows[x][0] if context is None else bit(rows[x][1], context)]
                            for x in range(a) for context in [None, *range(c)]]
                require(rows == record["public_rows"] and public_classes == record["class_by_action"]
                        and schedule == record["source_schedule"], "source acquisition")
                require(len(set(g)) == k == len(ordered), "source coverage and separation")
                active = key
                continue
            require(key == active, "noncontiguous source record")
            if record["kind"] == "ambiguity":
                require(key not in ambiguity, "duplicate ambiguity control")
                ambiguity.add(key)
                worlds = [expand(old, g), expand(old ^ (1 << s["labels"][0]), g)]
                masks = [0, 1 << g.index(s["labels"][0])]
                require(record["worlds"] == worlds and worlds[0] != worlds[1] and
                        record["probes"] == [dict(mask=m, replies=[reply(w,m) for w in worlds]) for m in masks]
                        and record["reference_probe_calls"] == 4, "ambiguity control")
                continue
            panel, idx = record["panel"], record["index"]
            if panel == "primary":
                require(0 <= idx <= k, "primary index")
                factors = old if idx == 0 else old ^ (1 << (idx-1))
            elif panel == "two_flip":
                require(idx == 0, "erroneous transfer index")
                factors = old ^ (1 << s["labels"][0]) ^ (1 << s["labels"][1])
            else:
                require(panel == "cold_all" and 0 <= idx < 2**k, "cold index")
                factors = idx
            truth = expand(factors, g)
            require((factors,truth) == (record["factor_bits"],record["truth"]), "hidden truth")
            index = key, panel, idx
            if record["kind"] == "same_observation":
                require(index not in same, "duplicate intervention control")
                same.add(index)
                x,y = record["actions"]
                require(0 <= x < y < a and g[x] == g[y] and record["replies"] == [bit(truth,x),bit(truth,y)]
                        and record["reference_probe_calls"] == 2, "same-observation control")
                if panel != "cold_all":
                    # Reacquire this episode's individual bits afresh from the
                    # released deterministic source, with no target-bit argument.
                    fresh_rows, calls = [], []
                    def query(action, context):
                        factor = s["group"][action]
                        response = (bit(s["old"],factor) if context is None else
                                    bit(s["signatures"][factor],context))
                        calls.append([action,context,response])
                        return response
                    for action in range(a):
                        previous = query(action,None)
                        row = sum(query(action,t) << t for t in range(c))
                        fresh_rows.append([previous,row])
                    require(fresh_rows == rows and len(calls) == a*(c+1), "reacquired public source")
                    reacquired.append(dict(dims=dims,source=j,panel=panel,index=idx,probes=calls,
                                           public_rows=fresh_rows))
                continue
            require(record["kind"] == "episode", "failed or unexpected record")
            arm = record["arm"]
            require(arm in (COLD if panel == "cold_all" else WARM), "wrong arm")
            require((index,arm) not in observed, "duplicate deployment")
            observed.add((index,arm))
            budget = k if arm == "cold_grouped" else k.bit_length()
            probes = record["probes"]
            require(record["target_budget"] == budget and len(probes) == record["target_probes"] <= budget,
                    "target spending")
            warm = arm in WARM
            initial = [f"{b} {sig}" for b,sig in fresh_rows] if warm else list(map(str,public_classes))
            answers = [str(reply(truth,mask)) for mask, _ in probes]
            require(all(0 <= m < 2**a and r == reply(truth,m) for m,r in probes), "target intervention")
            require(record["input_lines"] == initial + answers, "information boundary")
            guess = record["guess"]
            expected_wire = [f"PROBE {m}" for m,_ in probes] + [f"COMMIT {guess}"]
            require(expected_wire == record["output_lines"] and 0 <= guess < 2**a, "decision wire")
            require(record["input_wire_bytes"] == sum(len(x)+1 for x in initial+answers)
                    and record["output_wire_bytes"] == sum(len(x)+1 for x in expected_wire), "wire bytes")
            cost = a*(c+1) if warm else 0
            require(record["source_probes"] == cost == record["source_reply_bits"], "source spending")
            require(record["loss"] == int(guess != truth), "whole-word loss")
            if panel == "primary":
                require(record["loss"] == int(arm == "source_only" and idx > 0), "primary criterion")
            if arm == "cold_grouped":
                require(guess == truth and len(probes) == k, "full cold control")
            if arm == "source_only":
                require(guess == expand(old,g) and not probes, "source-only control")
            require(record["exit"] == 0 and record["cpu_limit_s"] == record["deadline_s"] == 5 and
                    0 < record["peak_rss_bytes"] <= record["rss_limit_bytes"] == 256*1024**2 and
                    record["wall_s"] <= 5, "common resource envelope")
            ids.add(record["pid"])
            totals = aggregates[f"{a}/{k}/{c}|{panel}|{arm}"]
            totals.update(deployments=1, loss=record["loss"], source_probes=cost, target_probes=len(probes))
            totals["max_target_probes"] = max(totals["max_target_probes"],len(probes))

    require(sources == expected_sources == ambiguity, "missing source")
    expected_episodes = set()
    for source in sources:
        (_,k,_),_ = source
        for panel, count in (("primary",k+1),("two_flip",1),("cold_all",2**k)):
            for idx in range(count):
                expected_episodes.add((source,panel,idx))
    require(same == expected_episodes, "missing paired control")
    require(observed == {(idx,arm) for idx in same for arm in (COLD if idx[1]=="cold_all" else WARM)},
            "incomplete or misweighted population")
    require(set(aggregates) == set(summary["aggregate"]), "aggregate keys")
    for key, totals in aggregates.items():
        require(all(summary["aggregate"][key][f] == v for f,v in totals.items()), "per-condition totals")
    for a,k,c in DIMS:
        if k.bit_length() < k:
            require(aggregates[f"{a}/{k}/{c}|cold_all|cold_truncated"]["loss"] > 0, "cold witness missing")
    require(len(observed) == summary["deployments"] and 4*len(sources)+2*len(same) == summary["control_probe_calls"],
            "total deployments or control probes")
    if source_replay:
        with source_replay.open("x",encoding="utf-8") as out:
            json.dump({"stage":"independent per-episode reacquisition after release",
                       "warm_episodes":len(reacquired),"calls":sum(len(s["probes"]) for s in reacquired),
                       "records":reacquired},out,separators=(",",":"))
            out.write("\n")
    return {"verified": True, "sources": len(sources), "deployments": len(observed), "distinct_pids": len(ids),
            "ambiguity_pairs": len(ambiguity), "same_observation_pairs": len(same),
            "evidence_sha256": summary["evidence_sha256"], "aggregate": aggregates}


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("directory", type=Path)
    cli.add_argument("--output", type=Path)
    cli.add_argument("--source-replay", type=Path, help="new file for individual per-episode source calls")
    args = cli.parse_args()
    result = review(args.directory,args.source_replay)
    if args.output:
        with args.output.open("x", encoding="utf-8") as out:
            json.dump(result,out,indent=2,sort_keys=True)
            out.write("\n")
    print("Independent F3 evidence replay passed:", result["sources"], "sources,", result["deployments"], "deployments.")
