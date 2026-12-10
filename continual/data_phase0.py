"""Phase 0 data split (continual/PREREG_PHASE0.md, section 3): the audit hold-out is made at
the level of MNIST training-file images, not of (task, image) pairs.

Two holes in round 4 are closed here.

1. Permuted-MNIST reused images. In data.py every task holds back its own random 10% of the
   60,000 training images, so an audit image of one task is, under another pixel order, a
   training image of the other tasks. Here one set H of 6,000 images is held back from the
   training data of every task. No task ever trains on an image of H, under any pixel order.

2. Audit data informed design. Every round so far drew its audit sets from the pools of
   data.py (seed BENCHMARK_SEED), on dev and on held-out seeds, and the frozen variant was
   chosen by looking at results scored on those pools. Here every audit image, on both
   benchmarks, is an image that was in no pool of data.py: never an audit example, never a
   certificate example of `lid`, never a pool row of any earlier round.

Nothing here looks at pixels or at any model. Membership in a pool is decided by image index
and label only, with generators fixed below. data.py is not changed.

Per benchmark the task's training data has the same size as in data.py (90% of the task's
images), so the compute budget per task, which the harness sets from that size, is unchanged.

  split     task t (classes a, b): pool = a random 10% of the task's images, drawn only from
            images that were in no pool of data.py. Training = the task's other images.
            The audit generator of the arm draws the audit set from the pool, as in round 4.
  permuted  H = 6,000 images drawn only from images that were in no pool of data.py.
            Training = the other 54,000 images, the same for every task, each task under its
            own pixel order (the permutations of data.py). For one run seed, H is cut into 10
            disjoint chunks of 600 in an order drawn from the seed; task t's pool is chunk t
            under task t's pixel order. So within a run the audit images of different tasks
            are different images, and across seeds the chunks differ.

For every run the images of a task's eligible hold-out (split: its pool; permuted: H) that
were not drawn into that task's audit set form its verification set: never trained on, never
audited for that task. Accuracy on it is a second estimate of accuracy on the audit
distribution (the training file), measured only, never used by the system.
"""
from __future__ import annotations

import dataclasses

import numpy as np

import data
import run_round3
from arms_round3 import audit_order

PHASE0_SEED = 20261210  # new; fixes which never-audited images form the pools (declared)
CHUNK_STREAM = 5  # first entry of the seed of the permuted chunk order; off every other stream
PERMUTED_H = 6000  # 10% of the 60,000 training images, as data.py's per-task pools
PERMUTED_CHUNK = 600  # audit images per task and run on Permuted-MNIST
SPLIT_PAIRS = [(0, 1), (2, 3), (4, 5), (6, 7), (8, 9)]


@dataclasses.dataclass
class Split:
    """MNIST indices of one benchmark's split. Seed-independent except the permuted chunks."""

    benchmark: str
    train_idx: list  # per task: MNIST training-image indices it trains on
    pool_idx: list  # per task: eligible hold-out images (split) / H itself (permuted)
    perms: list  # per task: pixel order (None for split)
    old_pool_images: np.ndarray  # every image in any data.py pool, either benchmark
    n_images: int


def old_pool_images(root: str) -> np.ndarray:
    """Every MNIST training-image index that is in a pool of data.py, on Split-MNIST or on any
    task of Permuted-MNIST. Rebuilt by run_round3.source_indices, which checks its indices row
    by row against the arrays data.py returns."""
    out = []
    for b in ("split", "permuted"):
        tasks = data.load_benchmark(b, root)
        idx, _ = run_round3.source_indices(b, root, tasks)
        out.extend(po for _, po in idx)
    return np.unique(np.concatenate(out))


def build_split(benchmark: str, root: str) -> Split:
    xtr, ytr, _, _ = data.load_mnist(root)
    n = len(ytr)
    old = old_pool_images(root)
    fresh = np.ones(n, dtype=bool)
    fresh[old] = False
    train_idx, pool_idx, perms = [], [], []
    if benchmark == "split":
        for t, (a, b) in enumerate(SPLIT_PAIRS):
            g = np.flatnonzero((ytr == a) | (ytr == b))
            n_pool = int(round(data.HELDOUT_FRACTION * len(g)))
            eligible = g[fresh[g]]
            if len(eligible) < n_pool:
                raise RuntimeError(f"split task {t}: only {len(eligible)} never-pooled images for a pool of {n_pool}")
            pool = np.sort(np.random.default_rng([PHASE0_SEED, 1, t]).permutation(eligible)[:n_pool])
            train_idx.append(np.setdiff1d(g, pool))
            pool_idx.append(pool)
            perms.append(None)
    elif benchmark == "permuted":
        eligible = np.flatnonzero(fresh)
        if len(eligible) < PERMUTED_H:
            raise RuntimeError(f"only {len(eligible)} never-pooled images for H of {PERMUTED_H}")
        H = np.sort(np.random.default_rng([PHASE0_SEED, 2]).permutation(eligible)[:PERMUTED_H])
        train = np.setdiff1d(np.arange(n), H)
        for t in range(10):
            rng = np.random.default_rng(data.BENCHMARK_SEED + t)  # data.py's permutations, unchanged
            perms.append(np.arange(784) if t == 0 else rng.permutation(784))
            train_idx.append(train)
            pool_idx.append(H)
    else:
        raise ValueError(f"unknown benchmark {benchmark!r}")
    s = Split(benchmark, train_idx, pool_idx, perms, old, n)
    check_split(s)
    return s


def check_split(s: Split):
    """Static image-level checks, run every time a split is built. Raises on any failure."""
    all_train = np.unique(np.concatenate(s.train_idx))
    all_pool = np.unique(np.concatenate(s.pool_idx))
    if np.intersect1d(all_train, all_pool).size:
        raise RuntimeError("an eligible hold-out image is a training image of some task")
    if np.intersect1d(all_pool, s.old_pool_images).size:
        raise RuntimeError("an eligible hold-out image was in a pool of data.py")
    for t, (tr, po) in enumerate(zip(s.train_idx, s.pool_idx)):
        if len(np.unique(tr)) != len(tr) or len(np.unique(po)) != len(po):
            raise RuntimeError(f"task {t}: repeated index")


def chunk_rows(seed: int) -> list[np.ndarray]:
    """Permuted-MNIST: positions in H of task t's pool for run seed `seed`: 10 disjoint chunks."""
    order = np.random.default_rng([CHUNK_STREAM, int(seed)]).permutation(PERMUTED_H)
    return [order[t * PERMUTED_CHUNK:(t + 1) * PERMUTED_CHUNK] for t in range(10)]


def tasks_for_seed(s: Split, root: str, seed: int):
    """(tasks, tagged tasks, per-task (train_idx, pool_idx)) for one run seed.

    Task fields as data.Task. Pools are in the order the arm's audit generator permutes. The
    tagged copies carry example id = task * n_images + MNIST index, as in round 3."""
    xtr, ytr, xte, yte = data.load_mnist(root)
    tasks, indices = [], []
    chunks = chunk_rows(seed) if s.benchmark == "permuted" else None
    for t, (tr, po, perm) in enumerate(zip(s.train_idx, s.pool_idx, s.perms)):
        if s.benchmark == "split":
            a, b = SPLIT_PAIRS[t]
            mte = (yte == a) | (yte == b)
            pool = po
            src_tr, src_te, ycl = xtr, xte[mte], yte[mte]
            name, classes = f"split{t}", (a, b)
        else:
            pool = po[chunks[t]]
            src_tr, src_te, ycl = xtr[:, perm], xte[:, perm], yte
            name, classes = f"perm{t}", tuple(range(10))
        tasks.append(data.Task(name, classes, src_tr[tr], ytr[tr], src_tr[pool], ytr[pool], src_te, ycl))
        indices.append((tr, pool))
    tagged = run_round3.tag_tasks(tasks, indices, s.n_images)
    return tasks, tagged, indices


def verification_sets(s: Split, root: str, seed: int, audit_per_task: int):
    """Per task j: (x uint8 under task j's pixel order, labels, MNIST indices) of the images of
    j's eligible hold-out that are not in j's audit set for this seed and audit size. audit_order
    is the arms' own audit generator, so the drawn rows are exactly the arm's."""
    xtr, ytr, _, _ = data.load_mnist(root)
    out = {}
    chunks = chunk_rows(seed) if s.benchmark == "permuted" else None
    for j, (po, perm) in enumerate(zip(s.pool_idx, s.perms)):
        pool = po if s.benchmark == "split" else po[chunks[j]]
        drawn = pool[audit_order(seed, j, len(pool))[: int(audit_per_task)]] if audit_per_task else np.array([], int)
        v = np.setdiff1d(po, drawn)
        src = xtr if perm is None else xtr[:, perm]
        out[j] = (src[v], ytr[v], v)
    return out
