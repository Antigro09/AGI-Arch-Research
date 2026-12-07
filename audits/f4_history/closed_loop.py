"""Run temporal policies on action-dependent trajectories of the original D2 release."""
import gzip
import json
from collections import defaultdict
from fractions import Fraction
from pathlib import Path
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE/"method"))
import history
from history import D2, Memory
from perception import Encoder
from contender import request_tree
from development import realize
from policy import masses, pack_request
import world
sys.path.insert(0, str(history.ROOT))
from audits.f4_history.method.run import Gate

ARMS=("joint","history_aligned","history_certified")
PRIMARY=tuple((m,s) for m in ("familiar","changed") for s in ("fresh","stale"))

def read(p):return json.loads(p.read_bytes())

def archival_joint():
    answer={}
    with gzip.open(D2/"official/decisions.jsonl.gz","rt") as stream:
        for line in stream:
            r=json.loads(line)
            if r["arm"]=="joint" and r["mode"]=="closed" and (r["mechanics"],r["sensors"]) in PRIMARY:
                key=(r["family"],r["index"],r["mechanics"],r["sensors"],r["tick"])
                assert key not in answer
                answer[key]=r
    assert len(answer)==4800
    return answer

def evaluate(out):
    ref=archival_joint()
    training=read(HERE/"method/released_v1/training.json")
    fit=read(D2/"CONTROL_FIT.json")
    key=read(D2/"official/opening.json")["seed_hex"]
    encoder=Encoder.load()
    gate=Gate(history.ROOT/".lake/f4tree/bin/f4tree")
    counts=defaultdict(lambda:[Fraction(0)]*6)
    try:
        for family in world.FAMILIES:
            for i in range(100):
                room=world.make_layout("test",family,i,key)
                common=world.seed("d2-episode-v1",key,family,i)
                for rule,channel in PRIMARY:
                    for arm in ARMS:
                        sim=world.Episode(room,common,rule,channel)
                        memo=Memory(fit,training,arm) if arm!="joint" else None
                        budget=8
                        for t in range(4):
                            pub,env=sim.observe()
                            symbols,_=encoder.predict(pub)
                            if memo is not None:
                                assert budget==memo.budget
                                request,plan,ids,_=memo.choose(pub,symbols)
                            else:
                                request=pack_request(pub,symbols,budget,"native")
                                weights=masses(pub,symbols,fit,family,"joint")
                                plan=request_tree(request,weights,fit["availability"],t,4,"joint")
                            if arm=="history_certified":
                                limit,_=gate.check(request,plan)
                                assert env["truth"] in ids
                            # The audit keeps truth-indexed losses on the original 8-row table.
                            original=pack_request(pub,symbols,budget,"native")
                            scored=realize(original,plan,env)
                            action=scored["action"]
                            if arm=="history_certified":
                                assert scored["spend"]+scored["regret"]<=limit
                            if arm=="joint":
                                saved=ref[family,i,rule,channel,t]
                                paid=[[u["q"],u["payload"],u["price"]] for u in saved["requests"]]
                                assert saved["position_after"] is not None and pub["position"]==saved["public"]["position"]
                                assert symbols==saved["symbols"] and paid==scored["receipts"]
                                assert all(saved[k]==scored[k] for k in ("action","regret","spend","normalized"))
                            if memo is not None:
                                memo.finish(scored["receipts"])
                            budget-=scored["spend"]
                            assert budget>=0
                            before=sim.here
                            sim.step(action)
                            if arm=="joint": assert list(sim.here)==saved["position_after"]
                            scale=max(map(max,pub["losses"]))
                            values=(Fraction(scored["spend"]+scored["regret"],scale),
                                    int(scored["regret"]>0),int(action!=0),scored["spend"],
                                    len(scored["receipts"]),int(before!=sim.here))
                            target=counts[family,arm]
                            for j,x in enumerate(values):target[j]+=x
    finally:
        gate.close()
    metrics=("normalized","wrong","coverage","spend","attempts","movement")
    table={f:{a:dict(zip(metrics,(float(v/1600) for v in counts[f,a]))) for a in ARMS}
           for f in world.FAMILIES}
    receipt=dict(status="DEVELOPMENT",layouts=300,factorial_cells=4,arm_episodes=3600,
                 decisions=14400,archived_joint_decisions_matched=4800,source_split="original D2 release",
                 interpretation="Own closed-loop paths. Absolute model-based claims are restricted to realized contexts.",
                 levels=table)
    with out.open("x") as f:
        json.dump(receipt,f,indent=2,sort_keys=True);f.write("\n")
    print({f:{a:round(row["normalized"],5) for a,row in vals.items()} for f,vals in table.items()})

if __name__=="__main__":
    evaluate(HERE/"closed_loop.json")

