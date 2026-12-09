"""Run the Stage S1 grid. Dev seeds only (0-99) unless --heldout and a locked
PREREG_S1.md exist. One JSON per (benchmark, arm, memory, seed).

Example (from the repo root):
  python continual/run_dev.py --benchmark split --arms finetune cumulative --seeds 0
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import platform
import subprocess
import sys
import time

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

from arms import ARMS, MEMORY_ARMS, Ledger  # noqa: E402
from data import load_benchmark  # noqa: E402

DEFAULT_CFG = {
    "hidden": 400,
    "lr": 1e-3,
    "batch": 128,
    "epochs": 2,  # compute budget per task = epochs * n_train * 3 units, for every arm
    # DEV hyperparameters (tune on dev seeds only, then freeze in PREREG_S1.md)
    "ewc_lambda": 5000.0,
    "ewc_gamma": 1.0,
    "ewc_fisher_samples": 200,
    "si_c": 1.0,
    "si_xi": 0.1,
    "lwf_alpha": 1.0,
    "lwf_T": 2.0,
    "cbr_K": 50,
    "cbr_retries": 3,
    "audit_share": 0.5,
    "eps": 0.02,
    "delta": 0.05,
    "max_evaluations": 20000,
    "bound": "hoeffding",
}
HELDOUT_MIN_SEED = 100


def git_rev() -> str:
    try:
        return subprocess.check_output(["git", "rev-parse", "HEAD"], cwd=HERE, text=True).strip()
    except Exception:
        return "unknown"


def accuracy(arm, task) -> float:
    return float((arm.predict(task.x_test) == task.y_test).mean())


def run_one(tasks, arm_name, memory, seed, cfg):
    torch.manual_seed(seed)
    rng = np.random.default_rng(seed)
    ledger = Ledger()
    cfg = dict(cfg, memory=memory, n_tasks=len(tasks))
    arm = ARMS[arm_name](cfg, rng, ledger)
    T = len(tasks)
    budgets = [cfg["epochs"] * len(t.y_train) * 3 for t in tasks]
    R = np.full((T, T), np.nan)
    units = []
    t0 = time.time()

    def train(x, y, limit):
        order, pos = rng.permutation(len(y)), 0
        while ledger.task_units + arm.step_cost() <= limit:
            nb = arm.new_batch_size() if hasattr(arm, "new_batch_size") else arm.batch
            if pos + nb > len(y):
                order, pos = rng.permutation(len(y)), 0
            idx = order[pos : pos + nb]
            pos += nb
            arm.step(x[idx], y[idx])

    if arm.offline:
        x = np.concatenate([t.x_train for t in tasks])
        y = np.concatenate([t.y_train for t in tasks])
        ledger.new_task()
        train(x, y, sum(budgets))
        units.append(ledger.task_units)
        R[T - 1] = [accuracy(arm, t) for t in tasks]
    else:
        for i, task in enumerate(tasks):
            ledger.new_task()
            arm.begin_task(i, task)
            train(task.x_train, task.y_train, budgets[i] - arm.end_task_reserve(i, task))
            arm.end_task(i, task)
            units.append(ledger.task_units)
            R[i] = [accuracy(arm, t) for t in tasks]

    final = R[T - 1]
    out = {
        "acc": float(np.mean(final)),
        "R": R.tolist(),
        "budget_units_per_task": budgets,
        "units_used_per_task": units,
        "memory_bytes": arm.memory_bytes(),
        "wall_seconds": time.time() - t0,
        "arm_extra": arm.extra(),
    }
    if not arm.offline:
        out["bwt"] = float(np.mean([final[j] - R[j, j] for j in range(T - 1)]))
        out["max_forgetting"] = float(max(np.nanmax(R[j:, j]) - final[j] for j in range(T - 1)))
    if arm_name == "cbr":
        floors = {int(k): v for k, v in out["arm_extra"]["floors"].items()}
        eps = out["arm_extra"]["eps"]
        # margin >= 0 means the test accuracy is consistent with the certificate
        out["cert_margins"] = {
            str(j): float(min(R[t, j] for t in range(j, T)) - (floors[j] - eps)) for j in floors
        }
    return cfg, out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--benchmark", choices=["split", "permuted"], required=True)
    ap.add_argument("--arms", nargs="+", default=["finetune", "joint", "cumulative", "er", "ewc", "si", "lwf", "cbr"])
    ap.add_argument("--memory", nargs="+", type=int, default=[200, 500, 2000])
    ap.add_argument("--seeds", nargs="+", type=int, default=[0, 1, 2, 3, 4])
    ap.add_argument("--data-root", default=os.path.join(HERE, "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "results", "dev"))
    ap.add_argument("--threads", type=int, default=4)
    ap.add_argument("--heldout", action="store_true")
    ap.add_argument("--skip-existing", action="store_true")
    args = ap.parse_args()

    prereg_hash = None
    if any(s >= HELDOUT_MIN_SEED for s in args.seeds):
        prereg = os.path.join(HERE, "PREREG_S1.md")
        if not args.heldout or not os.path.exists(prereg) or "STATUS: LOCKED" not in open(prereg).read():
            sys.exit("Held-out seeds (>=100) need --heldout and a PREREG_S1.md marked 'STATUS: LOCKED'.")
        prereg_hash = hashlib.sha256(open(prereg, "rb").read()).hexdigest()
    elif args.heldout:
        sys.exit("--heldout given but no held-out seeds requested.")

    torch.set_num_threads(args.threads)
    tasks = load_benchmark(args.benchmark, args.data_root)
    out_dir = os.path.join(args.out, args.benchmark)
    os.makedirs(out_dir, exist_ok=True)

    for arm_name in args.arms:
        mems = args.memory if arm_name in MEMORY_ARMS else [0]
        for M in mems:
            for seed in args.seeds:
                path = os.path.join(out_dir, f"{arm_name}_M{M}_s{seed}.json")
                if args.skip_existing and os.path.exists(path):
                    continue
                try:
                    cfg, res = run_one(tasks, arm_name, M, seed, DEFAULT_CFG)
                except ValueError as e:  # e.g. cbr infeasible at this memory
                    cfg, res = dict(DEFAULT_CFG, memory=M), {"infeasible": str(e)}
                rec = {
                    "benchmark": args.benchmark,
                    "arm": arm_name,
                    "memory": M,
                    "seed": seed,
                    "config": cfg,
                    "git_rev": git_rev(),
                    "torch": torch.__version__,
                    "python": platform.python_version(),
                    "machine": platform.machine(),
                    "prereg_sha256": prereg_hash,
                    **res,
                }
                with open(path, "w") as f:
                    json.dump(rec, f, indent=1)
                print(f"{args.benchmark:8s} {arm_name:10s} M={M:<5d} seed={seed}  "
                      f"acc={res.get('acc', float('nan')):.4f}  bwt={res.get('bwt', float('nan')):+.4f}", flush=True)


if __name__ == "__main__":
    main()
