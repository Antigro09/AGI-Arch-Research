"""Independent replay of temporal supports, native obligations, accounting and development scores."""
import argparse
from collections import Counter, defaultdict
from fractions import Fraction
import gzip
import hashlib
import json
from pathlib import Path

HERE=Path(__file__).resolve().parent
ORIGINAL=HERE.parents[1]/"full_f4/d2/official/decisions.jsonl.gz"
FAMILIES=("compound","fork","inspection")
ARMS=("aligned_static","motion_joint","history_aligned","history_no_paid_memory",
      "history_support_only","history_certified")

def read(stream):
    for line in stream:
        yield json.loads(line)

def hard_support(prev,r):
    pub=r["public"]
    current=[]
    for w,signals in enumerate(pub["expected"]):
        bad=sum(any(r["learned_symbols"][i] is not None and r["learned_symbols"][i]!=signals[i] for i in g)
                for g in pub["groups"])
        if bad<=pub["fault_cap"]:
            current.append(w)
    if prev is None:
        return current,current
    old,possible=prev
    moved=pub["position"]!=old["position"]
    a=pub["previous_action"]
    after=set()
    for w in possible:
        # Independently recover feasibility from the published loss table and wait cost 9.
        absolute=9+old["losses"][w][a]-old["losses"][w][0]
        feasible=bool(a and absolute<17)
        if feasible!=moved:
            continue
        if not moved:
            after.add(w)
        else:
            must_carry=bool(w&4) and not (r["family"]=="compound" and a==1 and w&1)
            after.update(v for v in range(8) if not must_carry or v&4)
    return sorted(after.intersection(current)),current

def tree_risk(pub,ids,tree,budget):
    # Universal leaf enumeration, per-port honest bits, all feasible erasure outcomes.
    outcomes=[]
    def walk(node,ws,counts,spent,depth):
        if "act" in node:
            a=node["act"]
            assert 0<=a<4
            outcomes.extend(spent+pub["losses"][w][a] for w in ws)
            return
        q=node["ask"];charge=pub["prices"][q]
        assert q in pub["legal"] and depth<2 and spent+charge<=budget
        for v,sub in enumerate(node["replies"]):
            walk(sub,[w for w in ws if pub["replies"][w][q]==v],counts,spent+charge,depth+1)
        next_counts=counts.copy()
        next_counts[q]+=1
        walk(node["erased"],ws if next_counts[q]<=1 else [],next_counts,spent+charge,depth+1)
    walk(tree,ids,Counter(),0,0)
    return max(outcomes,default=0)

def terminal(row,tree):
    receipts=[]
    slots=Counter()
    while "ask" in tree:
        q=tree["ask"]
        assert q in row["public"]["legal"] and len(receipts)<2
        wire=row["audit"]["channels"][q]
        v=wire["payload"] if wire["tape"][slots[q]] else None
        receipts.append([q,v,row["public"]["prices"][q]])
        slots[q]+=1
        tree=tree["erased"] if v is None else tree["replies"][v]
    return tree["act"],receipts

def verify(folder):
    summary=json.loads((folder/"summary.json").read_bytes())
    prefix={}
    levels=defaultdict(lambda:defaultdict(Fraction))
    nums=Counter()
    totals=Counter()
    counts=Counter()
    by_depth=defaultdict(lambda:defaultdict(Fraction))
    prev_group=None
    with gzip.open(ORIGINAL,"rt") as release,gzip.open(folder/"traces.jsonl.gz","rt") as stream:
        trial=iter(read(stream))
        for row in read(release):
            if (row["arm"]!="native" or row["mode"]!="same" or row["mechanics"] not in ("familiar","changed")
                or row["sensors"] not in ("fresh","stale")):continue
            key=[row[k] for k in ("family","index","mechanics","sensors","tick")]
            if key[:-1]!=prev_group:
                assert key[-1]==0
                prev_group=key[:-1];prefix={};budgets=dict.fromkeys(ARMS,8)
            for name in ARMS:
                z=next(trial)
                assert z["arm"]==name and z["key"]==key and z["budget"]==budgets[name]
                pub=row["public"]
                support,all_candidates=hard_support(prefix.get(name),row)
                assert support==z["support"]
                truth=row["audit"]["truth"]
                assert (truth in support)==z["truth_in_support"]
                if name in ("history_support_only","history_certified"):
                    expected_ids=support or list(range(8))
                    assert expected_ids==z["request_rows"]
                    worlds=support or all_candidates
                    def stop(ws):
                        return min(max((pub["losses"][w][a] for w in ws),default=0) for a in range(4))
                    limit=stop(worlds)
                    for q in pub["legal"]:
                        price=2*pub["prices"][q]
                        if price<=budgets[name]:
                            risk=max(stop([w for w in worlds if pub["replies"][w][q]==v]) for v in (0,1))
                            limit=min(limit,risk+price)
                    assert tree_risk(pub,worlds,z["tree"],budgets[name])==z["risk"]<=z["cert"]==limit
                    totals["native_certified_tree_risks"]+=1
                action,replies=terminal(row,z["tree"])
                spend=sum(q[2] for q in replies)
                regret=pub["losses"][truth][action]
                balance=budgets[name]-spend
                assert len(replies)<=2 and balance>=0
                assert [action,replies,spend,regret]==[z[k] for k in ("action","receipts","spend","regret")]
                norm=Fraction(spend+regret,max(map(max,pub["losses"])))
                metrics=dict(normalized=norm,wrong=int(regret>0),coverage=int(action!=0))
                assert all(abs(float(v)-z[k])<1e-12 for k,v in metrics.items())
                for k,v in metrics.items():
                    levels[key[0],name][k]+=v
                    by_depth[key[0],name,key[-1]][k]+=v
                nums[key[0],name]+=1
                counts[name]+=1
                budgets[name]=balance
                updated=support or all_candidates
                if name!="history_no_paid_memory":
                    updated=[w for w in updated if all(v is None or pub["replies"][w][q]==v for q,v,_ in replies)]
                prefix[name]=pub,updated
                totals["exclusions"]+=truth not in support
        assert next(trial,None) is None
    for (family,name),vs in levels.items():
        n=nums[family,name]
        assert n==1600 and all(abs(float(x/n)-summary["levels"][family][name][k])<1e-12 for k,x in vs.items())
    return dict(status="PASS",arm_records=counts,total_records=sum(counts.values()),checks=totals,
                means_by_depth={"|".join(map(str,k)):{name:float(x/400) for name,x in v.items()}
                                for k,v in by_depth.items()},
                digests={f.name:hashlib.sha256(f.read_bytes()).hexdigest() for f in
                         (folder/"summary.json",folder/"traces.jsonl.gz",folder/"training.json",ORIGINAL)})

if __name__=="__main__":
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("folder",type=Path)
    args=ap.parse_args();data=verify(args.folder)
    with (args.folder/"replay.json").open("x") as out:
        json.dump(data,out,sort_keys=True,indent=2);out.write("\n")
    print(data["status"],data["total_records"],data["checks"])

