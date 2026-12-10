"""Phase 0 runner (continual/PREREG_PHASE0.md). One JSON per (arm, benchmark, seed) in
continual/results/phase0/<arm>/<benchmark>/s<seed>.json.

  python continual/run_phase0.py --benchmark split --arm variant --seeds 200 201 --confirm

Arms, all fixed here and in the preregistration:
  variant    round 4's frozen variant b1_a600_r99_charged, unchanged, with image-level checks.
  baseline   baseline (a), round 3's arm, unchanged, at round 4's audit sizes (200 / 100),
             with image-level checks.
  control    round 4's uncertified control, unchanged in training, measured with the same
             12-bit integer inference as the audited arms (matched inference).

Seeds 200 to 219 are the only seeds that write results, and only with --confirm and a
continual/PREREG_PHASE0.md that holds the line "STATUS: LOCKED". There are no dev seeds:
nothing is tuned in phase 0.

--smoke runs seed 900 with a tiny compute budget into a directory outside continual/results,
to check that the code path runs end to end. It prints no accuracy, floor or count, and its
output is to be deleted unread (preregistration, section 8).

A disjointness violation writes its record, drops a marker that stops every phase-0 process
before its next run, and exits with status 3. A run that wrote an error record is not rerun.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import platform
import sys
import time
import traceback

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import data_phase0 as D  # noqa: E402
import run_dev  # noqa: E402
import run_round3  # noqa: E402
from arms import ARMS, Arm  # noqa: E402
from arms_phase0 import BASELINE_NAME, CONTROL_NAME, VARIANT_NAME, MatchedControl, P0BaselineA, P0Variant  # noqa: E402
from arms_round3 import AuditLeakError, untag  # noqa: E402
from arms_round4 import encode_b1  # noqa: E402

MEMORY = 2000
CONFIRM_SEEDS = list(range(200, 220))
SMOKE_SEED = 900
SMOKE_EPOCHS = 0.05
LOCK_FILE = "PREREG_PHASE0.md"
STOP_MARKER = "DISJOINTNESS_VIOLATION.txt"
VARIANT = dict(r4_codec="b1", r4_audit_per_task=600, r4_replay_bytes=99, r4_charged=True)
BASELINE_A = {"split": 200, "permuted": 100}
ARM_DIRS = {"variant": "variant_b1_a600_r99_charged", "baseline": "baseline_a", "control": "control_b1_r99_int"}
CODE_FILES = [
    "arms.py", "gate.py", "data.py", "run_dev.py", "lid.py", "arms_round3.py", "run_round3.py",
    "arms_round4.py", "bounds_round4.py", "data_phase0.py", "arms_phase0.py", "run_phase0.py",
]


def code_sha256() -> str:
    h = hashlib.sha256()
    for name in CODE_FILES:
        h.update(name.encode())
        h.update(open(os.path.join(HERE, name), "rb").read())
    return h.hexdigest()


def file_sha256(path):
    return hashlib.sha256(open(path, "rb").read()).hexdigest() if os.path.exists(path) else None


def is_locked(path: str) -> bool:
    return os.path.exists(path) and any(l.strip() == "STATUS: LOCKED" for l in open(path).read().splitlines())


def audit_size(arm: str, benchmark: str) -> int:
    return VARIANT["r4_audit_per_task"] if arm == "variant" else BASELINE_A[benchmark] if arm == "baseline" else 0


def run_one_arm(arm: str, split: D.Split, root: str, seed: int, base_cfg: dict):
    """Returns (cfg, result dict, arm object)."""
    tasks, tagged, indices = D.tasks_for_seed(split, root, seed)
    T, n_images = len(tasks), split.n_images
    a = audit_size(arm, split.benchmark)
    verify = D.verification_sets(split, root, seed, a)
    if arm == "variant":
        cfg = dict(base_cfg, **VARIANT, r3_audit_seed=seed, r3_n_example_ids=T * n_images, p0_n_images=n_images)
        cls, name, run_tasks = P0Variant, VARIANT_NAME, tagged
    elif arm == "baseline":
        cfg = dict(base_cfg, r3_audit_per_task=a, r3_audit_seed=seed, r3_n_example_ids=T * n_images,
                   p0_n_images=n_images)
        cls, name, run_tasks = P0BaselineA, BASELINE_NAME, tagged
    elif arm == "control":
        cfg = dict(base_cfg)
        cls, name, run_tasks = MatchedControl, CONTROL_NAME, tasks  # no audit: plain labels
    else:
        raise ValueError(arm)
    holder = {}

    def factory(c, rng, ledger):
        obj = cls(c, rng, ledger)
        obj.p0_verify = verify
        holder["arm"] = obj
        return obj

    ARMS[name] = factory
    try:
        cfg_used, out = run_dev.run_one(run_tasks, name, MEMORY, seed, cfg)
    finally:
        ARMS.pop(name, None)
    obj = holder["arm"]
    out["over_budget"] = bool(any(u > b for u, b in zip(out["units_used_per_task"], out["budget_units_per_task"])))
    # Diagnostic: the same final weights through the float forward pass (round 4 recorded this too).
    enc = (lambda x: encode_b1(x)) if arm in ("variant", "control") else (lambda x: x)
    out["acc_float_per_task"] = [float((Arm.predict(obj, enc(t.x_test)) == t.y_test).mean()) for t in tasks]
    out["acc_float"] = float(np.mean(out["acc_float_per_task"]))
    # Image-level facts, reported (the assertion is in the arm and in data_phase0.check_split).
    train_all = np.unique(np.concatenate([tr for tr, _ in indices]))
    facts = {
        "eligible_holdout_images": int(len(np.unique(np.concatenate(split.pool_idx)))),
        "training_images_all_tasks": int(len(train_all)),
        "eligible_holdout_images_in_training_any_task": int(
            np.intersect1d(np.concatenate(split.pool_idx), train_all).size),
        "eligible_holdout_images_in_a_data_py_pool": int(
            np.intersect1d(np.concatenate(split.pool_idx), split.old_pool_images).size),
        "verification_images_per_task": [int(len(v[2])) for _, v in sorted(verify.items())],
    }
    if arm != "control":
        trained = obj.trained.reshape(T, n_images)
        audit_ids = obj.is_audit.reshape(T, n_images)
        per_image = trained.sum(axis=0)
        facts["audit_examples_whose_image_was_trained_in_another_task"] = sum(
            int((audit_ids[j] & ((per_image - trained[j]) > 0)).sum()) for j in range(T))
        facts["audit_images_trained_in_any_task"] = int((obj.img_audit & obj.img_trained).sum())
        # Pixel twins: drawn audit images with a pixel-identical image and the same label among
        # the training images of any task (raw pixels, identity pixel order). Reported only.
        xtr, ytr, _, _ = D.data.load_mnist(root)
        keys = {xtr[i].tobytes() + bytes([int(ytr[i])]) for i in train_all}
        drawn = np.flatnonzero(obj.img_audit)
        facts["audit_images_with_pixel_twin_in_training"] = int(
            sum(xtr[i].tobytes() + bytes([int(ytr[i])]) in keys for i in drawn))
    out["image_facts"] = facts
    return cfg_used, out, obj


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--benchmark", choices=["split", "permuted"], required=True)
    ap.add_argument("--arm", choices=list(ARM_DIRS), required=True)
    ap.add_argument("--seeds", nargs="+", type=int, default=None)
    ap.add_argument("--confirm", action="store_true")
    ap.add_argument("--smoke", action="store_true")
    ap.add_argument("--data-root", default=os.path.join(HERE, "data"))
    ap.add_argument("--out", default=os.path.join(HERE, "results", "phase0"))
    ap.add_argument("--threads", type=int, default=4)
    args = ap.parse_args()

    lock_path = os.path.join(HERE, LOCK_FILE)
    base_cfg = dict(run_dev.DEFAULT_CFG)
    if args.smoke:
        if args.confirm or args.seeds:
            sys.exit("--smoke takes no seeds and no --confirm")
        if os.path.abspath(args.out).startswith(os.path.join(HERE, "results")):
            sys.exit("--smoke output must be outside continual/results")
        seeds, prereg_hash = [SMOKE_SEED], None
        base_cfg["epochs"] = SMOKE_EPOCHS
    else:
        seeds = args.seeds or CONFIRM_SEEDS
        if not args.confirm or not all(s in CONFIRM_SEEDS for s in seeds):
            sys.exit("only seeds 200-219 run, with --confirm")
        if not is_locked(lock_path):
            sys.exit(f"{LOCK_FILE} must hold the line 'STATUS: LOCKED'")
        prereg_hash = file_sha256(lock_path)

    torch.set_num_threads(args.threads)
    split = D.build_split(args.benchmark, args.data_root)
    out_dir = os.path.join(args.out, ARM_DIRS[args.arm], args.benchmark)
    os.makedirs(out_dir, exist_ok=True)
    marker = os.path.join(args.out, STOP_MARKER)
    sha = code_sha256()

    for seed in seeds:
        if os.path.exists(marker):
            sys.exit(f"stopped: {STOP_MARKER} exists")
        path = os.path.join(out_dir, f"s{seed}.json")
        if os.path.exists(path):
            sys.exit(f"result exists and is never rerun: {path}")
        leak, cfg, t0 = None, {}, time.time()
        try:
            cfg, res, _ = run_one_arm(args.arm, split, args.data_root, seed, base_cfg)
        except AuditLeakError:
            leak = run_round3.scrub(traceback.format_exc())
            res = {"disjointness_violation": leak}
        except Exception:
            res = {"error": run_round3.scrub(traceback.format_exc())}
        rec = {
            "phase": 0, "benchmark": args.benchmark, "arm": args.arm, "memory": MEMORY, "seed": seed,
            "smoke": bool(args.smoke), "config": cfg, "git_rev": run_dev.git_rev(), "code_sha256": sha,
            "prereg_sha256": prereg_hash, "torch": torch.__version__, "python": platform.python_version(),
            "machine": platform.machine(), "device": "cpu", **res,
        }
        with open(path, "w") as f:
            json.dump(rec, f, indent=1)
        if leak is not None:
            with open(marker, "w") as f:
                f.write(f"{args.arm} {args.benchmark} seed={seed}\n{leak}")
            print(f"DISJOINTNESS ASSERTION FIRED: {args.arm} {args.benchmark} seed={seed}", flush=True)
            sys.exit(3)
        status = "ERROR" if "error" in res else "ok"
        if args.smoke:  # nothing measured is printed
            print(f"smoke {args.benchmark} {args.arm}: {status} in {time.time() - t0:.0f}s", flush=True)
            if status == "ERROR":
                print(res["error"], flush=True)
        else:
            print(f"{args.benchmark:8s} {args.arm:8s} seed={seed} {status} wall={time.time() - t0:.0f}s", flush=True)


if __name__ == "__main__":
    main()
