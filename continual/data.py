"""Fixed continual-learning streams for Stage S1 (see PILLAR_PLAN.md, section 3).

Benchmarks are fixed here and must not be changed after dev results are seen:
  * split:    Split-MNIST, class-incremental, 5 tasks of 2 classes (0/1, 2/3, ...),
              single 10-way head, no task identity at test time.
  * permuted: Permuted-MNIST, 10 tasks, task 0 is the identity permutation,
              shared 10-way head (domain-incremental).

Inputs stay as uint8 pixels (0..255). Models see x = pixel / 255 with no other
normalization, so the integer gate in gate.py can reproduce inference exactly.

The train/held-out split and the permutations depend only on BENCHMARK_SEED, never
on the run seed, so every arm and every seed sees the same tasks. 10% of each task's
training data is reserved as a held-out pool that no arm trains on; the certified
arm draws its audit sets from it and pays for them in its memory budget.
"""
from __future__ import annotations

from dataclasses import dataclass

import numpy as np

BENCHMARK_SEED = 20261208
HELDOUT_FRACTION = 0.10


@dataclass
class Task:
    name: str
    classes: tuple[int, ...]
    x_train: np.ndarray  # (n, 784) uint8
    y_train: np.ndarray  # (n,) int64
    x_pool: np.ndarray  # held-out pool, never trained on
    y_pool: np.ndarray
    x_test: np.ndarray
    y_test: np.ndarray


def load_mnist(root: str):
    from torchvision import datasets  # imported lazily so gate tests need no torchvision

    tr = datasets.MNIST(root, train=True, download=True)
    te = datasets.MNIST(root, train=False, download=True)
    xtr = tr.data.numpy().reshape(-1, 784).astype(np.uint8)
    ytr = tr.targets.numpy().astype(np.int64)
    xte = te.data.numpy().reshape(-1, 784).astype(np.uint8)
    yte = te.targets.numpy().astype(np.int64)
    return xtr, ytr, xte, yte


def _split_pool(x, y, rng):
    idx = rng.permutation(len(y))
    n_pool = int(round(HELDOUT_FRACTION * len(y)))
    pool, train = idx[:n_pool], idx[n_pool:]
    return x[train], y[train], x[pool], y[pool]


def split_mnist(root: str) -> list[Task]:
    xtr, ytr, xte, yte = load_mnist(root)
    rng = np.random.default_rng(BENCHMARK_SEED)
    tasks = []
    for t, (a, b) in enumerate([(0, 1), (2, 3), (4, 5), (6, 7), (8, 9)]):
        mtr = (ytr == a) | (ytr == b)
        mte = (yte == a) | (yte == b)
        x, y, xp, yp = _split_pool(xtr[mtr], ytr[mtr], rng)
        tasks.append(Task(f"split{t}", (a, b), x, y, xp, yp, xte[mte], yte[mte]))
    return tasks


def permuted_mnist(root: str, n_tasks: int = 10) -> list[Task]:
    xtr, ytr, xte, yte = load_mnist(root)
    tasks = []
    for t in range(n_tasks):
        rng = np.random.default_rng(BENCHMARK_SEED + t)
        perm = np.arange(784) if t == 0 else rng.permutation(784)
        x, y, xp, yp = _split_pool(xtr[:, perm], ytr, rng)
        tasks.append(Task(f"perm{t}", tuple(range(10)), x, y, xp, yp, xte[:, perm], yte))
    return tasks


def load_benchmark(name: str, root: str) -> list[Task]:
    if name == "split":
        return split_mnist(root)
    if name == "permuted":
        return permuted_mnist(root)
    raise ValueError(f"unknown benchmark {name!r}")
