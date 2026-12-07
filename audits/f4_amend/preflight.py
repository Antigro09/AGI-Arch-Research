"""Repeat the public rehearsal using the final compiled gate and compare all decisions."""
import gzip
import json
from itertools import zip_longest
from pathlib import Path
import tempfile
from experiment import run, HERE, BINARY, SAVE, DIGEST

def rows(path):
    with gzip.open(path,"rt") as f:
        for line in f:
            record=json.loads(line)
            for k in ("wall_ns","policy_ns","observe_and_infer_ns"): record.pop(k,None)
            yield record

def main():
    stats={}
    with tempfile.TemporaryDirectory() as tmp:
        folder=Path(tmp)
        run(folder,"public-amend-rehearsal-v1",True)
        for name in ("layouts","frames","decisions"):
            path=name+".jsonl.gz"
            n=0
            for a,b in zip_longest(rows(folder/path),rows(HERE/"pilot"/path)):
                if a!=b: raise ValueError(f"final binary changed public {name} at {n}")
                n+=1
            stats[name]=n
    SAVE(HERE/"pilot/final_binary.json",dict(status="PASS",counts=stats,binary_sha256=DIGEST(BINARY.read_bytes())))
    print("PASS",stats)
if __name__=="__main__": main()

