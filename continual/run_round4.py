"""Round-4 runner (results/round4/DECLARATION.md). Total memory is always 2000 examples
(1,570,000 bytes on MNIST). Dev seeds 0-4 by default. One JSON per (what, benchmark, seed).

Three things can be run (from the repo root):

  a round-4 run configuration (the learner and what it stores; bounds are applied later
  by summarize_round4.py, so attempts that differ only in the bound share a run):
    python continual/run_round4.py --benchmark split --codec b1 --audit 600

  the prior-art baseline `lid`:
    python continual/run_round4.py --benchmark split --baseline lid --lid-memory 0 --lid-min-acc 0.65

  the round-3 arm, unchanged (on dev its numbers come from the committed round-3 files; this
  path exists for the held-out run):
    python continual/run_round4.py --benchmark split --baseline r3 --audit 200

Added by addendum 1 to the declaration (results/round4/DECLARATION_ADDENDUM_1.md):

  the variant with the outcome log and the example ids charged to the memory budget:
    python continual/run_round4.py --benchmark split --codec b1 --audit 600 --replay-bytes 99 --charged

  the uncertified control (the same replay learner on the same 1-bit rows, no audit):
    python continual/run_round4.py --benchmark split --control

  Split CIFAR-10 (--benchmark split_cifar10): total memory is 2000 x 3073 bytes. Baseline (a)
  there is the round-3 recipe through this runner: --codec u8 --audit 50 (or 100, 200).

Dev seeds are 0 to 4. Held-out seeds (100 to 119) are refused unless --heldout is given and
continual/PREREG_R4.md exists with the line "STATUS: LOCKED". Round 4 does not create that
file. No other seed runs.

If the disjointness assertion fires, the runner writes what happened, drops a marker file
that stops every other round-4 process before its next run, and exits with status 3.
"""
from __future__ import annotations

import argparse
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
import data_cifar  # noqa: E402
import run_dev  # noqa: E402
import run_round3  # noqa: E402
from arms import ARMS, Arm  # noqa: E402
from arms_round3 import AuditLeakError, audit_order, untag  # noqa: E402
from arms_round4 import ARM_NAME, CONTROL_NAME, MNIST_DIM, ControlReplay, Round4Arm, b1_bytes, pack_b1  # noqa: E402

MEMORY = 2000  # fixed in the declaration
DEV_SEEDS = [0, 1, 2, 3, 4]
HELDOUT_SEEDS = list(range(100, 120))
LOCK_FILE = "PREREG_R4.md"
STOP_MARKER = "DISJOINTNESS_VIOLATION.txt"
LID_MAX_CALLS = {"split": 7, "permuted": 3}  # the paper's class- and domain-incremental values
CODE_FILES = [
    "arms.py", "gate.py", "data.py", "run_dev.py", "lid.py", "arms_round3.py", "run_round3.py",
    "arms_round4.py", "bounds_round4.py", "run_round4.py", "data_cifar.py",
]
INPUT_DIM = {"split": MNIST_DIM, "permuted": MNIST_DIM, "split_cifar10": data_cifar.INPUT_DIM}
ADDENDUM = "DECLARATION_ADDENDUM_1.md"


def code_sha256() -> str:
    h = hashlib.sha256()
    for name in CODE_FILES:
        h.update(name.encode())
        h.update(open(os.path.join(HERE, name), "rb").read())
    return h.hexdigest()


def file_sha256(path: str):
    return hashlib.sha256(open(path, "rb").read()).hexdigest() if os.path.exists(path) else None


def run_name(codec: str, audit: int, replay_bytes: int, charged: bool = False) -> str:
    return f"{codec}_a{audit}_r{replay_bytes}" + ("_charged" if charged else "")


def control_name(input_dim: int) -> str:
    return f"b1_r{b1_bytes(input_dim)}"


def load_tasks(benchmark: str, data_root: str, with_indices: bool = True):
    """(tasks, per-task example indices or None, number of training images or None)."""
    if benchmark == "split_cifar10":
        return data_cifar.split_cifar10(data_root)
    tasks = data.load_benchmark(benchmark, data_root)
    if not with_indices:
        return tasks, None, None
    indices, n_images = run_round3.source_indices(benchmark, data_root, tasks)
    return tasks, indices, n_images


def run_variant(tagged_tasks, n_images, codec, audit, replay_bytes, seed, twins=None, base_cfg=None, memory=MEMORY,
                charged=False, input_dim=MNIST_DIM):
    """One round-4 run. Returns (cfg, result dict, arm); the arm is for tests only."""
    T = len(tagged_tasks)
    cfg = dict(
        run_dev.DEFAULT_CFG if base_cfg is None else base_cfg,
        r4_codec=codec,
        r4_audit_per_task=audit,
        r4_replay_bytes=replay_bytes,
        r3_audit_seed=seed,
        r3_n_example_ids=T * n_images,
    )
    if charged:  # the two keys of addendum 1 are recorded only where they are not the default
        cfg["r4_charged"] = True
    if input_dim != MNIST_DIM:
        cfg["r4_input_dim"] = input_dim
    holder = {}

    def factory(c, rng, ledger):
        holder["arm"] = Round4Arm(c, rng, ledger)
        return holder["arm"]

    ARMS[ARM_NAME] = factory  # in-memory registration; arms.py is not changed by this
    try:
        cfg_used, out = run_dev.run_one(tagged_tasks, ARM_NAME, memory, seed, cfg)
    finally:
        ARMS.pop(ARM_NAME, None)
    arm = holder["arm"]
    out["over_budget"] = bool(any(u > b for u, b in zip(out["units_used_per_task"], out["budget_units_per_task"])))
    # Diagnostic: the same weights and the same input reduction with the float forward pass.
    out["acc_float"] = float(
        np.mean([(Arm.predict(arm, arm._enc(t.x_test)) == t.y_test).mean() for t in tagged_tasks])
    )
    # Reported counts (declaration, section 11). Neither is part of the assertion.
    trained = arm.trained.reshape(T, n_images)
    audit_ids = arm.is_audit.reshape(T, n_images)
    tasks_training_image = trained.sum(axis=0)
    out["audit_examples_whose_image_was_trained_in_another_task"] = sum(
        int((audit_ids[j] & ((tasks_training_image - trained[j]) > 0)).sum()) for j in range(T)
    )
    # The pool rows that were drawn, again from the seed (a charged arm does not keep them).
    rows_drawn = {
        j: audit_order(arm.audit_seed, j, len(t.y_pool))[: arm.audit_per_task] for j, t in enumerate(tagged_tasks)
    }
    if any(not np.array_equal(rows, rows_drawn[j]) for j, rows in arm.audit_pool_rows.items()):
        raise RuntimeError("the audit rows recomputed from the seed are not the rows the arm drew")
    if twins is not None:
        out["audit_examples_with_pixel_twin_in_own_training_data"] = int(
            sum(int(twins[j][rows].sum()) for j, rows in rows_drawn.items())
        )
    if codec != "u8":
        # Two different images can become the same input after the reduction. Counted on
        # what the system sees: audit examples whose reduced input and label equal those of
        # a training row of the same task. Reported, not part of the assertion.
        n_twin = 0
        for j, rows in rows_drawn.items():
            t = tagged_tasks[j]
            keys = {x.tobytes() + bytes([int(y)]) for x, y in zip(pack_b1(arm._enc(t.x_train)), untag(t.y_train)[1])}
            xa, ya = pack_b1(arm._enc(t.x_pool[rows])), untag(t.y_pool[rows])[1]
            n_twin += sum(x.tobytes() + bytes([int(y)]) in keys for x, y in zip(xa, ya))
        out["audit_examples_with_reduced_input_twin_in_own_training_data"] = int(n_twin)
    return cfg_used, out, arm


def run_control(tasks, seed, base_cfg=None, memory=MEMORY, input_dim=MNIST_DIM):
    """The uncertified control of addendum 1 through the unchanged run_dev.run_one. It gets
    the plain tasks: it has no audit sets, so there is nothing to tag or to check."""
    cfg = dict(run_dev.DEFAULT_CFG if base_cfg is None else base_cfg)
    if input_dim != MNIST_DIM:
        cfg["r4_input_dim"] = input_dim
    holder = {}

    def factory(c, rng, ledger):
        holder["arm"] = ControlReplay(c, rng, ledger)
        return holder["arm"]

    ARMS[CONTROL_NAME] = factory
    try:
        cfg_used, out = run_dev.run_one(tasks, CONTROL_NAME, memory, seed, cfg)
    finally:
        ARMS.pop(CONTROL_NAME, None)
    out["over_budget"] = bool(any(u > b for u, b in zip(out["units_used_per_task"], out["budget_units_per_task"])))
    return cfg_used, out, holder["arm"]


def run_lid(tasks, benchmark, lid_memory, min_acc, literal, seed, base_cfg=None):
    """The prior-art baseline through the unchanged run_dev.run_one."""
    cfg = dict(
        run_dev.DEFAULT_CFG if base_cfg is None else base_cfg,
        lid_min_acc=min_acc,
        lid_max_calls=LID_MAX_CALLS[benchmark],
        lid_cert_n=min(len(t.y_pool) for t in tasks),  # the same certificate size for every task
    )
    if literal:
        cfg["lid_max_iters"] = cfg.get("lid_iters", 200)  # the paper's 200 iterations and no more
    cfg_used, out = run_dev.run_one(tasks, "lid", lid_memory, seed, cfg)
    out["over_budget"] = bool(any(u > b for u, b in zip(out["units_used_per_task"], out["budget_units_per_task"])))
    return cfg_used, out


def lid_name(lid_memory: int, min_acc: float, literal: bool) -> str:
    return f"m{lid_memory}_acc{int(round(100 * min_acc))}" + ("_literal200" if literal else "")


def is_locked(lock_path: str) -> bool:
    """A preregistration counts as locked only if one whole line of it is 'STATUS: LOCKED'.
    A sentence that merely mentions the phrase does not count."""
    if not os.path.exists(lock_path):
        return False
    return any(line.strip() == "STATUS: LOCKED" for line in open(lock_path).read().splitlines())


def check_seeds(seeds, heldout: bool, lock_path: str):
    """Dev seeds are 0-4 and need nothing. Held-out seeds are 100-119 and need --heldout and
    a locked preregistration. Nothing else runs. Returns the lock file's hash, or None on dev."""
    all_dev = all(s in DEV_SEEDS for s in seeds)
    all_heldout = all(s in HELDOUT_SEEDS for s in seeds)
    if not seeds or not (all_dev or all_heldout):
        sys.exit("run_round4.py runs dev seeds 0-4, or held-out seeds 100-119 with --heldout; never a mix.")
    if all_heldout:
        if not heldout or not is_locked(lock_path):
            sys.exit(f"Held-out seeds (>=100) need --heldout and a {LOCK_FILE} with the line 'STATUS: LOCKED'.")
        return file_sha256(lock_path)
    if heldout:
        sys.exit("--heldout given but no held-out seeds requested.")
    return None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--benchmark", choices=["split", "permuted", "split_cifar10"], required=True)
    ap.add_argument("--baseline", choices=["lid", "r3"], default=None)
    ap.add_argument("--control", action="store_true", help="the uncertified 1-bit replay control (addendum 1)")
    ap.add_argument("--codec", choices=["u8", "b1"], default=None, help="default u8; variant runs only")
    ap.add_argument("--audit", type=int, default=None, help="audit examples per task")
    ap.add_argument("--replay-bytes", type=int, default=None, help="default: a raw example (785, or 3073 on CIFAR)")
    ap.add_argument("--charged", action="store_true", help="charge example ids, the outcome log and the counts (addendum 1)")
    ap.add_argument("--lid-memory", type=int, choices=[0, MEMORY], default=0)
    ap.add_argument("--lid-min-acc", type=float, default=0.65)
    ap.add_argument("--lid-literal", action="store_true", help="the paper's 200 iterations and no more")
    ap.add_argument("--seeds", nargs="+", type=int, default=DEV_SEEDS)
    ap.add_argument("--data-root", default=os.path.join(HERE, "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "results", "round4"))
    ap.add_argument("--threads", type=int, default=4)
    ap.add_argument("--heldout", action="store_true")
    ap.add_argument("--skip-existing", action="store_true")
    args = ap.parse_args()

    prereg_hash = check_seeds(args.seeds, args.heldout, os.path.join(HERE, LOCK_FILE))
    input_dim = INPUT_DIM[args.benchmark]
    variant_only = args.charged or args.codec is not None or args.replay_bytes is not None
    if args.control and (args.baseline or variant_only or args.audit is not None):
        sys.exit("--control takes no baseline, no audit size, no codec, no row size and no charging: "
                 "it stores 1-bit replay rows only")
    if args.baseline and variant_only:
        sys.exit("--baseline runs a baseline arm as it is: --codec, --replay-bytes and --charged do not apply to it")
    args.codec = args.codec or "u8"
    if args.baseline and args.benchmark == "split_cifar10":
        sys.exit("on split_cifar10, baseline (a) is the round-3 recipe through --codec u8, and lid is not run (addendum 1)")
    if args.baseline != "lid" and not args.control and args.audit is None:
        sys.exit("--audit is required")
    if args.replay_bytes is None:
        args.replay_bytes = input_dim + 1
    root = os.path.join(args.out, "heldout") if args.heldout else args.out
    if args.control:
        what = os.path.join("control", control_name(input_dim))
    elif args.baseline == "lid":
        what = os.path.join("baseline_lid", lid_name(args.lid_memory, args.lid_min_acc, args.lid_literal))
    elif args.baseline == "r3":
        what = os.path.join("baseline_r3", f"a{args.audit}")
    else:
        what = os.path.join("runs", run_name(args.codec, args.audit, args.replay_bytes, args.charged))
    out_dir = os.path.join(root, what, args.benchmark)
    os.makedirs(out_dir, exist_ok=True)
    marker = os.path.join(args.out, STOP_MARKER)

    torch.set_num_threads(args.threads)
    audited = args.baseline != "lid" and not args.control
    tasks, indices, n_images = load_tasks(args.benchmark, args.data_root, with_indices=audited)
    if audited:
        tagged = run_round3.tag_tasks(tasks, indices, n_images)
        twins = run_round3.pool_twins(tasks)
    sha = code_sha256()
    declaration = file_sha256(os.path.join(HERE, "results", "round4", "DECLARATION.md"))
    addendum = file_sha256(os.path.join(HERE, "results", "round4", ADDENDUM))

    for seed in args.seeds:
        if os.path.exists(marker):
            sys.exit(f"stopped: {STOP_MARKER} exists (a disjointness assertion fired).")
        path = os.path.join(out_dir, f"s{seed}.json")
        if os.path.exists(path):
            if args.heldout:
                sys.exit(f"held-out result already exists and is never rerun: {os.path.relpath(path, HERE)}")
            if args.skip_existing:
                continue
        leak, cfg = None, {}
        try:
            if args.control:
                cfg, res, _ = run_control(tasks, seed, input_dim=input_dim)
            elif args.baseline == "lid":
                cfg, res = run_lid(tasks, args.benchmark, args.lid_memory, args.lid_min_acc, args.lid_literal, seed)
            elif args.baseline == "r3":
                cfg, res, _ = run_round3.run_cell(tagged, n_images, args.audit, MEMORY, seed, twins)
            else:
                cfg, res, _ = run_variant(tagged, n_images, args.codec, args.audit, args.replay_bytes, seed, twins,
                                          charged=args.charged, input_dim=input_dim)
        except AuditLeakError:
            leak = run_round3.scrub(traceback.format_exc())
            res = {"disjointness_violation": leak}
        except Exception:  # keep going; nothing is hidden
            res = {"error": run_round3.scrub(traceback.format_exc())}
        rec = {
            "benchmark": args.benchmark,
            "what": what.replace(os.sep, "/"),
            "memory": MEMORY,
            "seed": seed,
            "heldout": bool(args.heldout),
            "config": cfg,
            "git_rev": run_dev.git_rev(),
            "code_sha256": sha,
            "declaration_sha256": declaration,
            "addendum_sha256": addendum,
            "prereg_sha256": prereg_hash,
            "torch": torch.__version__,
            "python": platform.python_version(),
            "machine": platform.machine(),
            **res,
        }
        with open(path, "w") as f:
            json.dump(rec, f, indent=1)
        if leak is not None:
            with open(marker, "w") as f:
                f.write(f"{what} {args.benchmark} seed={seed}\n{leak}")
            print(f"DISJOINTNESS ASSERTION FIRED: {what} {args.benchmark} seed={seed}", flush=True)
            sys.exit(3)
        tag = "ERROR" if "error" in res else ""
        print(f"{args.benchmark:13s} {what:34s} seed={seed}  acc={res.get('acc', float('nan')):.4f}  "
              f"wall={res.get('wall_seconds', float('nan')):.0f}s  over_budget={res.get('over_budget')} {tag}", flush=True)


if __name__ == "__main__":
    main()
