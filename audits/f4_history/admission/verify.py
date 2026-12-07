"""Recreate the frozen geometry comparisons and invert the two fixed one-sided tests."""
from fractions import Fraction
import gzip
import hashlib
import json
import math
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
AMEND = ROOT / "audits/f4_amend"
D2 = ROOT / "audits/full_f4/d2"
PUBLIC = HERE.parent / "headroom"
sys.path.insert(0, str(AMEND))
from cohort import make_layout
import world

FIELDS = ("generator_id", "geometry_sha256", "asset_alias_sha256", "mechanic_instance_sha256")

def read(path):
    return json.loads(path.read_bytes())

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def forbidden():
    known = {f:set() for f in FIELDS}
    def observe(obj):
        if isinstance(obj, list):
            for v in obj:
                observe(v)
        if isinstance(obj, dict):
            for field in FIELDS:
                if isinstance(obj.get(field), str):
                    known[field].add(obj[field])
            for v in obj.values():
                observe(v)
    for name in ("encoder_pilot_v1.json","CONTROL_FIT.json"):
        observe(read(D2/name))
    for folder in (D2/"public_pilot", D2/"official", AMEND/"pilot"):
        with gzip.open(folder/"layouts.jsonl.gz","rt") as f:
            for line in f:
                observe(json.loads(line))
    assert all(known.values())
    return known

def verify_rosters(keys, records):
    known=forbidden()
    assert len(records)==len(keys)==len(set(keys))==80
    accepted=0
    for i,key in enumerate(keys):
        assert len(key)==64 and len(bytes.fromhex(key))==32
        record=records[i]
        assert record["key_index"]==i
        roster=[make_layout(f,idx,key).manifest() for f in world.FAMILIES for idx in range(100,200)]
        wire=json.dumps(roster,separators=(",",":"),sort_keys=True).encode()
        assert hashlib.sha256(wire).hexdigest()==record["ordered_sha256"]
        geom=[r["geometry_sha256"] for r in roster]
        passes=len(set(geom))==300 and all({r[f] for r in roster}.isdisjoint(known[f]) for f in FIELDS)
        assert passes==record["admitted"]
        accepted+=passes
    return accepted

def upper_headroom():
    path=PUBLIC/"layout_scores.jsonl.gz"
    assert digest(path)==read(PUBLIC/"verification.json")["raw_sha256"]
    xs=[]
    with gzip.open(path,"rt") as f:
        for i,line in enumerate(f):
            row=json.loads(line)
            values=[Fraction(x["regret"]+x["spend"],x["scale"])
                    for block in row["layouts"] for x in block["decisions"]]
            assert row["pair"]==i and len(values)==32
            score=sum(values)/32
            assert 0<=score<=Fraction(11,9)
            xs.append(float(score))
    assert len(xs)==2048
    lower,upper=0.,11/9
    for _ in range(70):
        m=(lower+upper)/2
        if math.fsum(math.log(1+.8*(m-x)) for x in xs) >= math.log(40):
            upper=m
        else:
            lower=m
    return upper

def lower_acceptance(k, n):
    if k==0:
        return 0.
    lo,hi=0.,1.
    for _ in range(75):
        p=(lo+hi)/2
        # P[X >= k] for a binomial sample with acceptance probability p.
        tail=math.fsum(math.comb(n,j)*p**j*(1-p)**(n-j) for j in range(k,n+1))
        if tail>.025:
            hi=p
        else:
            lo=p
    return lo

def main():
    keys=read(HERE/"public_keys.json")
    logs=read(HERE/"manifests.json")
    summary=read(HERE/"summary.json")
    for name in ("audits/f4_amend/cohort.py","audits/full_f4/d2/world.py"):
        assert digest(ROOT/name)==read(AMEND/"LOCK.json")["files"][name]
    ok=verify_rosters(keys,logs)
    top=upper_headroom()
    bottom=lower_acceptance(ok,len(keys))
    conditional=top/bottom if bottom else math.inf
    for name,v in (("upper_unconditional",top),("lower_admission_probability",bottom),("upper_conditional",conditional)):
        assert math.isclose(v,summary[name],abs_tol=1e-12,rel_tol=0),name
    out=dict(status="PASS",public_keys=len(keys),recreated_layouts=300*len(keys),admitted=ok,
             upper_unconditional=top,lower_admission_probability=bottom,upper_conditional=conditional,
             inputs={p.name:digest(p) for p in [HERE/"PROTOCOL.md",HERE/"public_keys.json",HERE/"manifests.json",HERE/"summary.json"]})
    with (HERE/"verification.json").open("x") as f:
        json.dump(out,f,indent=2,sort_keys=True);f.write("\n")
    print(json.dumps(out,sort_keys=True))
if __name__=="__main__":
    main()

