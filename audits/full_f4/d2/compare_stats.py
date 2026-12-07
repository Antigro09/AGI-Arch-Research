"""Independent CIs and means compared with the primary analysis.

The simultaneous bound is taken from the independent receipt replay. Secondary
intervals are separately reconstructed from the raw four-tick layout clusters.
"""
from collections import defaultdict
from functools import lru_cache
from pathlib import Path
from statistics import mean
import argparse
import json
import math
from replay import close, need, read_json, rows

FIELDS=("normalized","wrong","coverage","absolute","regret","spend","attempts","absolute_plus_spend",
        "wrong_commitment","excluded","violation","movement")


def metrics(r):
    wrong=r["regret"]>0
    return (r["normalized"],int(wrong),int(r["action"]!=0),r["absolute"],r["regret"],r["spend"],
            len(r["requests"]),r["absolute"]+r["spend"],int(wrong and r["action"]!=0),
            int(r["excluded"]),int(r["violation"]),int(r["position_after"]!=r["public"]["position"]))


@lru_cache()
def tcritical(df):
    """Solve integral of t density from 0 to t = .475 by Simpson quadrature."""
    const=math.exp(math.lgamma((df+1)/2)-math.lgamma(df/2))/math.sqrt(df*math.pi)
    def area(t):
        n=1024
        dx=t/n
        return const*dx/3*sum((1 if i in (0,n) else 2 if i%2==0 else 4)
                              *(1+(i*dx)**2/df)**(-(df+1)/2) for i in range(n+1))
    low,high=0.,8.
    for _ in range(48):
        mid=(low+high)/2
        if area(mid)<.475:
            low=mid
        else:
            high=mid
    return (low+high)/2


def bounds(v):
    n=len(v)
    m=mean(v)
    s=math.sqrt(sum((x-m)**2 for x in v)/(n-1))
    se=s/math.sqrt(n)
    radius=se*tcritical(n-1)
    return dict(n=n,mean=m,sd=s,se=se,lower=m-radius,upper=m+radius,width=2*radius)


def vector_mean(vectors):
    return tuple(mean(xs) for xs in zip(*vectors))


def deltas(native,control):
    return tuple((a-b if k in ("coverage","movement") else b-a)
                 for k,a,b in zip(FIELDS,native,control))


def intervals(vectors):
    return {k:bounds(v) for k,v in zip(FIELDS,zip(*vectors))}


def collect(folder):
    per_layout=defaultdict(list)
    for r in rows(folder/"decisions.jsonl.gz"):
        per_layout[r["family"],r["mode"],r["mechanics"],r["sensors"],r["arm"],r["index"]].append(metrics(r))
    clusters=defaultdict(dict)
    for key,values in per_layout.items():
        need(len(values)==4,"incomplete local control cluster")
        clusters[key[:-1]][key[-1]]=vector_mean(values)
    cells={}
    aggregates=defaultdict(lambda:defaultdict(list))
    means={}
    for key,by in clusters.items():
        f,mode,m,s,arm=key
        means[key]=dict(zip(FIELDS,vector_mean(by.values())))
        if arm=="native":
            continue
        native=clusters[(f,mode,m,s,"native")]
        delta={idx:deltas(native[idx],vec) for idx,vec in by.items()}
        cells[key]=intervals(delta.values())
        if m in ("changed","familiar") and s in ("fresh","stale"):
            for i,v in delta.items():
                aggregates[f,mode,arm][i].append(v)
    aggregate={key:intervals([vector_mean(v) for v in layout.values()]) for key,layout in aggregates.items()}
    return means,cells,aggregate


def verify_entry(actual,expected,tag):
    for k in expected:
        if isinstance(expected[k],dict):
            verify_entry(actual[k],expected[k],(*tag,k))
        else:
            need(close(expected[k],actual[k],3e-8),("statistical divergence",*tag,k,expected[k],actual[k]))


def verify_replay_stats(folder,replay,reported):
    means,cells,aggregate=collect(folder)
    sets=[set(),set(),set()]
    for r in reported["arm_levels"]:
        key=r["family"],r["mode"],r["mechanics"],r["sensors"],r["arm"]
        verify_entry(r["mean"],means[key],key)
        sets[0].add(key)
    for r in reported["cell_contrasts"]:
        key=r["family"],r["mode"],r["mechanics"],r["sensors"],r["control"]
        verify_entry(r["metrics"],cells[key],key)
        sets[1].add(key)
    for r in reported["mode_aggregate_contrasts"]:
        key=r["family"],r["mode"],r["control"]
        verify_entry(r["metrics"],aggregate[key],key)
        sets[2].add(key)
    need(sets==[set(means),set(cells),set(aggregate)],"omitted statistical cell")
    primary=replay["primary"]
    need(close(reported["max_t_critical"],primary["critical"],1e-9),"bootstrap critical")
    triple={}
    for entry in reported["simultaneous"]:
        key=entry["family"],entry["control"]
        gates=[]
        for k,threshold in (("normalized",.05),("wrong",-.01),("coverage",-.01)):
            stat=entry["metrics"][k]
            ours=primary["intervals"]["|".join((*key,k))]
            verify_entry(stat,{"mean":ours["mean"],"lower":ours["low"],"upper":ours["high"],
                               "width":ours["high"]-ours["low"],"threshold":threshold},(*key,k))
            clear=ours["low"]>threshold
            need(clear==stat["clears"],("metric gate",key,k))
            gates.append(clear)
        triple[key]=all(gates)
        need(entry["joint_gate"]==triple[key],"joint bar")
    need(len(triple)==15,"missing matched opponent")
    expected="PUBLIC ONLY" if replay["split"]=="cal" else ("PASS" if all(triple.values()) else "UNMET")
    need(reported["performance_gate"]==expected,"reported gate differs from frozen simultaneous decision")
    return {"status":"PASS","bootstrap_critical":primary["critical"],"simultaneous_components":3*len(triple),
            "matched_contrasts_clearing_all_three":sum(triple.values()),"performance_gate":expected,
            "arm_cell_means_replayed":len(means)*len(FIELDS),"cell_intervals_replayed":len(cells)*len(FIELDS),
            "aggregate_intervals_replayed":len(aggregate)*len(FIELDS)}


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory",type=Path)
    parser.add_argument("--analysis",type=Path,required=True)
    parser.add_argument("--replay",type=Path,required=True)
    parser.add_argument("--output",type=Path,required=True)
    args=parser.parse_args()
    result=verify_replay_stats(args.directory,read_json(args.replay),read_json(args.analysis))
    with args.output.open("x") as f:
        json.dump(result,f,sort_keys=True,indent=2)
        f.write("\n")
    print(json.dumps(result,sort_keys=True))


if __name__=="__main__":
    main()
