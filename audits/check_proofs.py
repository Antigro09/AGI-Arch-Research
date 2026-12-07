"""Rebuild the public package and proof modules, then typecheck and audit named proofs."""
import argparse
import re
import subprocess
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
APPROVED = {"propext", "Classical.choice", "Quot.sound"}
F2 = {
    "FullFrontier": {
        "f2NoTargetLeak": "F2NoTargetLeakTarget",
        "f2Achievability": "F2AchievabilityTarget",
        "f2LowerBound": "F2LowerBoundTarget",
        "f2FullModel": "F2FullModelTarget",
    },
    "F2OnlineSketch": {
        "causalFold": "CausalFoldTarget", "nativeCodec": "NativeCodecTarget",
        "continuedLearning": "ContinuedLearningTarget", "streamingCode": "StreamingCodeTarget",
        "frontierUpper": "FrontierUpperTarget", "exactRecovery": "ExactRecoveryTarget",
        "reachableWords": "ReachableWordsTarget", "commonGoalCollision": "CommonGoalCollisionTarget",
        "frontierLower": "FrontierLowerTarget", "onlineSketch": "OnlineSketchTarget",
    },
}
F3 = {
    "FullFrontier": {
        "f3SparseParityTransfer": "FrontierBlueprint.F3SparseParityTransferTarget",
        "f3SourceBudget": "F3SourceBudgetTarget",
        "f3SourceDiscovery": "F3SourceDiscoveryTarget",
        "f3WarmTransfer": "F3WarmTransferTarget",
        "f3WarmLower": "F3WarmLowerTarget",
        "f3ColdLower": "F3ColdLowerTarget",
        "f3FullModel": "F3FullModelTarget",
    },
}
F3_HELPERS = ["f3ParityFlip", "f3ParityDifference", "f3SyndromeCorrect", "f3SparseWarm",
              "binaryTreeExactBound", "f3SparseCold", "f3SparseGrowingGap"]


def check(track, imports, declarations, helpers=()):
    log = []

    def run(command, stdin=None, expected=0):
        result = subprocess.run(command, cwd=ROOT, input=stdin, text=True,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
        log.append("$ " + " ".join(command) + "\n" + result.stdout + f"EXIT_CODE {result.returncode}\n")
        if result.returncode != expected:
            raise RuntimeError(log[-1])
        return result.stdout

    run(["lake", "--wfail", "build"])
    proof_lake = ["lake", "-f", "lakefile.proofs.toml"]
    run(proof_lake + ["--wfail", "build"])
    run(["grep", "-rnE", r"\b(sorry|admit)\b", "src/"], expected=1)
    commands = ["import " + module for module in imports]
    names = []
    for namespace, targets in declarations.items():
        for proof, target in targets.items():
            name = namespace + "." + proof
            names.append(name)
            target_name = target if "." in target else namespace + "." + target
            commands += [f"#check ({name} : {target_name})", f"#print axioms {name}"]
    for helper in helpers:
        name = "FullFrontier." + helper
        names.append(name)
        commands += [f"#check {name}", f"#print axioms {name}"]
    source = "\n".join(commands) + "\n"
    log.append(source)
    out = run(proof_lake + ["env", "lean", "-DwarningAsError=true", "--stdin"], source)
    for name in names:
        pattern = "'" + re.escape(name) + r"' depends on axioms: \[([^\]]*)\]"
        match = re.search(pattern, out)
        if match:
            axioms = {s.strip() for s in match[1].split(",") if s.strip()}
            if axioms - APPROVED:
                raise ValueError(f"{name} has unapproved axioms {axioms - APPROVED}")
        elif f"'{name}' does not depend on any axioms" not in out:
            raise ValueError(f"missing axiom trace for {name}")
    return "\n".join(log) + f"PASS {track} ({len(names)} named declarations)\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("track", choices=["F2", "F3"])
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    if args.track == "F2":
        trace = check("F2", ["F2Proof", "F2StreamProof"], F2)
    else:
        trace = check("F3", ["F3Proof", "F3Calibration"], F3, F3_HELPERS)
    if args.output:
        with args.output.open("x") as out:
            out.write(trace)
    print(trace)
