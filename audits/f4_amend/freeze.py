"""Freeze one input/evidence set and verify it before the only official opening."""
from datetime import datetime, timezone
from pathlib import Path
import argparse
import hashlib
import json
from cohort import HERE, ORIGINAL
ROOT=HERE.parents[1]

def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()
def read(path): return json.loads(path.read_bytes())
def old_locks():
    for p in (ROOT/"audits/online_f2/SOURCE_LOCK.json",ROOT/"audits/full_f3/SOURCE_LOCK.json",
              ORIGINAL.parent/"d1/SOURCE_LOCK.json",ORIGINAL/"SOURCE_LOCK.json"):
        table=read(p)
        for name,expected in table.get("files",table).items():
            if sha(ROOT/name)!=expected: raise ValueError(f"original lock mismatch {name}")
def inputs():
    files=set()
    def add(path):
        if not path.is_file(): raise ValueError(f"missing lock input {path}")
        files.add(path)
    for path in (ROOT/"lakefile.f4tree.toml",ROOT/"src/F4Tree.lean",ROOT/"src/F4TreeMain.lean",
                 ROOT/".lake/f4tree/bin/f4tree",ROOT/"audits/online_f2/SOURCE_LOCK.json",
                 ROOT/"audits/full_f3/SOURCE_LOCK.json",ORIGINAL.parent/"d1/SOURCE_LOCK.json",ORIGINAL/"SOURCE_LOCK.json"):
        add(path)
    for path in (ORIGINAL/"SOURCE_LOCK.json",ORIGINAL.parent/"d1/SOURCE_LOCK.json"):
        obj=read(path)
        for key in obj.get("files",obj): add(ROOT/key)
    for p in (ORIGINAL/"official").iterdir():
        if p.is_file(): add(p)
    for p in HERE.glob("*.py"): add(p)
    for name in ("SELECTION.json","COMMITMENT.json","PROTOCOL.md","DIAGNOSIS.md","DEVELOPMENT.md","diagnosis.json",
                 "pilot/final_binary.json","development_final_replay/replay.json",
                 "FORMAL.txt","adversarial.json","development_v1/selection.json","d1/run.json",
                 "d1/replay.json","d1/supplement.json","d1/raw.jsonl.gz","pilot/independent.json","pilot/analysis.json",
                 "pilot/decisions.jsonl.gz","pilot/frames.jsonl.gz","pilot/layouts.jsonl.gz","pilot/execution.json"):
        add(HERE/name)
    for p in (HERE/"development_v1").iterdir():
        if p.is_file(): add(p)
    return {str(p.relative_to(ROOT)):sha(p) for p in sorted(files)}
def verify():
    old_locks()
    lock=read(HERE/"LOCK.json")
    if lock["files"]!=inputs(): raise ValueError("amended freeze mismatch")
def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("action",choices=("freeze","verify"))
    args=ap.parse_args()
    if args.action=="freeze":
        old_locks()
        if (HERE/"official").exists(): raise ValueError("holdout already accessed")
        assert "PASS" in (HERE/"FORMAL.txt").read_text()
        assert read(HERE/"d1/replay.json")["status"]=="PASS"
        assert read(HERE/"pilot/independent.json")["status"]=="PASS"
        assert read(HERE/"adversarial.json")["status"]=="PASS"
        data=dict(files=inputs(),utc=datetime.now(timezone.utc).isoformat(),attempts=1)
        with (HERE/"LOCK.json").open("x") as fp:
            json.dump(data,fp,sort_keys=True,indent=2); fp.write("\n")
    verify()
    print("PASS",sha(HERE/"LOCK.json"))
if __name__=="__main__": main()

