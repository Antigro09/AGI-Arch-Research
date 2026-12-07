"""Independent policy, channel, loss, and confidence-bound replay of the public panel."""
from concurrent.futures import ProcessPoolExecutor
from fractions import Fraction
from pathlib import Path
import gzip
import hashlib
import json
import math
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
D2=ROOT/"audits/full_f4/d2"
sys.path.insert(0,str(ROOT/"audits/f4_amend"))
import cohort
import replay as ref

def read(path):
    return json.loads(path.read_bytes())

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()

FIT=WEIGHTS=None
def initialize():
    global FIT, WEIGHTS
    FIT=read(D2/"CONTROL_FIT.json")
    WEIGHTS=read(D2/"encoder_v1.json")

def verify_pair(data):
    seed_info,saved=data
    assert saved["pair"]==seed_info["pair"] and len(saved["layouts"])==2
    pair_sum=Fraction()
    attempts=0
    frames={}
    infer=ref.sensor_decoder(WEIGHTS,frames)
    for index,receipt in zip(seed_info["indices"],saved["layouts"]):
        assert receipt["index"]==index
        layout=cohort.make_layout("compound",index,seed_info["key"])
        assert layout.manifest()==receipt["manifest"]
        key=cohort.world.seed("d2-episode-v1",seed_info["key"],"compound",index)
        assert len(receipt["decisions"])==16
        value=Fraction()
        for j,(mechanics,sensors) in enumerate((("familiar","fresh"),("familiar","stale"),
                                                ("changed","fresh"),("changed","stale"))):
            sim=cohort.world.Episode(layout,key,mechanics,sensors)
            left=8
            for t in range(4):
                row=receipt["decisions"][j*4+t]
                pub,hidden=sim.observe()
                hashes=[]
                for name in ("rgb","prev_rgb"):
                    blob=pub[name]
                    h=hashlib.sha256(blob).hexdigest()
                    frames[h]=blob
                    hashes.append(h)
                labels,_=infer(*hashes,tuple(pub["messages"]),tuple(pub["prev_messages"]))
                assert labels==row["symbols"]
                assert pub["losses"]==ref.loss_table("compound",pub["rule_card"][1],pub["route_lengths"])
                ref.independent_moves(dict(public=pub,symbols=labels,arm="joint",budget=left,
                                           audit=hidden,family="compound",action=row["action"],
                                           requests=row["checks"],spend=row["spend"]),FIT)
                used={}
                charged=0
                for k in row["checks"]:
                    q=k["q"];slot=used.get(q,0);used[q]=slot+1
                    wire=hidden["channels"][q]
                    delivered=wire["tape"][slot]
                    assert k==dict(q=q,slot=slot,price=pub["prices"][q],delivered=delivered,
                                   payload=wire["payload"] if delivered else None)
                    assert q in pub["legal"]
                    charged+=pub["prices"][q]
                    attempts+=1
                assert len(row["checks"])<=2 and charged==row["spend"] and charged<=left
                left-=charged
                regret=pub["losses"][hidden["truth"]][row["action"]]
                scale=max(map(max,pub["losses"]))
                assert scale>=9 and regret==row["regret"] and scale==row["scale"]
                value+=Fraction(charged+regret,scale)
                sim.step(1+(index+t)%3)
        assert value/16==Fraction(receipt["mean"])
        pair_sum+=value/16
    return pair_sum/2,attempts

def main():
    lock=read(HERE/"FREEZE.json")
    assert all(sha(ROOT/p)==h for p,h in lock["files"].items())
    assert sha(HERE/"public_keys.json")==lock["public_key_manifest_sha256"]
    stream_file=HERE/"layout_scores.jsonl.gz"
    scores=read(HERE/"scores.json")
    assert sha(stream_file)==scores["raw_sha256"]
    assert sha(HERE/"FREEZE.json")==scores["freeze_sha256"]
    seeds=read(HERE/"public_keys.json")
    with gzip.open(stream_file,"rt") as f:
        rows=[json.loads(line) for line in f]
    assert len(rows)==len(seeds)==2048
    assert [e["pair"] for e in seeds]==list(range(2048))
    assert all(len(e["key"])==64 and len(e["indices"])==2 and
               e["indices"][0] in range(100,200,2) and e["indices"][1] in range(101,200,2)
               for e in seeds)
    assert len({e["key"] for e in seeds})==2048
    with ProcessPoolExecutor(max_workers=4,initializer=initialize) as pool:
        replay=list(pool.map(verify_pair,zip(seeds,rows),chunksize=8))
    costs=[c for c,_ in replay]
    mean=sum(costs,Fraction())/len(costs)
    assert abs(float(mean)-scores["mean"])<1e-14
    # Check the monotone test inversion independently by bracketing the crossing.
    def log_product(m):
        return sum(math.log(1+0.8*(m-float(c))) for c in costs)
    assert all(0<=x<=Fraction(11,9) for x in costs)
    u=scores["upper95"]
    assert log_product(u-1e-10)<math.log(20)<log_product(u+1e-10)
    assert abs(log_product(.05)-scores["log_e_at_required"])<1e-9
    receipt=dict(status="PASS",pairs=len(costs),layouts=len(costs)*2,decisions=len(costs)*32,
                 checked_attempts=sum(n for _,n in replay),exact_mean=str(mean),
                 scores_sha256=sha(HERE/"scores.json"),raw_sha256=sha(stream_file),
                 upper95=u,mean=float(mean))
    with (HERE/"verification.json").open("x") as f:
        json.dump(receipt,f,sort_keys=True,indent=2);f.write("\n")
    print(json.dumps(receipt,indent=2))

if __name__=="__main__": main()
