"""Phase 5 (PSMU head-to-head, PREREG_PHASE5_DRAFT.md): shared data, partitions, bounds and bytes.

Everything runs on the authors' own Split-MNIST protocol from "Provably Safe Model Updates"
(Elmecker-Plakolm et al., arXiv 2512.01899; github.com/leoelm/ProvablySafeModelUpdates, MIT,
commit 1aa3f5a): their `get_mnist_tasks(seed)` (5 class-incremental tasks, each one random even
and one random odd digit), their 0.8/0.2 train/val split of the MNIST training file (fixed by
their code with seed 42 whatever the run seed), their CNN (`get_mnist_model`, 6,179 parameters)
and their training recipe. Their repository is not copied here: pass its path.

Images are identified by their index in the MNIST training file (0..59,999) or test file.
The run seed only picks the task split (their code) and, through `partition`, which val images
of a task go where.
"""
from __future__ import annotations

import hashlib
import json
import math
import os
import sys

import numpy as np

T = 5
DELTA = 0.05
N_FLOORS = T * (T + 1) // 2            # our arms: a floor for every task after every task (15)
DELTA_OURS = DELTA / N_FLOORS           # 0.05 / 15, as in round 4 and phase 0
DELTA_PSMU = DELTA / (T - 1)            # PSMU certifies only the 4 old tasks once each (0.05 / 4)
BIG_BUDGET = 1_570_000                  # round 4 / phase 0 budget: 2,000 raw MNIST examples
INPUT_DIM = 784
B1_BYTES = 99                           # 98 bytes of packed pixels + 1 label byte
ID_BYTES = 4                            # id of a stored example
COUNT_BYTES = 2                         # count of correct audit examples of one floor
SLOT_BYTES = B1_BYTES + ID_BYTES        # what one stored 1-bit example is charged (103)
FLOAT_BYTES = 4                         # a box is a float32 lower and upper value per parameter
AUDIT_FRACTION = 600 * T * SLOT_BYTES / BIG_BUDGET  # the frozen variant's share of bytes in audit
FIT_SIZE = 400                          # PSMU's n_certificate_samples: the box is fit on 400 images
PARTITION_KEY = 20261221
PSMU_COMMIT = "1aa3f5a"
B1_THRESHOLD = 128


def add_repo(repo: str) -> None:
    repo = os.path.abspath(repo)
    if repo not in sys.path:
        sys.path.insert(0, repo)


def repo_commit(repo: str) -> str:
    head = os.path.join(repo, ".git", "HEAD")
    try:
        ref = open(head).read().strip()
        if ref.startswith("ref:"):
            return open(os.path.join(repo, ".git", ref.split()[1])).read().strip()
        return ref
    except OSError:
        return "unknown"


# --- bounds --------------------------------------------------------------------------------
def cp_lower(k: int, n: int, delta: float) -> float:
    """One-sided Clopper-Pearson lower bound on a success rate from k of n."""
    from scipy.stats import beta

    if n <= 0 or k <= 0:
        return 0.0
    return float(beta.ppf(delta, k, n - k + 1))


# --- bytes ---------------------------------------------------------------------------------
def n_params(model) -> int:
    return int(sum(p.numel() for p in model.parameters()))


def box_bytes(n_parameters: int) -> int:
    return 2 * FLOAT_BYTES * int(n_parameters)


def audit_per_task(budget: int) -> int:
    """The audit size rule, fixed before any phase-5 run: the frozen variant's share of the
    budget in audit (600 x 5 x 103 / 1,570,000 = 19.68%), split evenly over the 5 tasks."""
    return int(math.floor(AUDIT_FRACTION * budget / (T * SLOT_BYTES)))


def ours_layout(budget: int, extra_bytes: int = 0) -> dict:
    """Bytes of an arm that holds `extra_bytes` of state (a box for P2, nothing for U), an
    audit of a = audit_per_task(budget) 1-bit examples per task with its charged log and
    counts, and replay / buffer slots with whatever is left."""
    a = audit_per_task(budget)
    log = N_FLOORS * ((a + 7) // 8)
    counts = N_FLOORS * COUNT_BYTES
    audit = a * T * SLOT_BYTES
    slots = (budget - extra_bytes - audit - log - counts) // SLOT_BYTES
    if a < 1 or slots < 1:
        raise ValueError(f"budget {budget} infeasible: audit/task {a}, slots {slots}")
    used = extra_bytes + audit + log + counts + slots * SLOT_BYTES
    assert used <= budget
    return {"budget": int(budget), "audit_per_task": a, "slots": int(slots), "audit_bytes": audit,
            "log_bytes": log, "count_bytes": counts, "slot_bytes_total": int(slots * SLOT_BYTES),
            "extra_bytes": int(extra_bytes), "total": int(used)}


# --- 1-bit codec (the system reduces every input before the model sees it) -----------------
def b1(x_uint8: np.ndarray) -> np.ndarray:
    return np.where(x_uint8 >= B1_THRESHOLD, 255, 0).astype(np.uint8)


def to_float(x_uint8: np.ndarray):
    import torch

    return torch.from_numpy(x_uint8.astype(np.float32) / 255.0).reshape(-1, 1, 28, 28)


# --- data ----------------------------------------------------------------------------------
def _resolve(ds):
    """Indices into the base torchvision dataset for nested Subset / random_split objects."""
    import torch.utils.data as tud

    idx = None
    while isinstance(ds, tud.Subset):
        cur = np.asarray(ds.indices, dtype=np.int64)
        idx = cur if idx is None else cur[idx]
        ds = ds.dataset
    if idx is None:
        idx = np.arange(len(ds), dtype=np.int64)
    return ds, idx


def load_tasks(repo: str, seed: int) -> dict:
    """The authors' Split-MNIST tasks for one seed, as image ids, plus the two MNIST files.

    Must be called from a directory holding ./data/MNIST (their loader's fixed root)."""
    add_repo(repo)
    from src.data_utils import get_mnist_tasks

    train_tasks, val_tasks, test_tasks = get_mnist_tasks(seed=seed)
    out = {"seed": seed, "train": [], "val": [], "test": [], "labels": []}
    base_train = base_test = None
    for tr, va, te in zip(train_tasks, val_tasks, test_tasks):
        b1_, i_tr = _resolve(tr)
        b2_, i_va = _resolve(va)
        b3_, i_te = _resolve(te)
        assert b1_ is b2_, "train and val must come from the same MNIST training file"
        base_train, base_test = b1_, b3_
        out["train"].append(np.sort(i_tr))
        out["val"].append(np.sort(i_va))
        out["test"].append(np.sort(i_te))
        out["labels"].append(sorted(int(v) for v in np.unique(base_train.targets.numpy()[i_tr])))
    out["X"] = base_train.data.numpy().astype(np.uint8)
    out["Y"] = base_train.targets.numpy().astype(np.int64)
    out["Xt"] = base_test.data.numpy().astype(np.uint8)
    out["Yt"] = base_test.targets.numpy().astype(np.int64)
    check_tasks(out)
    return out


def check_tasks(d: dict) -> None:
    tr = np.concatenate(d["train"])
    va = np.concatenate(d["val"])
    assert len(np.intersect1d(tr, va)) == 0, "a val image is a training image"
    assert len(np.unique(tr)) == len(tr) and len(np.unique(va)) == len(va)
    for t in range(T):
        labs = set(d["labels"][t])
        assert set(np.unique(d["Y"][d["val"][t]]).tolist()) == labs
        assert set(np.unique(d["Yt"][d["test"][t]]).tolist()) == labs


def partition(d: dict, t: int, audit_n: int, fit_n: int = FIT_SIZE) -> dict:
    """Fixed before any run. For task t of run seed s:
      val order  = default_rng([PARTITION_KEY, s, t, 1]).permutation(task t's val ids)
      audit      = first audit_n of the val order (our arms and P2 audit the same images)
      verif      = the rest of the val order (never trained on, never audited)
      fit        = first fit_n of default_rng([PARTITION_KEY, s, t, 2]).permutation(train ids):
                   the training images PSMU fits its box on (P1, P2)
      cert       = all of task t's val ids: PSMU P1's fresh certificate sample
    """
    s = d["seed"]
    va = d["val"][t]
    tr = d["train"][t]
    vo = va[np.random.default_rng([PARTITION_KEY, s, t, 1]).permutation(len(va))]
    to = tr[np.random.default_rng([PARTITION_KEY, s, t, 2]).permutation(len(tr))]
    if audit_n >= len(vo):
        raise ValueError(f"task {t}: audit {audit_n} >= val {len(vo)}")
    return {"audit": vo[:audit_n], "verif": vo[audit_n:], "fit": to[:fit_n], "cert": va, "train_order": to}


def sha256_files(paths) -> str:
    h = hashlib.sha256()
    for p in sorted(paths):
        h.update(os.path.basename(p).encode())
        h.update(open(p, "rb").read())
    return h.hexdigest()


CODE_FILES = [os.path.join(os.path.dirname(os.path.abspath(__file__)), f)
              for f in ("common5.py", "run_ours5.py", "run_psmu5.py")]


def code_hash() -> str:
    return sha256_files(CODE_FILES)


def write_json(path: str, obj) -> None:
    os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
    tmp = path + ".tmp"
    with open(tmp, "w") as f:
        json.dump(obj, f, indent=1)
    os.replace(tmp, path)


def set_threads(n: int = 2) -> None:
    import torch

    torch.set_num_threads(n)
