"""Prospective public generator headroom measurement. Run from the AGI checkout."""
from concurrent.futures import ProcessPoolExecutor
from datetime import datetime, timezone
from fractions import Fraction
from functools import lru_cache
from pathlib import Path
import argparse
import gzip
import hashlib
import json
import math
import secrets
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
AMEND = ROOT / "audits/f4_amend"
D2 = ROOT / "audits/full_f4/d2"
sys.path.insert(0, str(AMEND))
import cohort
import run as original
from perception import Encoder

N = 2048
FAMILY = "compound"

def read(path):
    return json.loads(path.read_bytes())

def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

def save(path, value):
    with path.open("x") as fp:
        json.dump(value, fp, separators=(",",":"), sort_keys=True, allow_nan=False)
        fp.write("\n")

def source_lock():
    files = [HERE/name for name in ("PROTOCOL.md","study.py","verify.py")]
    files += [AMEND/"cohort.py"]
    files += [D2/name for name in ("run.py","policy.py","world.py","perception.py","replay.py",
                                   "encoder_v1.json","CONTROL_FIT.json")]
    return {str(path.relative_to(ROOT)):digest(path) for path in files}

def freeze():
    if (HERE/"layout_scores.jsonl.gz").exists() or (HERE/"public_keys.json").exists():
        raise FileExistsError("public key manifest or scores already exist")
    pairs = [dict(pair=i,key=secrets.token_hex(32),
                  indices=[100+2*secrets.randbelow(50),101+2*secrets.randbelow(50)])
             for i in range(N)]
    assert len({p["key"] for p in pairs})==N
    save(HERE/"public_keys.json",pairs)
    save(HERE/"FREEZE.json",dict(utc=datetime.now(timezone.utc).isoformat(),n=N,alpha=.05,
         bet=.8,support="11/9",public_key_manifest_sha256=digest(HERE/"public_keys.json"),
         files=source_lock()))

def checked_manifest():
    lock=read(HERE/"FREEZE.json")
    if lock["files"]!=source_lock() or digest(HERE/"public_keys.json")!=lock["public_key_manifest_sha256"]:
        raise ValueError("frozen source or public keys changed")
    pairs=read(HERE/"public_keys.json")
    assert len(pairs)==N
    return pairs

MODEL = FIT = None
def initialize():
    global MODEL,FIT
    MODEL=Encoder.load()
    FIT=read(D2/"CONTROL_FIT.json")

@lru_cache(maxsize=4096)
def decode(rgb, past, messages, previous):
    return MODEL.predict(dict(rgb=rgb,prev_rgb=past,messages=messages,prev_messages=previous))

def layout_scores(pair, idx):
    key=pair["key"]
    layout=cohort.make_layout(FAMILY,idx,key)
    common=cohort.world.seed("d2-episode-v1",key,FAMILY,idx)
    rows=[]
    total=Fraction()
    for mechanics,sensors in cohort.PRIMARY:
        ep=cohort.world.Episode(layout,common,mechanics,sensors)
        budget=8
        for tick in range(4):
            public,hidden=ep.observe()
            labels,conf=decode(public["rgb"],public["prev_rgb"],tuple(public["messages"]),
                               tuple(public["prev_messages"]))
            result=original.score(public,hidden,"joint",labels,conf,FAMILY,FIT,budget,None)
            spend,regret,scale=result["spend"],result["regret"],result["scale"]
            assert 0<=spend<=budget and 0<=regret<=scale and scale>=9
            total+=Fraction(regret+spend,scale)
            rows.append(dict(action=result["action"],regret=regret,scale=scale,spend=spend,
                             checks=result["requests"],symbols=labels))
            budget-=spend
            ep.step(1+(tick+idx)%3)
    return dict(index=idx,manifest=layout.manifest(),decisions=rows,mean=str(total/16))

def pair_scores(pair):
    return dict(pair=pair["pair"],layouts=[layout_scores(pair,idx) for idx in pair["indices"]])

def estimate(xs):
    assert len(xs)==N and all(0<=x<=11/9 for x in xs)
    def log_e(m):
        return math.fsum(math.log1p(.8*(m-x)) for x in xs)
    low,high=0.,11/9
    for _ in range(60):
        mid=(low+high)/2
        if log_e(mid)>=math.log(20):
            high=mid
        else:
            low=mid
    return dict(pair_means=N,layouts=N*2,decisions=N*32,mean=math.fsum(xs)/N,
                upper95=high,log_e_at_required=log_e(.05),
                e_at_required=math.exp(log_e(.05)),compound_population_headroom_below_required=high<.05)

def run():
    pairs=checked_manifest()
    costs=[]
    path=HERE/"layout_scores.jsonl.gz"
    with gzip.open(path,"xt",compresslevel=4) as stream:
        with ProcessPoolExecutor(max_workers=4,initializer=initialize) as pool:
            for result in pool.map(pair_scores,pairs,chunksize=8):
                costs.append(float(sum(Fraction(r["mean"]) for r in result["layouts"])/2))
                stream.write(json.dumps(result,separators=(",",":"))+"\n")
    result=estimate(costs)
    result.update(raw_sha256=digest(path),freeze_sha256=digest(HERE/"FREEZE.json"),status="PASS")
    save(HERE/"scores.json",result)
    print(json.dumps(result,indent=2))

if __name__=="__main__":
    ap=argparse.ArgumentParser()
    ap.add_argument("action",choices=("freeze","run"))
    command=ap.parse_args().action
    if command=="freeze": freeze()
    else: run()
