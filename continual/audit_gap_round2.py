"""Diagnostic, added after the round-2 Split results were seen (not in the declaration,
used in no rule): how does the deployed model score on the stored audit examples compared
with the test set at the end of the stream? With audit reuse (arms C, D) the audit examples
are trained on, so audit accuracy can stay high while test accuracy falls.

Runs are deterministic, so each cell is run again exactly as in the grid and checked
against the stored grid result (`matches_grid`). Nothing in results/round2/<benchmark>/ is
read for anything else or written.

  python continual/audit_gap_round2.py --benchmark split
"""
from __future__ import annotations

import argparse
import json
import os
import sys

import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

from arms_round2 import ROUND2_FLAGS  # noqa: E402
from data import load_benchmark  # noqa: E402
from run_round2 import MAX_DEV_SEED, run_cell  # noqa: E402


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--benchmark", choices=["split", "permuted"], required=True)
    ap.add_argument("--arms", nargs="+", default=list(ROUND2_FLAGS), choices=list(ROUND2_FLAGS))
    ap.add_argument("--memory", nargs="+", type=int, default=[200, 500, 2000])
    ap.add_argument("--seeds", nargs="+", type=int, default=[0, 1, 2, 3, 4])
    ap.add_argument("--data-root", default=os.path.join(HERE, "data"))
    ap.add_argument("--grid", default=os.path.join(HERE, "results", "round2"))
    ap.add_argument("--out", default=os.path.join(HERE, "results", "round2", "audit_gap"))
    ap.add_argument("--threads", type=int, default=4)
    ap.add_argument("--skip-existing", action="store_true")
    args = ap.parse_args()
    if any(s > MAX_DEV_SEED or s < 0 for s in args.seeds):
        sys.exit("dev seeds (0-99) only.")

    torch.set_num_threads(args.threads)
    tasks = load_benchmark(args.benchmark, args.data_root)
    out_dir = os.path.join(args.out, args.benchmark)
    os.makedirs(out_dir, exist_ok=True)
    for arm_name in args.arms:
        for M in args.memory:
            for seed in args.seeds:
                name = f"{arm_name}_M{M}_s{seed}.json"
                path = os.path.join(out_dir, name)
                if args.skip_existing and os.path.exists(path):
                    continue
                grid_path = os.path.join(args.grid, args.benchmark, name)
                grid = json.load(open(grid_path)) if os.path.exists(grid_path) else None
                _, out, arm = run_cell(tasks, arm_name, M, seed)
                rows = []
                for j in sorted(arm.gate.audits):
                    xa, ya = arm.gate.audits[j]
                    correct = int((arm.predict(xa) == ya).sum())  # deployed model
                    rows.append(
                        {
                            "task": j,
                            "audit_n": int(len(ya)),
                            "audit_correct_final": correct,
                            "audit_acc_final": correct / len(ya),
                            "test_acc_final": out["R"][-1][j],
                            "test_acc_at_finish": out["R"][j][j],
                            "floor": out["arm_extra"]["floors"][str(j)],
                        }
                    )
                rec = {
                    "benchmark": args.benchmark,
                    "arm": arm_name,
                    "memory": M,
                    "seed": seed,
                    "acc": out["acc"],
                    "matches_grid": None if grid is None else bool(grid.get("R") == out["R"]),
                    "audit_replay_draws": out["arm_extra"]["audit_replay_draws"],
                    "tasks": rows,
                }
                with open(path, "w") as f:
                    json.dump(rec, f, indent=1)
                old = [r for r in rows if r["task"] < len(tasks) - 1]
                gap = sum(r["audit_acc_final"] - r["test_acc_final"] for r in old) / len(old)
                print(f"{args.benchmark:8s} {arm_name:14s} M={M:<5d} seed={seed}  acc={out['acc']:.4f}  "
                      f"matches_grid={rec['matches_grid']}  old-task audit minus test={gap:+.4f}", flush=True)


if __name__ == "__main__":
    main()
