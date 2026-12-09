"""Split CIFAR-10 for round 4 (results/round4/DECLARATION_ADDENDUM_1.md, section C).

The construction is data.py's Split-MNIST on CIFAR-10: five tasks of two classes in label
order, class-incremental, one 10-way head, no task identity at test time. 10% of each
task's training images are held back as the audit pool, with data.py's seed and procedure.
data.py is not changed.

The data file is the binary version of CIFAR-10 from its authors' page:

    https://www.cs.toronto.edu/~kriz/cifar-10-binary.tar.gz

It must be at <root>/CIFAR10/cifar-10-binary.tar.gz. This module does not download it. The
archive is read as raw bytes: one label byte and 3072 pixel bytes per image (red, green and
blue planes, row by row). Nothing in it is unpickled, extracted to disk or executed. Its
size, its MD5 (as published on the CIFAR page) and its SHA-256 (recorded when the file was
first read for this round) are checked on every load.
"""
from __future__ import annotations

import hashlib
import os
import tarfile

import numpy as np

from data import BENCHMARK_SEED, HELDOUT_FRACTION, Task

ARCHIVE = os.path.join("CIFAR10", "cifar-10-binary.tar.gz")
ARCHIVE_BYTES = 170_052_171
ARCHIVE_MD5 = "c32a1d4ab5d03f1284b67883e8d87530"  # published on https://www.cs.toronto.edu/~kriz/cifar.html
ARCHIVE_SHA256 = "c4a38c50a1bc5f3a1c5537f2155ab9d68f9f25eb1ed8d9ddda3db29a59bca1dd"
INPUT_DIM = 3072
RECORD_BYTES = 1 + INPUT_DIM
TRAIN_FILES = [f"data_batch_{i}.bin" for i in range(1, 6)]
TEST_FILE = "test_batch.bin"
CLASS_NAMES = ["airplane", "automobile", "bird", "cat", "deer", "dog", "frog", "horse", "ship", "truck"]
PAIRS = [(0, 1), (2, 3), (4, 5), (6, 7), (8, 9)]


def check_archive(path: str) -> None:
    """Refuse a file that is not the published archive, before anything in it is parsed."""
    if not os.path.exists(path):
        raise FileNotFoundError(
            "CIFAR-10 is not there. Put cifar-10-binary.tar.gz from "
            "https://www.cs.toronto.edu/~kriz/cifar-10-binary.tar.gz into <data root>/CIFAR10/."
        )
    if os.path.getsize(path) != ARCHIVE_BYTES:
        raise ValueError(f"the CIFAR-10 archive has {os.path.getsize(path)} bytes, expected {ARCHIVE_BYTES}")
    md5, sha = hashlib.md5(), hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            md5.update(block)
            sha.update(block)
    if md5.hexdigest() != ARCHIVE_MD5 or sha.hexdigest() != ARCHIVE_SHA256:
        raise ValueError("the CIFAR-10 archive does not have the published checksum")


def _records(tar: tarfile.TarFile, name: str):
    """Labels and pixels of one batch file, read from the archive as bytes."""
    members = [m for m in tar.getmembers() if m.isfile() and os.path.basename(m.name) == name]
    if len(members) != 1:
        raise ValueError(f"the archive holds {len(members)} files named {name}")
    raw = np.frombuffer(tar.extractfile(members[0]).read(), dtype=np.uint8)
    if raw.size == 0 or raw.size % RECORD_BYTES:
        raise ValueError(f"{name} is not a whole number of {RECORD_BYTES}-byte records")
    rec = raw.reshape(-1, RECORD_BYTES)
    y = rec[:, 0].astype(np.int64)
    if y.max() > 9:
        raise ValueError(f"{name} has a label above 9")
    return rec[:, 1:].copy(), y


def load_cifar10(root: str):
    """(x_train, y_train, x_test, y_test): uint8 pixels in (n, 3072), int64 labels.
    Training images are in the order of the five batch files, so an image's index is its
    position in that order."""
    path = os.path.join(root, ARCHIVE)
    check_archive(path)
    with tarfile.open(path, "r:gz") as tar:
        parts = [_records(tar, name) for name in TRAIN_FILES]
        xte, yte = _records(tar, TEST_FILE)
    xtr = np.concatenate([p[0] for p in parts])
    ytr = np.concatenate([p[1] for p in parts])
    return xtr, ytr, xte, yte


def split_cifar10(root: str):
    """Returns (tasks, indices, number of training images). `indices` holds, per task, the
    training-image index of every row of x_train and of x_pool, for the example ids of the
    disjointness assertion. The split repeats data.split_mnist: one generator seeded with
    BENCHMARK_SEED, one permutation per task in order, the first 10% is the pool."""
    xtr, ytr, xte, yte = load_cifar10(root)
    rng = np.random.default_rng(BENCHMARK_SEED)
    tasks, indices = [], []
    for t, (a, b) in enumerate(PAIRS):
        g = np.flatnonzero((ytr == a) | (ytr == b))
        mte = (yte == a) | (yte == b)
        idx = rng.permutation(len(g))
        n_pool = int(round(HELDOUT_FRACTION * len(g)))
        pool, train = g[idx[:n_pool]], g[idx[n_pool:]]
        tasks.append(Task(f"cifar{t}", (a, b), xtr[train], ytr[train], xtr[pool], ytr[pool], xte[mte], yte[mte]))
        indices.append((train, pool))
    return tasks, indices, len(ytr)
