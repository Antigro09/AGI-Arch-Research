"""Typecheck and audit each frozen F4 declaration; verify pre-F4 content locks."""
import hashlib
import json
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[2]
PAIRS = [
    ("candidateExact","Candidate"), ("duplicateInvariant","Duplicate"), ("minimaxAction","MinimaxAction"),
    ("offerOptimal","Offer"), ("replyCellSound","ReplyCell"), ("retryDelivery","Delivery"),
    ("stepResources","UnconditionalResource"), ("stepCertified","Step"), ("episodeCertified","Episode"),
    ("passiveLower","PassiveLower"), ("strictWitness","StrictWitness"), ("violationBound","ViolationBound"),
    ("f4FullModel","FullModel"),
]


def run(args, stdin=None, expected=0):
    result = subprocess.run(args,cwd=ROOT,input=stdin,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    print("$"," ".join(args))
    if stdin:
        print(stdin,end="")
    print(result.stdout,end="")
    print("EXIT_CODE",result.returncode)
    if result.returncode != expected:
        raise SystemExit(1)
    return result.stdout


def main():
    for lock in ("audits/online_f2/SOURCE_LOCK.json","audits/full_f3/SOURCE_LOCK.json"):
        hashes=json.loads((ROOT/lock).read_text())
        for name, sha in hashes.items():
            if hashlib.sha256((ROOT/name).read_bytes()).hexdigest() != sha:
                raise SystemExit(f"historical lock mismatch: {name}")
        print("PASS original lock",lock,len(hashes))
    lake=["lake","-f","lakefile.f4.toml"]
    run(lake+["--wfail","build"])
    run(["grep","-rnE",r"\b(sorry|admit)\b","src/"],expected=1)
    run(lake+["env","lean","-DwarningAsError=true","audits/full_f4/formal/Falsifier.lean"])
    statements=["import F4Proof","open F4Grounding"]
    for proof,target in PAIRS:
        statements += [f"#check (F4Grounding.{proof} : F4Grounding.F4{target}Target)",f"#print axioms F4Grounding.{proof}"]
    out=run(lake+["env","lean","-DwarningAsError=true","--stdin"],"\n".join(statements)+"\n")
    for proof,_ in PAIRS:
        name="F4Grounding."+proof
        line=next(x for x in out.splitlines() if x.startswith("'"+name+"'"))
        if "does not depend on any axioms" in line:
            continue
        m=re.fullmatch("'"+re.escape(name)+r"' depends on axioms: \[([^]]*)\]",line)
        if not m or set(m[1].split(", ")) - {"Classical.choice","propext","Quot.sound"}:
            raise SystemExit(line)
    print("PASS 12 leaf declarations and F4Grounding.f4FullModel")


if __name__=="__main__":
    main()
