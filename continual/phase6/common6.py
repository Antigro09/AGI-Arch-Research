"""Phase 6 (PSMU head-to-head on Split CIFAR-100, PREREG_PHASE6_DRAFT.md): shared data, roles,
bytes and seeds.

Benchmark: Phase 1's Split CIFAR-100 (10 tasks of 10 classes in label order, class-incremental,
one 100-way linear head) on Phase 1's frozen ImageNet ResNet-18 features (512-d, cached by
../phase1/features.py). That is the shape of PSMU's own CIFAR experiment (frozen ResNet-18
features, linear head), which its authors ran on CIFAR-10 only.

Roles, from Phase 1's split (data_c100.role_indices, seed 20261211):
  dev           learners see Phase 1's train role; certificates use its dev val split (450 per task)
  confirmatory  learners see train + val; certificates use the audit pool (500 per task). Needs
                PREREG_PHASE6.md with STATUS: LOCKED.
From the learners' images, DECIDE_PER_CLASS per class are set aside for every arm. PSMU's buffer
variant takes its accuracy decisions on them (its released script takes them on test images); in
dev they are also the accuracy reference, because the test file is read in confirmatory runs only.
"""
from __future__ import annotations

import os
import re
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
for _p in ("phase1", "phase5"):
    sys.path.insert(0, os.path.join(HERE, "..", _p))
import common5 as C5  # noqa: E402
import data_c100  # noqa: E402
import features  # noqa: E402
import floors as F1floors  # noqa: E402

T, CPT, NC, DIM = 10, 10, 100, 512
DELTA = 0.05
N_FLOORS = T * (T + 1) // 2
DELTA_OURS = DELTA / N_FLOORS          # a floor for every task after every task (55)
DELTA_PSMU = DELTA / (T - 1)           # PSMU certifies the 9 old tasks once each
N_PARAMS = DIM * NC + NC               # linear head, 51,300
BOX_BYTES = 2 * 4 * N_PARAMS           # float32 lower and upper value per weight: 410,400
BIG_BUDGET = 6_146_000                 # Phases 1 and 3: 2,000 raw CIFAR images with labels
AUDIT_SHARE = 0.25                     # Phases 1 to 4
CODE_BYTES = DIM // 2                  # int4 code
SLOT_BYTES = CODE_BYTES + 1 + 4        # code, label, image id
FIXED_BYTES = 8 * DIM + 8              # quantiser tables, stream counter
FIT_SIZE = 400                         # PSMU's n_certificate_samples
DECIDE_PER_CLASS = 30
PARTITION_KEY = 20261222
TUNE_SEEDS = (85, 86, 87)
DEV_SEEDS = (80, 81, 82, 83, 84)
CONF_SEEDS = tuple(range(800, 820))
PREREG = os.path.join(HERE, "PREREG_PHASE6.md")
PSMU_CONFIG = os.path.join(HERE, "psmu_config.json")
CODE_FILES = [os.path.join(HERE, f) for f in ("common6.py", "run_ours6.py", "run_psmu6.py")] + [
    os.path.join(HERE, "..", "phase5", f) for f in ("common5.py", "run_psmu5.py")] + [
    os.path.join(HERE, "..", "phase1", f) for f in ("data_c100.py", "floors.py", "methods.py", "representations.py")]

cp_lower = C5.cp_lower
write_json = C5.write_json


def code_hash() -> str:
    return C5.sha256_files(CODE_FILES)


def prereg_locked() -> bool:
    if not os.path.exists(PREREG):
        return False
    with open(PREREG, encoding="utf-8") as f:
        return re.search(r"^STATUS: LOCKED\s*$", f.read(), re.M) is not None


def role_of_seed(seed: int) -> str:
    if seed in TUNE_SEEDS or seed in DEV_SEEDS:
        return "dev"
    if seed in CONF_SEEDS:
        if not prereg_locked():
            raise SystemExit(f"seed {seed} needs PREREG_PHASE6.md with STATUS: LOCKED")
        return "confirmatory"
    raise SystemExit(f"seed {seed} is not a Phase 6 seed")


def layout(budget: int, heldout_per_task: int, extra_bytes: int = 0) -> dict:
    """Bytes of an arm holding `extra_bytes` of state (a box for P2), the quantiser, an audit of
    `a` codes per task with its outcome log and counts, and replay slots with the rest."""
    a = min(int(AUDIT_SHARE * budget / T / SLOT_BYTES), heldout_per_task)
    audit, log, counts = a * T * SLOT_BYTES, N_FLOORS * ((a + 7) // 8), N_FLOORS * 2
    slots = (budget - extra_bytes - FIXED_BYTES - audit - log - counts) // SLOT_BYTES
    if a < 1 or slots < 1:
        raise ValueError(f"budget {budget} infeasible: audit/task {a}, slots {slots}")
    total = extra_bytes + FIXED_BYTES + audit + log + counts + slots * SLOT_BYTES
    assert total <= budget
    return {"budget": int(budget), "audit_per_task": int(a), "slots": int(slots), "audit_bytes": audit,
            "log_bytes": log, "count_bytes": counts, "fixed_bytes": FIXED_BYTES,
            "slot_bytes_total": int(slots * SLOT_BYTES), "extra_bytes": int(extra_bytes), "total": int(total)}


def split_ids(y_train: np.ndarray, role: str, seed: int) -> dict:
    """Image ids per task: train (what every learner may see), decide, fit (400 of train), heldout
    (certificates only). `decide` and `fit` depend on the run seed; the held-out set does not."""
    r = data_c100.role_indices(np.asarray(y_train))
    if role == "dev":
        learn, held = r["train"], r["val"]
    elif role == "confirmatory":
        if not prereg_locked():
            raise PermissionError("the audit pool is only read after PREREG_PHASE6.md is LOCKED")
        learn, held = np.sort(np.concatenate([r["train"], r["val"]])), r["audit"]
    else:
        raise ValueError(role)
    out = {"train": [], "decide": [], "fit": [], "heldout": []}
    for t in range(T):
        tr, de = [], []
        for c in range(t * CPT, (t + 1) * CPT):
            g = learn[y_train[learn] == c]
            p = g[np.random.default_rng([PARTITION_KEY, seed, c, 1]).permutation(len(g))]
            de.append(p[:DECIDE_PER_CLASS])
            tr.append(p[DECIDE_PER_CLASS:])
        tr, de = np.sort(np.concatenate(tr)), np.sort(np.concatenate(de))
        order = np.random.default_rng([PARTITION_KEY, seed, t, 2]).permutation(len(tr))
        out["train"].append(tr)
        out["decide"].append(de)
        out["fit"].append(tr[order[:FIT_SIZE]])
        out.setdefault("train_order", []).append(tr[order])
        out["heldout"].append(held[y_train[held] // CPT == t])
    sets = [np.concatenate(out[k]) for k in ("train", "decide", "heldout")]
    assert len(np.unique(np.concatenate(sets))) == sum(len(s) for s in sets), "roles overlap"
    return out


def audit_ids(ids: dict, seed: int, t: int, a: int) -> np.ndarray:
    h = ids["heldout"][t]
    return h[F1floors.audit_index(seed, t, len(h), a)]


def load(data_root: str, seed: int) -> dict:
    """Features, labels and roles of one run. Test features are returned in confirmatory runs only."""
    role = role_of_seed(seed)
    with np.load(features.cache_path(data_root, "imagenet", 0)) as z:
        X, y = z["train"].astype(np.float32), z["y_train"].astype(np.int64)
        Xt = yt = None
        if role == "confirmatory":
            Xt, yt = z["test"].astype(np.float32), z["y_test"].astype(np.int64)
    assert X.shape[1] == DIM
    return {"seed": seed, "role": role, "X": X, "y": y, "Xt": Xt, "yt": yt, "ids": split_ids(y, role, seed)}


def codec(d: dict):
    """Phase 1's int4 quantiser, fitted on task 1's training features. Returns (quantiser, f) with
    f(x) = decode(encode(x))."""
    import torch
    from representations import Quantizer

    q = Quantizer("int4", DIM)
    q.fit(torch.from_numpy(d["X"][d["ids"]["train"][0]]))
    assert q.bytes_per_item() == CODE_BYTES and q.fixed_bytes() + 8 == FIXED_BYTES
    return q, lambda x: q.decode(q.encode(torch.from_numpy(x))).float().numpy()


def reference(d: dict) -> tuple[str, list]:
    """(name, [(x, y)] per task) that accuracy is measured on: test, or in dev the decide split."""
    if d["role"] == "confirmatory":
        return "test", [(d["Xt"][d["yt"] // CPT == t], d["yt"][d["yt"] // CPT == t]) for t in range(T)]
    return "decide", [(d["X"][i], d["y"][i]) for i in d["ids"]["decide"]]


def finish(res: dict, d: dict, fl: list, acc: list, repo: str, t0: float) -> dict:
    """The fields every record carries. fl: final floors of the 9 old tasks, as fractions."""
    import time

    import torch

    res.update({
        "phase": 6, "seed": d["seed"], "role": d["role"], "final_floors": [float(v) for v in fl],
        "F1": 100 * float(np.mean(fl[: T - 1])), "acc_reference": reference(d)[0], "acc_matrix": acc,
        "final_old_acc": 100 * float(np.mean(acc[-1][: T - 1])), "final_mean_acc": 100 * float(np.mean(acc[-1])),
        "validity_violations": int(sum(fl[j] > acc[-1][j] for j in range(T - 1))),
        "code_sha256": code_hash(), "psmu_commit": C5.repo_commit(repo), "torch": torch.__version__,
        "wall_seconds": time.time() - t0})
    return res
