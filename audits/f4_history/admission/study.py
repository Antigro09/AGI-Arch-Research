"""Estimate how the original full-cohort geometry admission affects the performance ceiling."""
import argparse
from concurrent.futures import ProcessPoolExecutor
from datetime import datetime, timezone
from fractions import Fraction
import gzip
import hashlib
import json
import math
from pathlib import Path
import secrets
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
AMEND=ROOT/"audits/f4_amend"
D2=ROOT/"audits/full_f4/d2"
HEAD=HERE.parent/"headroom"
sys.path.insert(0,str(AMEND))
import cohort
from experiment import manifests
N=80

def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def read(path):return json.loads(path.read_bytes())
def save(path,value):
    with path.open("x") as file:
        json.dump(value,file,sort_keys=True,indent=2);file.write("\n")

def sources():
    paths=[HERE/"PROTOCOL.md",Path(__file__),AMEND/"LOCK.json",AMEND/"cohort.py",AMEND/"experiment.py",
           AMEND/"pilot/layouts.jsonl.gz",D2/"world.py",D2/"encoder_pilot_v1.json",D2/"CONTROL_FIT.json",
           D2/"public_pilot/layouts.jsonl.gz",D2/"official/layouts.jsonl.gz",HEAD/"FREEZE.json",
           HEAD/"layout_scores.jsonl.gz",HEAD/"verification.json"]
    return {str(p.relative_to(ROOT)):digest(p) for p in paths}

def freeze():
    assert not (HERE/"manifests.json").exists()
    keys=[secrets.token_hex(32) for _ in range(N)]
    assert len(set(keys))==N
    save(HERE/"public_keys.json",keys)
    save(HERE/"FREEZE.json",dict(count=N,utc=datetime.now(timezone.utc).isoformat(),
                                 keys=digest(HERE/"public_keys.json"),files=sources()))

def exclusions():
    known=manifests()
    with gzip.open(AMEND/"pilot/layouts.jsonl.gz","rt") as stream:
        for line in stream:
            item=json.loads(line)
            for field in known: known[field].add(item[field])
    return known

def generation(job):
    index,key=job
    prior=exclusions()
    seen=set()
    reason=None
    items=[]
    for f in cohort.world.FAMILIES:
        for i in range(100,200):
            item=cohort.make_layout(f,i,key).manifest()
            items.append(item)
            if reason is None:
                why=next((k for k,s in prior.items() if item[k] in s),None)
                if why: reason=why
                elif item["geometry_sha256"] in seen: reason="repeated geometry"
            seen.add(item["geometry_sha256"])
    blob=json.dumps(items,sort_keys=True,separators=(",",":")).encode()
    return dict(key_index=index,admitted=reason is None,reason=reason,ordered_sha256=hashlib.sha256(blob).hexdigest())

def bounds(k):
    with gzip.open(HEAD/"layout_scores.jsonl.gz","rt") as stream:
        xs=[float(sum(Fraction(r["mean"]) for r in json.loads(line)["layouts"])/2) for line in stream]
    assert len(xs)==2048
    lo,hi=0.,11/9
    for _ in range(70):
        mid=(lo+hi)/2
        if math.fsum(math.log1p(.8*(mid-x)) for x in xs)<math.log(40): lo=mid
        else: hi=mid
    upper=hi
    lo,hi=0.,1.
    if k:
        for _ in range(70):
            mid=(lo+hi)/2
            tail=math.fsum(math.comb(N,i)*mid**i*(1-mid)**(N-i) for i in range(k,N+1))
            if tail<.025: lo=mid
            else: hi=mid
    return upper,lo

def main(action):
    if action=="freeze":
        freeze()
        return
    keys=read(HERE/"public_keys.json")
    lock=read(HERE/"FREEZE.json")
    assert lock["files"]==sources() and lock["keys"]==digest(HERE/"public_keys.json")
    assert len(keys)==len(set(keys))==lock["count"]==N
    with ProcessPoolExecutor(max_workers=4) as pool:
        records=list(pool.map(generation,enumerate(keys)))
    save(HERE/"manifests.json",records)
    k=sum(r["admitted"] for r in records)
    upper,lower=bounds(k)
    result=dict(n=N,admitted=k,generated_layouts=300*N,upper_unconditional=upper,
                lower_admission_probability=lower,upper_conditional=upper/lower if lower else None,
                raw_sha256=digest(HERE/"manifests.json"))
    save(HERE/"summary.json",result)
    print(result)
if __name__=="__main__":
    ap=argparse.ArgumentParser();ap.add_argument("action",choices=("freeze","run"));main(ap.parse_args().action)

