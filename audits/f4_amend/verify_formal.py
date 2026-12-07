"""Strictly typecheck the amended method and check ordinary axiom dependencies."""
from pathlib import Path
import re
import subprocess
from freeze import old_locks
from cohort import HERE
ROOT=HERE.parents[1]
NAMES=("safe_sound","advanced_trust","worldCost_sound","worldCost_attained","resources","certified",
       "retry_execution","legacy_exact","selected_exact","legal_audit","episode_certified","mixed_episode",
       "switch_witness","exact_risk","method_verified")
def command(argv,expected=0,stdin=None):
    cp=subprocess.run(argv,cwd=ROOT,input=stdin,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
    print("$"," ".join(argv))
    if stdin: print(stdin,end="")
    print(cp.stdout,end="")
    print("EXIT_CODE",cp.returncode)
    if cp.returncode!=expected: raise ValueError("compiler or scan failure")
    return cp.stdout
def main():
    old_locks()
    print("PASS historical F2, F3, original F4 D1 and D2 locks")
    lake=["lake","-f","lakefile.f4tree.toml"]
    command(lake+["--wfail","build"])
    command(["grep","-rnE",r"\b(sorry|admit)\b","src/"],expected=1)
    full=["F4Grounding.Adaptive."+n for n in NAMES]
    program=["import F4Tree"]
    for n in full: program.extend(["#check "+n,"#print axioms "+n])
    trace=command(lake+["env","lean","-DwarningAsError=true","--stdin"],stdin="\n".join(program)+"\n")
    for n in full:
        line=next(x for x in trace.splitlines() if x.startswith("'"+n+"' "))
        if line.endswith("does not depend on any axioms"): continue
        found=re.fullmatch("'"+re.escape(n)+r"' depends on axioms: \[([^\]]*)\]",line)
        if not found or set(found[1].split(", "))-{"propext","Classical.choice","Quot.sound"}:
            raise ValueError(line)
    print("PASS strict named declarations and proof dependencies")
if __name__=="__main__":main()

