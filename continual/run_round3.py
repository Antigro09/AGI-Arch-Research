"""Run the round-3 certification cost curve (results/round3/DECLARATION.md). Dev seeds only:
this runner has no held-out path at all. It reuses run_dev.run_one unchanged, so the
training loop, the budgets and the accuracy metrics are the round-1 ones. One JSON per
(benchmark, audit size, total memory, seed) in results/round3/<benchmark>/.

Example (from the repo root):
  python continual/run_round3.py --benchmark split --audit 10 --memory 200 --seeds 0

If the disjointness assertion fires, the runner writes what happened, drops a marker file
that stops every other round-3 process before its next run, and exits with status 3.
"""
from __future__ import annotations

import argparse
import dataclasses
import hashlib
import json
import os
import platform
import sys
import traceback

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import data  # noqa: E402
import run_dev  # noqa: E402
from arms import ARMS, Arm  # noqa: E402
from arms_round3 import ARM_NAME, AuditedReplay, AuditLeakError, tag_labels  # noqa: E402
from gate import clopper_pearson_lb  # noqa: E402

MAX_DEV_SEED = 99
AUDIT_SIZES = [10, 25, 50, 100, 200, 500]  # per task, declared
MEMORY = [200, 500, 2000, 10000]  # total, declared
DELTA = 0.05
STOP_MARKER = "DISJOINTNESS_VIOLATION.txt"
CODE_FILES = ["arms.py", "gate.py", "data.py", "run_dev.py", "arms_round3.py", "run_round3.py"]


def scrub(text: str) -> str:
    """Remove machine-local paths from text that is written to a committed file."""
    return text.replace(os.path.dirname(HERE), "<repo>").replace(os.path.expanduser("~"), "<home>")


def feasible(a: int, M: int, T: int) -> bool:
    """Declared rule: a cell is run only if at least one replay slot is left."""
    return a >= 1 and a * T <= M - 1


def code_sha256() -> str:
    h = hashlib.sha256()
    for name in CODE_FILES:
        h.update(name.encode())
        h.update(open(os.path.join(HERE, name), "rb").read())
    return h.hexdigest()


def source_indices(benchmark: str, data_root: str, tasks):
    """MNIST training-image index of every row of x_train and x_pool, per task. Rebuilt by
    repeating data.py's split with the same seeds, then checked row by row against the
    arrays data.py returned. Returns ([(train_idx, pool_idx), ...], number of images)."""
    xtr, ytr, _, _ = data.load_mnist(data_root)
    built = []
    if benchmark == "split":
        rng = np.random.default_rng(data.BENCHMARK_SEED)
        for a, b in [(0, 1), (2, 3), (4, 5), (6, 7), (8, 9)]:
            g = np.flatnonzero((ytr == a) | (ytr == b))
            idx = rng.permutation(len(g))
            n_pool = int(round(data.HELDOUT_FRACTION * len(g)))
            built.append((g[idx[n_pool:]], g[idx[:n_pool]], None))
    elif benchmark == "permuted":
        for t in range(len(tasks)):
            rng = np.random.default_rng(data.BENCHMARK_SEED + t)
            perm = np.arange(784) if t == 0 else rng.permutation(784)
            idx = rng.permutation(len(ytr))
            n_pool = int(round(data.HELDOUT_FRACTION * len(ytr)))
            built.append((idx[n_pool:], idx[:n_pool], perm))
    else:
        raise ValueError(f"unknown benchmark {benchmark!r}")
    if len(built) != len(tasks):
        raise RuntimeError("rebuilt split has a different number of tasks than data.py")
    for task, (tr, po, perm) in zip(tasks, built):
        src = xtr if perm is None else xtr[:, perm]
        same = (
            np.array_equal(src[tr], task.x_train)
            and np.array_equal(ytr[tr], task.y_train)
            and np.array_equal(src[po], task.x_pool)
            and np.array_equal(ytr[po], task.y_pool)
        )
        if not same:
            raise RuntimeError(f"rebuilt example indices do not match data.py's arrays for {task.name}")
        if np.intersect1d(tr, po).size:
            raise RuntimeError(f"data.py's pool and training rows of {task.name} share an MNIST index")
    return [(tr, po) for tr, po, _ in built], len(ytr)


def tag_tasks(tasks, indices, n_images: int):
    """Copies of the tasks whose y_train and y_pool carry the example id
    task * n_images + MNIST index. Pixels, test sets and everything else are untouched."""
    out = []
    for t, (task, (tr, po)) in enumerate(zip(tasks, indices)):
        out.append(
            dataclasses.replace(
                task,
                y_train=tag_labels(task.y_train, t * n_images + tr),
                y_pool=tag_labels(task.y_pool, t * n_images + po),
            )
        )
    return out


def pool_twins(tasks):
    """Per task: which pool rows have a pixel-identical row with the same label in the same
    task's training data. Reported only; identity for the assertion is the MNIST index."""
    out = []
    for task in tasks:
        keys = {x.tobytes() + bytes([int(y)]) for x, y in zip(task.x_train, task.y_train)}
        out.append(np.array([x.tobytes() + bytes([int(y)]) in keys for x, y in zip(task.x_pool, task.y_pool)]))
    return out


def run_cell(tagged_tasks, n_images, a, memory, seed, twins=None, base_cfg=None):
    """Returns (cfg, result dict, arm). The arm is returned only for tests and diagnostics."""
    T = len(tagged_tasks)
    cfg = dict(
        run_dev.DEFAULT_CFG if base_cfg is None else base_cfg,
        r3_audit_per_task=a,
        r3_audit_seed=seed,
        r3_n_example_ids=T * n_images,
    )
    holder = {}

    def factory(c, rng, ledger):
        holder["arm"] = AuditedReplay(c, rng, ledger)
        return holder["arm"]

    ARMS[ARM_NAME] = factory  # in-memory registration; arms.py itself is not changed
    try:
        cfg_used, out = run_dev.run_one(tagged_tasks, ARM_NAME, memory, seed, cfg)
    finally:
        ARMS.pop(ARM_NAME, None)
    arm = holder["arm"]
    R = np.array(out["R"])
    out["over_budget"] = bool(
        any(u > b for u, b in zip(out["units_used_per_task"], out["budget_units_per_task"]))
    )

    # Floors under the declared reading: every floor of the run holds at once at 95%.
    n_bounds = T * (T + 1) // 2
    delta_each = DELTA / n_bounds
    floors = []
    for entry in out["arm_extra"]["audit_counts"]:
        t = entry["after_task"]
        row = {}
        for j, k in entry["correct"].items():
            row[j] = {
                "correct": k,
                "n": a,
                "floor": clopper_pearson_lb(k, a, delta_each),
                "test_acc": float(R[t, int(j)]),
            }
        floors.append({"after_task": t, "tasks": row})
    final = floors[-1]["tasks"]
    old = [str(j) for j in range(T - 1)]
    out["delta_each"] = delta_each
    out["floors"] = floors
    out["gap_old_tasks"] = {j: final[j]["test_acc"] - final[j]["floor"] for j in old}
    out["mean_gap_old_tasks"] = float(np.mean([out["gap_old_tasks"][j] for j in old]))

    # Diagnostic: the same weights with the float forward pass the replay baseline uses.
    per_task_float = [float((Arm.predict(arm, t.x_test) == t.y_test).mean()) for t in tagged_tasks]
    out["acc_float"] = float(np.mean(per_task_float))

    # Reported counts (declaration, section 4). Neither is part of the assertion.
    trained = arm.trained.reshape(T, n_images)
    audit = arm.is_audit.reshape(T, n_images)
    tasks_training_image = trained.sum(axis=0)
    cross = sum(int((audit[j] & ((tasks_training_image - trained[j]) > 0)).sum()) for j in range(T))
    out["audit_examples_whose_image_was_trained_in_another_task"] = cross
    if twins is not None:
        out["audit_examples_with_pixel_twin_in_own_training_data"] = int(
            sum(int(twins[j][rows].sum()) for j, rows in arm.audit_pool_rows.items())
        )
    return cfg_used, out, arm


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--benchmark", choices=["split", "permuted"], required=True)
    ap.add_argument("--audit", nargs="+", type=int, default=AUDIT_SIZES, choices=AUDIT_SIZES)
    ap.add_argument("--memory", nargs="+", type=int, default=MEMORY, choices=MEMORY)
    ap.add_argument("--seeds", nargs="+", type=int, default=[0, 1, 2, 3, 4])
    ap.add_argument("--data-root", default=os.path.join(HERE, "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "results", "round3"))
    ap.add_argument("--threads", type=int, default=4)
    ap.add_argument("--skip-existing", action="store_true")
    args = ap.parse_args()

    if any(s > MAX_DEV_SEED or s < 0 for s in args.seeds):
        sys.exit("run_round3.py runs dev seeds (0-99) only.")

    torch.set_num_threads(args.threads)
    marker = os.path.join(args.out, STOP_MARKER)
    tasks = data.load_benchmark(args.benchmark, args.data_root)
    T = len(tasks)
    indices, n_images = source_indices(args.benchmark, args.data_root, tasks)
    tagged = tag_tasks(tasks, indices, n_images)
    twins = pool_twins(tasks)
    out_dir = os.path.join(args.out, args.benchmark)
    os.makedirs(out_dir, exist_ok=True)
    sha = code_sha256()

    for M in args.memory:
        for a in args.audit:
            if not feasible(a, M, T):
                continue
            for seed in args.seeds:
                if os.path.exists(marker):
                    sys.exit(f"stopped: {STOP_MARKER} exists (a disjointness assertion fired).")
                path = os.path.join(out_dir, f"a{a}_M{M}_s{seed}.json")
                if args.skip_existing and os.path.exists(path):
                    continue
                cfg = dict(run_dev.DEFAULT_CFG, r3_audit_per_task=a, memory=M)
                leak = None
                try:
                    cfg, res, _ = run_cell(tagged, n_images, a, M, seed, twins)
                except AuditLeakError:
                    leak = scrub(traceback.format_exc())
                    res = {"disjointness_violation": leak}
                except Exception:  # keep the grid going; nothing is hidden
                    res = {"error": scrub(traceback.format_exc())}
                rec = {
                    "benchmark": args.benchmark,
                    "arm": ARM_NAME,
                    "audit_per_task": a,
                    "memory": M,
                    "seed": seed,
                    "config": cfg,
                    "git_rev": run_dev.git_rev(),
                    "code_sha256": sha,
                    "torch": torch.__version__,
                    "python": platform.python_version(),
                    "machine": platform.machine(),
                    "prereg_sha256": None,
                    **res,
                }
                with open(path, "w") as f:
                    json.dump(rec, f, indent=1)
                if leak is not None:
                    with open(marker, "w") as f:
                        f.write(f"{args.benchmark} a={a} M={M} seed={seed}\n{leak}")
                    print(f"DISJOINTNESS ASSERTION FIRED: {args.benchmark} a={a} M={M} seed={seed}", flush=True)
                    sys.exit(3)
                tag = "ERROR" if "error" in res else ""
                print(f"{args.benchmark:8s} a={a:<4d} M={M:<6d} seed={seed}  "
                      f"acc={res.get('acc', float('nan')):.4f}  "
                      f"mean_gap_old={res.get('mean_gap_old_tasks', float('nan')):.4f}  "
                      f"over_budget={res.get('over_budget')} {tag}", flush=True)


if __name__ == "__main__":
    main()
