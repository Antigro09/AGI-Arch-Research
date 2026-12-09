"""Run the round-2 arms (results/round2/DECLARATION.md). Dev seeds only: this runner has
no held-out path at all. It reuses run_dev.run_one unchanged, so the training loop, the
budgets and the metrics are the round-1 ones. One JSON per (benchmark, arm, memory, seed)
in results/round2/<benchmark>/.

Example (from the repo root):
  python continual/run_round2.py --benchmark split --arms cbrD_all --memory 200 --seeds 0
"""
from __future__ import annotations

import argparse
import json
import os
import platform
import sys
import traceback

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import run_dev  # noqa: E402
from arms import ARMS  # noqa: E402
from arms_round2 import ROUND2_FLAGS, Round2CBR  # noqa: E402
from data import load_benchmark  # noqa: E402
from gate import int_predict  # noqa: E402

MAX_DEV_SEED = 99


def run_cell(tasks, arm_name, memory, seed, base_cfg=None):
    """Returns (cfg, result dict, arm). The arm is returned only for diagnostics."""
    cfg = dict(run_dev.DEFAULT_CFG if base_cfg is None else base_cfg, **ROUND2_FLAGS[arm_name])
    holder = {}

    def factory(c, rng, ledger):
        holder["arm"] = Round2CBR(c, rng, ledger)
        return holder["arm"]

    ARMS[arm_name] = factory  # in-memory registration; arms.py itself is not changed
    try:
        cfg_used, out = run_dev.run_one(tasks, arm_name, memory, seed, cfg)
    finally:
        ARMS.pop(arm_name, None)
    arm = holder["arm"]
    T = len(tasks)
    R = np.array(out["R"])
    floors = {int(k): v for k, v in out["arm_extra"]["floors"].items()}
    eps = out["arm_extra"]["eps"]
    # same formula as run_dev.run_one uses for "cbr"
    out["cert_margins"] = {
        str(j): float(min(R[t, j] for t in range(j, T)) - (floors[j] - eps)) for j in floors
    }
    out["over_budget"] = bool(
        any(u > b for u, b in zip(out["units_used_per_task"], out["budget_units_per_task"]))
    )
    # Uncertified diagnostic: the working (learner) weights at the end of the stream,
    # evaluated with the same integer inference as the deployed model.
    q = arm._q()
    per_task = [float((int_predict(q, t.x_test) == t.y_test).mean()) for t in tasks]
    out["working_final_per_task"] = per_task
    out["working_final_acc"] = float(np.mean(per_task))
    return cfg_used, out, arm


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--benchmark", choices=["split", "permuted"], required=True)
    ap.add_argument("--arms", nargs="+", default=list(ROUND2_FLAGS), choices=list(ROUND2_FLAGS))
    ap.add_argument("--memory", nargs="+", type=int, default=[200, 500, 2000])
    ap.add_argument("--seeds", nargs="+", type=int, default=[0, 1, 2, 3, 4])
    ap.add_argument("--data-root", default=os.path.join(HERE, "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "results", "round2"))
    ap.add_argument("--threads", type=int, default=4)
    ap.add_argument("--skip-existing", action="store_true")
    args = ap.parse_args()

    if any(s > MAX_DEV_SEED or s < 0 for s in args.seeds):
        sys.exit("run_round2.py runs dev seeds (0-99) only.")

    torch.set_num_threads(args.threads)
    tasks = load_benchmark(args.benchmark, args.data_root)
    out_dir = os.path.join(args.out, args.benchmark)
    os.makedirs(out_dir, exist_ok=True)

    for arm_name in args.arms:
        for M in args.memory:
            for seed in args.seeds:
                path = os.path.join(out_dir, f"{arm_name}_M{M}_s{seed}.json")
                if args.skip_existing and os.path.exists(path):
                    continue
                cfg = dict(run_dev.DEFAULT_CFG, **ROUND2_FLAGS[arm_name], memory=M)
                try:
                    cfg, res, _ = run_cell(tasks, arm_name, M, seed)
                except Exception as e:  # keep the grid going; nothing is hidden
                    if isinstance(e, ValueError) and "infeasible" in str(e):
                        res = {"infeasible": str(e)}  # same meaning as in run_dev
                    else:
                        res = {"error": traceback.format_exc()}
                rec = {
                    "benchmark": args.benchmark,
                    "arm": arm_name,
                    "memory": M,
                    "seed": seed,
                    "config": cfg,
                    "git_rev": run_dev.git_rev(),
                    "torch": torch.__version__,
                    "python": platform.python_version(),
                    "machine": platform.machine(),
                    "prereg_sha256": None,
                    **res,
                }
                with open(path, "w") as f:
                    json.dump(rec, f, indent=1)
                tag = "ERROR" if "error" in res else ("INFEASIBLE" if "infeasible" in res else "")
                print(f"{args.benchmark:8s} {arm_name:14s} M={M:<5d} seed={seed}  "
                      f"acc={res.get('acc', float('nan')):.4f}  bwt={res.get('bwt', float('nan')):+.4f}  "
                      f"working={res.get('working_final_acc', float('nan')):.4f}  "
                      f"over_budget={res.get('over_budget')} {tag}", flush=True)


if __name__ == "__main__":
    main()
