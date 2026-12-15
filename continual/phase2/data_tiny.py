"""Split Tiny ImageNet for Phase 2 (continual/phase2/README.md, section "Data").

Benchmark (as Mammoth's seq-tinyimg and the DER / X-DER papers): 200 classes, 10 tasks of
20 classes, class-incremental, one 200-way head, no task identity at test time. Classes are
the 200 WordNet ids of `wnids.txt` sorted as strings; task t = class indices 20t..20t+19.

The file is the archive from the CS231n page:

    http://cs231n.stanford.edu/tiny-imagenet-200.zip

It must be at <root>/TinyImageNet/tiny-imagenet-200.zip. This module does not download it.
Its MD5 is checked against the value that torchvision-style loaders publish
(90528d7ca1a48142e341f4ef8d21d0de, e.g. pytorch-ood's TinyImageNet class). The SHA-256 is
recorded on the first read on Anthony's machine and pinned in ARCHIVE_SHA256 before the
lock; the confirmatory role refuses to run while it is not pinned.

The archive is read in place with zipfile; nothing is extracted to disk or executed. Each
JPEG is decoded with Pillow, converted to RGB (some Tiny ImageNet images are greyscale)
and must be 64x64. Images are held as uint8 (n, 12288) in channel-plane order (all red,
then green, then blue, row by row), the same layout as the CIFAR binary files. The decoded
arrays are cached next to the archive (not committed).

Images: train 500 per class (100,000). The labelled `val` folder, 50 per class (10,000), is
the test file, as in every Split Tiny ImageNet paper (the official test folder has no
labels).

Known contamination, stated before any run: Tiny ImageNet images are downsampled ImageNet
images. An encoder trained on ImageNet-1k has, with high probability, seen many of these
images with their labels. Phase 2 therefore makes no claim with the ImageNet encoder on
Tiny ImageNet (PREREG_PHASE2_DRAFT.md).

Roles of the 100,000 training images, fixed here by index and label only (no pixel and no
model is looked at), with the seed PHASE2_SEED:

  audit pool  50 per class (1,000 per task). Only role "confirmatory" returns it, and that
              needs PREREG_PHASE2.md with STATUS: LOCKED.
  dev val     45 per class from the non-audit images. Every dev decision.
  train       the rest (405 per class).

Roles: "dev" (train / dev val), "confirmatory" (train + dev val / audit pool, test file).
"""
from __future__ import annotations

import hashlib
import io
import os
import re
import zipfile

import numpy as np

ARCHIVE = os.path.join("TinyImageNet", "tiny-imagenet-200.zip")
CACHE = os.path.join("TinyImageNet", "tiny_uint8.npz")
ARCHIVE_MD5 = "90528d7ca1a48142e341f4ef8d21d0de"
ARCHIVE_SHA256 = "6198c8ae015e2b3e007c7841da39ec069199b9aa3bfa943a462022fe5e43c821"  # pinned 2026-12-14 from the first read on Anthony's Mac (results/phase2/DOWNLOADS.md)
SIDE = 64
IMAGE_BYTES = 3 * SIDE * SIDE  # 12,288
N_CLASSES = 200
N_TASKS = 10
CLASSES_PER_TASK = 20
TRAIN_PER_CLASS = 500
TEST_PER_CLASS = 50
PHASE2_SEED = 20261214  # new for Phase 2; fixes the Tiny ImageNet audit pool and dev val split
AUDIT_PER_CLASS = 50
VAL_PER_CLASS = 45
HERE = os.path.dirname(os.path.abspath(__file__))
PREREG_PATH = os.path.join(HERE, "PREREG_PHASE2.md")


def prereg_locked(path: str | None = None) -> bool:
    path = PREREG_PATH if path is None else path
    if not os.path.exists(path):
        return False
    with open(path, encoding="utf-8") as f:
        return re.search(r"^STATUS: LOCKED\s*$", f.read(), flags=re.M) is not None


def file_hashes(path: str) -> tuple[str, str]:
    md5, sha = hashlib.md5(), hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            md5.update(block)
            sha.update(block)
    return md5.hexdigest(), sha.hexdigest()


def check_archive(path: str) -> str:
    """Refuse a file that is not the published archive. Returns its SHA-256."""
    if not os.path.exists(path):
        raise FileNotFoundError(
            "Tiny ImageNet is not there. Put tiny-imagenet-200.zip from "
            "http://cs231n.stanford.edu/tiny-imagenet-200.zip into <data root>/TinyImageNet/."
        )
    md5, sha = file_hashes(path)
    if md5 != ARCHIVE_MD5:
        raise ValueError(f"the Tiny ImageNet archive has MD5 {md5}, expected {ARCHIVE_MD5}")
    if ARCHIVE_SHA256 is not None and sha != ARCHIVE_SHA256:
        raise ValueError("the Tiny ImageNet archive does not have the pinned SHA-256")
    return sha


def decode_jpeg(b: bytes) -> np.ndarray:
    """JPEG bytes -> uint8 (12288,) channel planes. Refuses anything that is not 64x64."""
    from PIL import Image

    with Image.open(io.BytesIO(b)) as im:
        if im.size != (SIDE, SIDE):
            raise ValueError(f"image of size {im.size}, expected {(SIDE, SIDE)}")
        a = np.asarray(im.convert("RGB"), dtype=np.uint8)  # (64, 64, 3)
    return np.ascontiguousarray(a.transpose(2, 0, 1)).reshape(-1)


def parse_archive(zf: zipfile.ZipFile):
    """(x_train, y_train, x_test, y_test, wnids) from an open archive."""
    names = set(zf.namelist())
    root = "tiny-imagenet-200/"
    wnids = sorted(zf.read(root + "wnids.txt").decode("ascii").split())
    if len(wnids) != N_CLASSES or len(set(wnids)) != N_CLASSES:
        raise ValueError("wnids.txt does not list 200 distinct classes")
    cls = {w: i for i, w in enumerate(wnids)}
    xtr = np.empty((N_CLASSES * TRAIN_PER_CLASS, IMAGE_BYTES), dtype=np.uint8)
    ytr = np.empty(N_CLASSES * TRAIN_PER_CLASS, dtype=np.int64)
    i = 0
    for w in wnids:
        for k in range(TRAIN_PER_CLASS):
            n = f"{root}train/{w}/images/{w}_{k}.JPEG"
            if n not in names:
                raise ValueError(f"missing {n}")
            xtr[i] = decode_jpeg(zf.read(n))
            ytr[i] = cls[w]
            i += 1
    ann = zf.read(root + "val/val_annotations.txt").decode("ascii").strip().splitlines()
    rows = sorted((line.split("\t")[0], line.split("\t")[1]) for line in ann)
    if len(rows) != N_CLASSES * TEST_PER_CLASS:
        raise ValueError("val_annotations.txt does not have 10,000 rows")
    xte = np.empty((len(rows), IMAGE_BYTES), dtype=np.uint8)
    yte = np.empty(len(rows), dtype=np.int64)
    for j, (fname, w) in enumerate(rows):
        xte[j] = decode_jpeg(zf.read(f"{root}val/images/{fname}"))
        yte[j] = cls[w]
    if not (np.bincount(yte, minlength=N_CLASSES) == TEST_PER_CLASS).all():
        raise ValueError("Tiny ImageNet val is not 50 images per class")
    return xtr, ytr, xte, yte, wnids


def load_tiny(root: str):
    """(x_train, y_train, x_test, y_test): uint8 (n, 12288), int64 labels in [0, 200)."""
    path = os.path.join(root, ARCHIVE)
    sha = check_archive(path)
    cache = os.path.join(root, CACHE)
    if os.path.exists(cache):
        z = np.load(cache)
        if str(z["sha256"]) == sha:
            return z["x_train"], z["y_train"], z["x_test"], z["y_test"]
    with zipfile.ZipFile(path) as zf:
        xtr, ytr, xte, yte, wnids = parse_archive(zf)
    np.savez(cache, x_train=xtr, y_train=ytr, x_test=xte, y_test=yte, wnids=np.array(wnids), sha256=np.array(sha))
    print(f"Tiny ImageNet SHA-256 {sha} (pin this in data_tiny.ARCHIVE_SHA256 before the lock)")
    return xtr, ytr, xte, yte


def role_indices(y_train: np.ndarray) -> dict[str, np.ndarray]:
    """Training-image indices of each role. Depends on the labels and PHASE2_SEED only."""
    audit, val, train = [], [], []
    for c in range(N_CLASSES):
        g = np.flatnonzero(y_train == c)
        perm = np.random.default_rng([PHASE2_SEED, 1, c]).permutation(len(g))
        rest = g[perm[AUDIT_PER_CLASS:]]
        perm2 = np.random.default_rng([PHASE2_SEED, 2, c]).permutation(len(rest))
        audit.append(g[perm[:AUDIT_PER_CLASS]])
        val.append(rest[perm2[:VAL_PER_CLASS]])
        train.append(rest[perm2[VAL_PER_CLASS:]])
    out = {k: np.sort(np.concatenate(v)) for k, v in (("audit", audit), ("val", val), ("train", train))}
    assert not set(out["audit"]) & set(out["val"]) and not set(out["audit"]) & set(out["train"])
    assert not set(out["val"]) & set(out["train"])
    assert sum(len(v) for v in out.values()) == len(y_train)
    return out
