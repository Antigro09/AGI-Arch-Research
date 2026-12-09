"""Table of the timing pass (logs/08_timing_pass.sh): wall seconds per run with nothing else
running, next to accuracy and both metrics, and a check that every timing run reproduced
its dev result exactly.

Run from the repo root: python -I continual/results/round4/logs/09_timing_table.py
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
TIMING = os.path.join(ROOT4, "timing")
# The variant that was frozen when this timing pass was made (attempt 5). Addendum 1 replaced it
# with attempt 6, whose wall seconds are in 13_addendum_timing_table.py. Fixed here so that this
# table stays the record of the pass it describes.
FROZEN = "b1_a600_r99"
ROWS = {  # benchmark -> [(label, path under timing/, dev file pattern, scorer)]
    "split": [
        ("variant frozen at attempt 5", f"runs/{FROZEN}", os.path.join(ROOT4, "runs", FROZEN, "split", "s{s}.json"), "run"),
        ("baseline (a), 200 audit examples per task", "baseline_r3/a200", os.path.join(ROOT3, "split", "a200_M2000_s{s}.json"), "r3:200"),
        ("baseline (b), buffer 2000, minimum accuracy 0.80", "baseline_lid/m2000_acc80",
         os.path.join(ROOT4, "baseline_lid", "m2000_acc80", "split", "s{s}.json"), "lid"),
        ("baseline (b), extra: literal 200 iterations", "baseline_lid/m0_acc65_literal200",
         os.path.join(ROOT4, "baseline_lid", "m0_acc65_literal200", "split", "s{s}.json"), "lid"),
    ],
    "permuted": [
        ("variant frozen at attempt 5", f"runs/{FROZEN}", os.path.join(ROOT4, "runs", FROZEN, "permuted", "s{s}.json"), "run"),
        ("baseline (a), 100 audit examples per task", "baseline_r3/a100", os.path.join(ROOT3, "permuted", "a100_M2000_s{s}.json"), "r3:100"),
        ("baseline (b), no buffer, minimum accuracy 0.90", "baseline_lid/m0_acc90",
         os.path.join(ROOT4, "baseline_lid", "m0_acc90", "permuted", "s{s}.json"), "lid"),
        ("baseline (b), extra: literal 200 iterations", "baseline_lid/m0_acc65_literal200",
         os.path.join(ROOT4, "baseline_lid", "m0_acc65_literal200", "permuted", "s{s}.json"), "lid"),
    ],
}
SAME = ("acc", "R", "units_used_per_task", "memory_bytes")


def score(rec, how):
    if how == "run":
        return S.score_run(rec, "cp", "pooled_cp")
    if how == "lid":
        return S.score_lid(rec)
    return S.score_r3(rec, int(how.split(":")[1]))


def main():
    print("| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s, timing pass (range) | Wall s, dev run | Identical to the dev result |")
    print("|---|---|---|---|---|---|---|---|---|")
    all_same = True
    for b, rows in ROWS.items():
        label_b = S.BENCHMARKS[b][0]
        for label, what, dev_pattern, how in rows:
            t = [json.load(open(os.path.join(TIMING, what, b, f"s{s}.json"))) for s in S.SEEDS]
            d = [json.load(open(dev_pattern.format(s=s))) for s in S.SEEDS]
            same = all(x[k] == y[k] for x, y in zip(t, d) for k in SAME)
            same = same and all(x["arm_extra"].get("audit_counts") == y["arm_extra"].get("audit_counts") for x, y in zip(t, d))
            same = same and all(x["arm_extra"].get("certificates") == y["arm_extra"].get("certificates") for x, y in zip(t, d))
            all_same = all_same and same
            sc = [score(x, how) for x in t]
            wall = [x["wall_seconds"] for x in t]
            print(f"| {label_b} | {label} | {S.pts(np.mean([x['F1'] for x in sc]))} | {S.pts(np.mean([x['F2'] for x in sc]))} | "
                  f"{S.pts(np.mean([x['test_old'] for x in sc]))} | {S.pts(np.mean([x['acc'] for x in sc]))} | "
                  f"{np.mean(wall):.1f} ({min(wall):.1f} to {max(wall):.1f}) | {np.mean([y['wall_seconds'] for y in d]):.1f} | {'yes' if same else 'NO'} |")
    print()
    print("All timing runs identical to their dev results: " + ("yes" if all_same else "NO"))


if __name__ == "__main__":
    main()
