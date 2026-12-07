"""Replay original D1 receipts against the completed Lean proof binary without overwriting them."""
from collections import Counter
import argparse
import gzip
import hashlib
import json
from pathlib import Path
import audit as a

def replay(output):
    saved=a.read(a.HERE/"results.json")
    changed={k for k,v in saved["source"].items() if a.sha(a.ROOT/k)!=v}
    allowed={str(a.HISTORY.relative_to(a.ROOT)),"src/F4History.lean"}
    if changed-allowed: raise ValueError(f"unexpected change to scored method: {changed-allowed}")
    pins={k:a.sha(a.ROOT/k) for k in saved["source"]}
    assert a.sha(a.HERE/"receipts.jsonl.gz")==saved["episode_receipt_sha256"]
    counts=Counter();witness={};digest=hashlib.sha256()
    train=a.read(a.METHOD/"released_v1/training.json");fit=a.read(a.D2/"CONTROL_FIT.json")
    with a.Oracle([a.HISTORY]) as model,a.Oracle([a.TREE,"--audit"]) as gate:
        for kind,pub in a.support_cases():
            observed=model.ask(pub)["support"]
            assert observed==a.expected_filter(pub)
            digest.update((a.canon([kind,pub,observed])+"\n").encode())
            counts["filter_"+kind]+=1
        with gzip.open(a.HERE/"receipts.jsonl.gz","rt") as stream:
            for case in a.cases():
                original=json.loads(next(stream))
                terminals=a.check_episode(case,model,gate,fit,train,counts,witness)
                assert original==[list(case),terminals]
                counts["episodes"]+=1
            assert next(stream,None) is None
    assert counts==saved["counts"] and witness==saved["poison_witness"]
    assert digest.hexdigest()==saved["input_output_filter_digest"]
    assert pins=={k:a.sha(a.ROOT/k) for k in pins}
    result=dict(status="PASS",source=pins,counts=counts,changed_proof_pins=sorted(changed),
                filter_digest=digest.hexdigest(),original_results_sha256=a.sha(a.HERE/"results.json"),
                replayed_raw_sha256=saved["episode_receipt_sha256"],script_sha256=a.sha(Path(__file__)))
    with output.open('x') as out: json.dump(result,out,indent=2,sort_keys=True);out.write("\n")
    print("PASS",counts,flush=True)

if __name__=="__main__":
    ap=argparse.ArgumentParser();ap.add_argument("output",type=Path);replay(ap.parse_args().output)
