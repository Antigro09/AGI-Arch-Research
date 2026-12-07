"""Fit on the original public calibration and evaluate on the released development split."""
import argparse
from collections import Counter, defaultdict
from functools import lru_cache
import gzip
import hashlib
import json
from pathlib import Path
from statistics import mean, stdev
import subprocess

from history import HERE, D2, METHODS, AMEND, ROOT, Memory, align, read_masked, subset_codes, candidates
from fit_controls import public_stream
from perception import Encoder
from contender import original_contract
from development import realize, measure_tree
from policy import MATCHED, pack_request

BASES = ("native", *MATCHED)
PHASES = {("familiar","fresh"),("familiar","stale"),("changed","fresh"),("changed","stale")}
RAW = D2 / "official/decisions.jsonl.gz"

def save(path, value):
    with path.open("x") as f:
        json.dump(value,f,sort_keys=True,separators=(",",":"),allow_nan=False)
        f.write("\n")

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def fit_history():
    enc = Encoder.load()
    emission = {age:{str(mask):Counter() for mask in range(16)} for age in ("current","delayed")}
    refill = defaultdict(Counter)
    layouts = set()
    n = 0
    for layout, _, _, seq in public_stream(range(12)):
        family = layout.family
        layouts.add(layout.manifest()["generator_id"])
        pubs, truths = [], []
        for tick,(pub,env) in enumerate(seq):
            previous = truths[-1] if truths else None
            truth = env["truth"]
            if previous is not None and pubs[-1]["position"] != pub["position"]:
                consumed = family == "compound" and pub["previous_action"]==1 and previous%2
                if previous//4==0 or consumed:
                    refill[family]["rises"] += truth//4
                    refill[family]["observed"] += 1
            truths.append(truth)
            pubs.append(pub)
            symbols,_ = enc.predict(pub)
            expected = align(tick,pub["sensor_ticks"],pubs,truths)
            present,residual = read_masked(symbols,expected)
            age = "current" if pub["sensor_ticks"][0]==tick else "delayed"
            for mask in subset_codes(present):
                emission[age][str(mask)][str(residual & mask)]+=1
            n += 1
    for pairs in refill.values():
        pairs["probability"]=(1+pairs["rises"])/(2+pairs["observed"])
    return dict(emission=emission,refill=refill,training_layouts=sorted(layouts),training_opportunities=n)

class Gate:
    def __init__(self, binary):
        self.proc=subprocess.Popen([str(binary)],stdin=subprocess.PIPE,
                                   stdout=subprocess.PIPE,text=True,bufsize=1)
        self.n=0
    @lru_cache(maxsize=16384)
    def get(self,wire):
        self.proc.stdin.write(wire+"\n"); self.proc.stdin.flush()
        answer=json.loads(self.proc.stdout.readline())
        self.n+=1
        return answer
    def check(self,req,tree):
        answer=self.get(json.dumps(dict(req,replyCount=1,plan=tree),separators=(",",":")))
        candidates,bound,_=original_contract(req,1)
        risk=measure_tree(req,tree,candidates)
        if not (answer["accepted"] and answer["plan"]==tree and bound==answer["certificate"]
                and risk==answer["treeRisk"]):
            raise ValueError("public native plan or guarantee diverged")
        return bound,risk
    def close(self):
        self.proc.stdin.close()
        if self.proc.wait(timeout=10):
            raise RuntimeError("native gate failed")

def read_development():
    with gzip.open(RAW,"rt") as f:
        for line in f:
            r=json.loads(line)
            if r["arm"] in BASES and r["mode"]=="same" and (r["mechanics"],r["sensors"]) in PHASES:
                yield r

def summary(rows,clust,resources):
    levels={}
    paired={}
    for family in sorted({k[0] for k in clust}):
        levels[family]={}
        paired[family]={}
        for arm in (*BASES,*METHODS):
            blocks=[clust[family,i,arm] for i in range(100)]
            assert all(len(b)==16 for b in blocks)
            scores={k:mean(z[k] for b in blocks for z in b) for k in ("normalized","wrong","coverage")}
            levels[family][arm]=dict(**scores,**resources[family,arm])
        for arm in METHODS:
            paired[family][arm]={}
            for reference in (*BASES,"history_aligned"):
                delta={}
                for metric in ("normalized","wrong","coverage"):
                    sign=-1 if metric=="coverage" else 1
                    effects=[sign*(mean(z[metric] for z in clust[family,i,reference])-
                                   mean(z[metric] for z in clust[family,i,arm])) for i in range(100)]
                    m=mean(effects)
                    half=1.98421695*stdev(effects)/10
                    delta[metric]=dict(mean=m,lower=m-half,upper=m+half)
                paired[family][arm][reference]=delta
    return dict(status="DEVELOPMENT",levels=levels,paired_pointwise_t95=paired,decision_rows=rows)

def run(folder):
    if sha(RAW)!="72118659e8c575cf2d4c6aa3af0adfbb8cd26a198a9f46313a47be93c1c3813c":
        raise ValueError("wrong original release")
    folder.mkdir(exist_ok=False)
    timing=fit_history()
    save(folder/"training.json",timing)
    fit=json.loads((D2/"CONTROL_FIT.json").read_bytes())
    clust=defaultdict(list)
    resources=defaultdict(Counter)
    gate=Gate(ROOT/".lake/f4tree/bin/f4tree")
    history_gate=Gate(ROOT/".lake/f4history/bin/f4history")
    prev=None
    rows=0
    try:
        with gzip.open(folder/"traces.jsonl.gz","xt",compresslevel=5) as out:
            for r in read_development():
                f,i=r["family"],r["index"]
                group=(f,i,r["mechanics"],r["sensors"])
                arm=r["arm"]
                clust[f,i,arm].append({k:r[k] for k in ("normalized","wrong","coverage")})
                resources[f,arm].update(attempts=len(r["requests"]),spend=r["spend"])
                if arm!="native":
                    continue
                if group!=prev:
                    assert r["tick"]==0
                    memories={a:Memory(fit,timing,a) for a in METHODS}
                    prev=group
                pub=r["public"]
                learned=r["learned_symbols"]
                # The per-method support and all decisions are computed without private audit fields.
                for a,memory in memories.items():
                    req,tree,ids,fallback=memory.choose(pub,learned)
                    certified=a in ("history_certified","history_support_only")
                    if certified and r["tick"]:
                        previous_pub=memory.packets[-2]
                        hist_req=dict(prior=memory.checked_prior,receipts=memory.checked_receipts,
                                      family=f,rule=previous_pub["rule_card"][1],action=pub["previous_action"],
                                      moved=previous_pub["position"]!=pub["position"],current=candidates(pub,learned))
                        hist_ans=history_gate.get(json.dumps(hist_req,separators=(",",":")))
                        assert tuple(hist_ans["support"])==memory.support
                    bound,risk=gate.check(req,tree) if certified else (None,None)
                    # The external scoring/channel owner supplies outcomes only after committing to a tree.
                    actual=realize(pack_request(pub,learned,memory.budget,"native"),tree,r["audit"])
                    support=memory.support
                    truth_in=r["audit"]["truth"] in support
                    if certified and not r["violation"]:
                        assert truth_in and not fallback
                        assert actual["spend"]+actual["regret"]<=bound
                    left=memory.budget
                    memory.checked_prior=memory.hard
                    memory.checked_receipts=[[q,v] for q,v,_ in actual["receipts"]]
                    memory.finish(actual["receipts"])
                    clust[f,i,a].append({k:actual[k] for k in ("normalized","wrong","coverage")})
                    resources[f,a].update(attempts=len(actual["receipts"]),spend=actual["spend"],
                        truth_exclusions=int(not truth_in),fallbacks=int(fallback),native_checks=int(certified),
                        narrowed=int(len(support)<len(r["candidates"])),support_sum=len(support))
                    data=dict(key=(*group,r["tick"]),arm=a,request_rows=ids,support=support,
                              truth_in_support=truth_in,tree=tree,cert=bound,risk=risk,budget=left,**actual)
                    out.write(json.dumps(data,separators=(",",":"))+"\n")
                    rows+=1
    finally:
        gate.close()
        history_gate.close()
    result=summary(rows,clust,resources)
    result.update(native_distinct_requests=gate.n, native_distinct_history_transitions=history_gate.n,inputs={str(p.relative_to(ROOT)):sha(p) for p in
                  (RAW,D2/"CONTROL_FIT.json",D2/"encoder_v1.json",HERE/"history.py",HERE/"run.py",
                   HERE/"DESIGN.md",AMEND/"contender.py",ROOT/".lake/f4tree/bin/f4tree",ROOT/".lake/f4history/bin/f4history")},
                  training_hash=sha(folder/"training.json"))
    save(folder/"summary.json",result)
    print(json.dumps(result["levels"],sort_keys=True))
if __name__=="__main__":
    ap=argparse.ArgumentParser()
    ap.add_argument("folder",type=Path)
    run(ap.parse_args().folder)

