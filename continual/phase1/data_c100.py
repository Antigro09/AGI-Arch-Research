"""Split CIFAR-100 for Phase 1 (continual/phase1/README.md, section "Data").

Benchmark (the standard one, as in Mammoth's seq-cifar100 and the X-DER paper):
10 tasks of 10 classes in label order (task t = fine classes 10t..10t+9), class-incremental,
one 100-way head, no task identity at test time.

The file is the binary version of CIFAR-100 from its authors' page:

    https://www.cs.toronto.edu/~kriz/cifar-100-binary.tar.gz

It must be at <root>/CIFAR100/cifar-100-binary.tar.gz. This module does not download it.
The archive is read as raw bytes: per image one coarse-label byte, one fine-label byte and
3072 pixel bytes (red, green, blue planes, row by row). Nothing in it is unpickled,
extracted to disk or executed. Its size and its MD5 as published on the CIFAR page are
checked on every load, with the SHA-256 recorded when the file was first read.

Three disjoint roles for the 50,000 training images, fixed here by image index and label
only (no pixel and no model is looked at), with generators declared below:

  audit pool  AUDIT_PER_CLASS images per class (10% of each class). Never trained on in any
              Phase 1 run that reports a certificate, never used for any dev decision.
              Only `load(..., role="confirmatory")` returns it, and that refuses unless
              PREREG_PHASE1.md exists and says STATUS: LOCKED.
  dev val     VAL_PER_CLASS images per class, drawn from the non-audit images. Used for
              every dev decision (hyperparameters, variant choice), as X-DER's 10% split.
  train       the rest.

Roles:
  "protocol"     full 50,000 training images, test file for scoring. Only for the
                 baseline-reproduction gate (published numbers use the full training set).
                 No certificate, no audit, no decision about the method is made from it.
  "dev"          train = non-audit, non-val images; eval = dev val. Audit pool withheld.
  "dev_test"     train = non-audit images (train + val); eval = test file. For reporting
                 dev baselines on the standard test set only after choices are frozen.
  "confirmatory" train = non-audit images; audit pool returned; test file. Needs the lock.
"""
from __future__ import annotations

import hashlib
import os
import re
import tarfile
from dataclasses import dataclass

import numpy as np

ARCHIVE = os.path.join("CIFAR100", "cifar-100-binary.tar.gz")
ARCHIVE_BYTES = 168_513_733
ARCHIVE_MD5 = "03b5dce01913d631647c71ecec9e9cb8"  # published on https://www.cs.toronto.edu/~kriz/cifar.html
ARCHIVE_SHA256 = "58a81ae192c23a4be8b1804d68e518ed807d710a4eb253b1f2a199162a40d8ec"  # recorded 2026-12-10 on first read
RECORD_BYTES = 2 + 3072
N_CLASSES = 100
N_TASKS = 10
CLASSES_PER_TASK = 10
TRAIN_PER_CLASS = 500
PHASE1_SEED = 20261211  # new for Phase 1; fixes the audit pool and the dev val split
AUDIT_PER_CLASS = 50  # 10% of each class
VAL_PER_CLASS = 45  # 10% of each class's non-audit images
PREREG_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "PREREG_PHASE1.md")
ROLES = ("protocol", "dev", "dev_test", "confirmatory")


def check_archive(path: str) -> str:
    """Refuse a file that is not the published archive, before anything in it is parsed.
    Returns its SHA-256."""
    if not os.path.exists(path):
        raise FileNotFoundError(
            "CIFAR-100 is not there. Put cifar-100-binary.tar.gz from "
            "https://www.cs.toronto.edu/~kriz/cifar-100-binary.tar.gz into <data root>/CIFAR100/."
        )
    if os.path.getsize(path) != ARCHIVE_BYTES:
        raise ValueError(f"the CIFAR-100 archive has {os.path.getsize(path)} bytes, expected {ARCHIVE_BYTES}")
    md5, sha = hashlib.md5(), hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            md5.update(block)
            sha.update(block)
    if md5.hexdigest() != ARCHIVE_MD5 or sha.hexdigest() != ARCHIVE_SHA256:
        raise ValueError("the CIFAR-100 archive does not have the published checksum")
    return sha.hexdigest()


def parse_records(raw: np.ndarray, name: str):
    """(pixels uint8 (n, 3072), fine labels int64) from the bytes of one binary file."""
    if raw.size == 0 or raw.size % RECORD_BYTES:
        raise ValueError(f"{name} is not a whole number of {RECORD_BYTES}-byte records")
    rec = raw.reshape(-1, RECORD_BYTES)
    if rec[:, 0].max() > 19:
        raise ValueError(f"{name} has a coarse label above 19")
    y = rec[:, 1].astype(np.int64)
    if y.max() > 99:
        raise ValueError(f"{name} has a fine label above 99")
    return rec[:, 2:].copy(), y


def _member(tar: tarfile.TarFile, name: str) -> np.ndarray:
    members = [m for m in tar.getmembers() if m.isfile() and os.path.basename(m.name) == name]
    if len(members) != 1:
        raise ValueError(f"the archive holds {len(members)} files named {name}")
    return np.frombuffer(tar.extractfile(members[0]).read(), dtype=np.uint8)


def load_cifar100(root: str):
    """(x_train, y_train, x_test, y_test): uint8 (n, 3072) in file order, int64 fine labels."""
    path = os.path.join(root, ARCHIVE)
    check_archive(path)
    with tarfile.open(path, "r:gz") as tar:
        xtr, ytr = parse_records(_member(tar, "train.bin"), "train.bin")
        xte, yte = parse_records(_member(tar, "test.bin"), "test.bin")
    if len(ytr) != 50_000 or len(yte) != 10_000:
        raise ValueError("unexpected CIFAR-100 sizes")
    if not (np.bincount(ytr, minlength=100) == TRAIN_PER_CLASS).all():
        raise ValueError("CIFAR-100 train is not 500 images per class")
    return xtr, ytr, xte, yte


def role_indices(y_train: np.ndarray) -> dict[str, np.ndarray]:
    """Training-image indices of each role. Depends on the labels and PHASE1_SEED only."""
    audit, val, train = [], [], []
    for c in range(N_CLASSES):
        g = np.flatnonzero(y_train == c)
        perm = np.random.default_rng([PHASE1_SEED, 1, c]).permutation(len(g))
        a = g[perm[:AUDIT_PER_CLASS]]
        rest = g[perm[AUDIT_PER_CLASS:]]
        perm2 = np.random.default_rng([PHASE1_SEED, 2, c]).permutation(len(rest))
        audit.append(a)
        val.append(rest[perm2[:VAL_PER_CLASS]])
        train.append(rest[perm2[VAL_PER_CLASS:]])
    out = {k: np.sort(np.concatenate(v)) for k, v in (("audit", audit), ("val", val), ("train", train))}
    assert not set(out["audit"]) & set(out["val"]) and not set(out["audit"]) & set(out["train"])
    assert not set(out["val"]) & set(out["train"])
    assert sum(len(v) for v in out.values()) == len(y_train)
    return out


def prereg_locked(path: str | None = None) -> bool:
    path = PREREG_PATH if path is None else path  # read at call time
    if not os.path.exists(path):
        return False
    with open(path, encoding="utf-8") as f:
        return re.search(r"^STATUS: LOCKED\s*$", f.read(), flags=re.M) is not None


@dataclass
class C100Task:
    t: int
    classes: tuple[int, ...]
    x_train: np.ndarray  # uint8 (n, 3072)
    y_train: np.ndarray
    idx_train: np.ndarray  # training-file indices, for disjointness checks
    x_eval: np.ndarray  # dev val (role dev) or test file
    y_eval: np.ndarray
    x_audit: np.ndarray | None = None  # confirmatory only
    y_audit: np.ndarray | None = None
    idx_audit: np.ndarray | None = None


def task_classes(t: int) -> tuple[int, ...]:
    return tuple(range(CLASSES_PER_TASK * t, CLASSES_PER_TASK * (t + 1)))


def build_tasks(xtr, ytr, xte, yte, role: str) -> list[C100Task]:
    if role not in ROLES:
        raise ValueError(f"role must be one of {ROLES}")
    if role == "confirmatory" and not prereg_locked():
        raise PermissionError("the audit pool is only returned after PREREG_PHASE1.md is LOCKED")
    r = role_indices(ytr)
    if role == "protocol":
        tr_idx, ev = np.arange(len(ytr)), (xte, yte)
    elif role == "dev":
        tr_idx, ev = r["train"], (xtr[r["val"]], ytr[r["val"]])
    else:  # dev_test, confirmatory
        tr_idx, ev = np.sort(np.concatenate([r["train"], r["val"]])), (xte, yte)
    tasks = []
    for t in range(N_TASKS):
        cls = task_classes(t)
        m_tr = np.isin(ytr[tr_idx], cls)
        m_ev = np.isin(ev[1], cls)
        it = tr_idx[m_tr]
        task = C100Task(t, cls, xtr[it], ytr[it], it, ev[0][m_ev], ev[1][m_ev])
        if role == "confirmatory":
            ia = r["audit"][np.isin(ytr[r["audit"]], cls)]
            task.x_audit, task.y_audit, task.idx_audit = xtr[ia], ytr[ia], ia
        tasks.append(task)
    return tasks


def load(root: str, role: str) -> list[C100Task]:
    return build_tasks(*load_cifar100(root), role=role)
