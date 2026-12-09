"""Wall seconds next to every accuracy and floor of addendum 1, from runs made one process at a
time (logs/11_addendum_dev_runs.sh and logs/12_addendum_timing_baseline_a.sh).

- The variant, the control and baseline (a) on Split CIFAR-10: the dev runs themselves.
- Baseline (a) on the two MNIST benchmarks: a rerun of the unchanged round-3 arm into
  timing_addendum/, which must equal the committed round-3 files.

Run from the repo root: python -I continual/results/round4/logs/13_addendum_timing_table.py
"""
import json
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
CONTINUAL = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, CONTINUAL)

import summarize_round4 as S  # noqa: E402

ROOT4 = os.path.join(CONTINUAL, "results", "round4")
ROOT3 = os.path.join(CONTINUAL, "results", "round3")
TIMING = os.path.join(ROOT4, "timing_addendum")
SAME = ("acc", "R", "units_used_per_task", "memory_bytes")


def rows():
    """(benchmark, label, key, scored runs, wall seconds, source). `key` names the row for the report."""
    out = []
    for b in S.ALL_BENCHMARKS:
        scored, recs = S.run_rows(ROOT4, S.VARIANT_RUN[b], b)
        out.append((b, "frozen variant (attempt 6, memory charged)", "variant", scored, [r["wall_seconds"] for r in recs], "dev run"))
        if b in S.BENCHMARKS:
            for a in sorted({S.HELDOUT_A[1][b], S.HELDOUT_A[2][b]}, reverse=True):
                t = S.load_dir(os.path.join(TIMING, "baseline_r3", f"a{a}", b))
                d = [json.load(open(os.path.join(ROOT3, b, f"a{a}_M2000_s{s}.json"))) for s in S.SEEDS]
                same = all(x[k] == y[k] for x, y in zip(t, d) for k in SAME)
                same = same and all(x["arm_extra"].get("audit_counts") == y["arm_extra"].get("audit_counts") for x, y in zip(t, d))
                out.append((b, f"baseline (a), {a} audit examples per task", f"a{a}", [S.score_r3(x, a) for x in t],
                            [x["wall_seconds"] for x in t], "timing rerun, identical to the round-3 file: " + ("yes" if same else "NO")))
        else:
            for a in S.CIFAR_A_SIZES:
                scored, recs = S.run_rows(ROOT4, S.CIFAR_A_RUN.format(a=a), b)
                out.append((b, f"baseline (a) recipe, {a} audit examples per task", f"a{a}", scored, [r["wall_seconds"] for r in recs], "dev run"))
        recs = S.load_dir(os.path.join(ROOT4, "control", S.CONTROL_RUN[b], b))
        T = len(recs[0]["R"])
        scored = [{"F1": None, "F2": None, "test_old": float(np.mean(r["R"][-1][: T - 1])), "acc": r["acc"]} for r in recs]
        out.append((b, "control: uncertified 1-bit replay (certifies nothing)", "control", scored, [r["wall_seconds"] for r in recs], "dev run"))
    return out


def walls() -> dict:
    return {(b, key): float(np.mean(w)) for b, _, key, _, w, _ in rows()}


def main():
    print("| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s per run (range over seeds) | Source of the wall seconds |")
    print("|---|---|---|---|---|---|---|---|")
    ok = True
    for b, label, _, scored, w, source in rows():
        def mean(k):
            return "none" if scored[0][k] is None else S.pts(np.mean([x[k] for x in scored]))

        ok = ok and "NO" not in source
        print(f"| {S.ALL_BENCHMARKS[b][0]} | {label} | {mean('F1')} | {mean('F2')} | {mean('test_old')} | {mean('acc')} | "
              f"{np.mean(w):.1f} ({min(w):.1f} to {max(w):.1f}) | {source} |")
    print()
    print("All timing reruns identical to their round-3 files: " + ("yes" if ok else "NO"))


if __name__ == "__main__":
    main()
