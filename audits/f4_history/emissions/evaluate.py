"""Compare calibrated sensor-group likelihoods on the original released D2 opportunities."""
from collections import defaultdict
from fractions import Fraction
from hashlib import sha256
import gzip
import json
from pathlib import Path
import subprocess
import sys

from fit import D2, HERE, ROOT, weights

sys.path.insert(0,str(HERE.parent/"method"))
from history import allowed_transition, candidates, plan_for_support
from contender import request_tree
from policy import pack_request
from world import FAMILIES

ARMS = ("pooled", "aligned_groups", "aligned_certified")
CONTROLS = ("joint", "single", "independent", "passive", "always", "native")
METRICS = ("normalized","wrong","coverage","spend","checks")
SOURCE = D2/"official/decisions.jsonl.gz"

def pooled(pub, symbols, family, fit, data):
    w=[1+n for n in fit["by_family"][family]["prior"]]
    for group,slot,i in (("doorA",0 if symbols[0] is not None else 1,0),
                         ("doorB",2,1),("credential",3,2)):
        if symbols[slot] is None:
            continue
        # For an untimed comparator use a separately calibrated untimed error count.
        n,e=data["untimed"][group]
        p=(e+1)/(n+2)
        bit=symbols[slot]^pub["aliases"][slot]
        w=[x*(1-p if ((index>>i)&1)==bit else p) for index,x in enumerate(w)]
    return w

def source():
    episodes=defaultdict(dict)
    base=defaultdict(lambda:[Fraction(0)]*5)
    with gzip.open(SOURCE,"rt") as f:
        for line in f:
            r=json.loads(line)
            if (r["mode"]!="same" or r["sensors"] not in ("fresh","stale") or
                r["mechanics"] not in ("changed","familiar") or r["arm"] not in CONTROLS):
                continue
            key=r["family"],r["index"],r["mechanics"],r["sensors"]
            z=base[r["family"],r["arm"]]
            for i,v in enumerate((Fraction(r["regret"]+r["spend"],r["scale"]),r["wrong"],r["coverage"],r["spend"],r["attempts"])):
                z[i]+=v
            if r["arm"]=="native":
                assert r["tick"] not in episodes[key]
                episodes[key][r["tick"]]=r
    return episodes,base

def transact(plan,channels,legal,prices,budget):
    used=defaultdict(int)
    observed=[]
    while "ask" in plan:
        q=plan["ask"]
        assert q in legal and len(observed)<2
        i=used[q]; used[q]+=1
        delivered=channels[q]["tape"][i]
        val=channels[q]["payload"] if delivered else None
        observed.append((q,val,prices[q]))
        assert sum(x[2] for x in observed)<=budget
        plan=plan["replies"][val] if delivered else plan["erased"]
    return plan["act"],observed

def evaluate(episodes,counts,data,fit,gate):
    statistics=defaultdict(int)
    for key,steps in sorted(episodes.items()):
        family=key[0]
        assert set(steps)==set(range(4))
        for arm in ARMS:
            budget=8
            prior_support=tuple(range(8))
            history=[]
            previous=None
            for tick in range(4):
                row=steps[tick];pub=row["public"];symbols=row["symbols"]
                if arm=="pooled":
                    w=pooled(pub,symbols,family,fit,data)
                else:
                    w=weights(pub,symbols,history,family,data,fit)
                if arm=="aligned_certified":
                    current=candidates(pub,symbols)
                    support=current if previous is None else tuple(v for v in current
                              if any(allowed_transition(previous,pub,x,v) for x in prior_support))
                    req,tree,ids,fallback=plan_for_support(pub,symbols,w,budget,support,fit["availability"])
                    gate.stdin.write(json.dumps(dict(req,replyCount=1,plan=tree))+"\n")
                    gate.stdin.flush()
                    result=json.loads(gate.stdout.readline())
                    assert result["plan"]==tree and result["accepted"]
                    statistics["native_verified"]+=1
                    statistics["fallbacks"]+=int(fallback)
                    prior_support=support or current
                else:
                    req=pack_request(pub,symbols,budget,"native")
                    tree=request_tree(req,w,fit["availability"],tick,4,"joint")
                # Only the scorer/channel reads the realized world and wire tapes.
                action,obs=transact(tree,row["audit"]["channels"],pub["legal"],pub["prices"],budget)
                spend=sum(x[2] for x in obs)
                regret=pub["losses"][row["audit"]["truth"]][action]
                if arm=="aligned_certified":
                    assert row["audit"]["truth"] in prior_support and regret+spend<=result["certificate"]
                    prior_support=tuple(x for x in prior_support if all(val is None or
                                        pub["replies"][x][q]==val for q,val,_ in obs))
                for i,value in enumerate((Fraction(regret+spend,row["scale"]),int(regret>0),
                                          int(action!=0),spend,len(obs))):
                    counts[family,arm][i]+=value
                budget-=spend; history.append((pub["position"],pub["aliases"])); previous=pub
    return statistics

def main():
    data=json.loads((HERE/"fit.json").read_bytes())
    fit=json.loads((D2/"CONTROL_FIT.json").read_bytes())
    episodes,counts=source()
    assert len(episodes)==1200
    binary=ROOT/".lake/f4tree/bin/f4tree"
    with subprocess.Popen([str(binary)],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True,bufsize=1) as gate:
        stats=evaluate(episodes,counts,data,fit,gate)
        gate.stdin.close()
        assert gate.wait(timeout=15)==0
    scores={f:{arm:{m:float(x/1600) for m,x in zip(METRICS,counts[f,arm])}
              for arm in (*ARMS,*CONTROLS)} for f in FAMILIES}
    files=(SOURCE,D2/"CONTROL_FIT.json",HERE/"fit.py",HERE/"fit.json",Path(__file__),binary,
           HERE.parent/"method/history.py",ROOT/"audits/f4_amend/contender.py")
    result=dict(status="DEVELOPMENT",episodes=1200,policy_decisions=4800*len(ARMS),metrics=scores,
                counts=stats,source_hashes={str(p.relative_to(ROOT)):sha256(p.read_bytes()).hexdigest() for p in files})
    with (HERE/"scores.json").open("x") as fp:
        json.dump(result,fp,sort_keys=True,indent=2); fp.write("\n")
    for f in FAMILIES:
        print(f,{arm:round(scores[f][arm]["normalized"],5) for arm in (*ARMS,"joint")})
if __name__=="__main__": main()

