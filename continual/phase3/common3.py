"""Shared Phase 3 settings: the lock, seed ranges, roles, the DINO input path, the byte plan.

PREREG_PHASE3_DRAFT.md is the plan; the audit pool and seeds >= 500 are refused until
PREREG_PHASE3.md exists and says STATUS: LOCKED.
"""
from __future__ import annotations

import os
import re
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "phase1"))
import data_c100  # noqa: E402

PREREG = os.path.join(HERE, "PREREG_PHASE3.md")
DEV_SEEDS = (40, 41, 42, 43, 44)
CONF_SEEDS = tuple(range(500, 520))
T, CPT, NC = 10, 10, 100
BUDGET_LARGE, BUDGET_SMALL = 6_146_000, 1_536_500
AUDIT_SHARE = 0.25
IMAGE_BYTES, LABEL_BYTES = 3072, 1
DINO_REPO, DINO_NAME, DINO_DIM, DINO_SIDE = "facebookresearch/dino:main", "dino_vits8", 384, 64


def prereg_locked() -> bool:
    if not os.path.exists(PREREG):
        return False
    with open(PREREG) as f:
        return re.search(r"^STATUS: LOCKED", f.read(), re.M) is not None


def check_seed(seed: int, role: str) -> None:
    if role == "confirmatory" or seed >= 500:
        if not prereg_locked():
            raise SystemExit(f"seed {seed} / role {role} needs PREREG_PHASE3.md STATUS: LOCKED")
        if role != "confirmatory" or seed not in CONF_SEEDS:
            raise SystemExit(f"confirmatory runs use seeds {CONF_SEEDS[0]}-{CONF_SEEDS[-1]} only")
    elif seed not in DEV_SEEDS:
        raise SystemExit(f"dev runs use seeds {DEV_SEEDS}")


def roles(y_train: np.ndarray, role: str) -> tuple[np.ndarray, np.ndarray]:
    """(train indices, held-out indices for the audit) per role; Phase 1's split, seed 20261211."""
    r = data_c100.role_indices(np.asarray(y_train))
    if role == "dev":
        return r["train"], r["val"]
    if role == "confirmatory":
        if not prereg_locked():
            raise PermissionError("the audit pool is only read after PREREG_PHASE3.md is LOCKED")
        return np.sort(np.concatenate([r["train"], r["val"]])), r["audit"]
    raise ValueError(role)


def dino_transform():
    """The authors' input path: PIL image -> Resize((64, 64)) -> ToTensor -> Normalize(0.5, 0.5)."""
    import torchvision.transforms as transforms

    return transforms.Compose([
        transforms.Resize((DINO_SIDE, DINO_SIDE)),
        transforms.ToTensor(),
        transforms.Normalize(mean=[0.5, 0.5, 0.5], std=[0.5, 0.5, 0.5]),
    ])


def code_bytes(dim: int = DINO_DIM) -> float:
    return dim * 4 / 8  # int4


def c1_plan(budget: int, n_heldout_per_task: int, dim: int = DINO_DIM) -> dict:
    """Arm C1: audit as int4 codes (25% share, capped at the held-out images per task), the
    quantiser tables and an 8-byte counter charged, and the rest as raw-image replay."""
    audit_item = code_bytes(dim) + LABEL_BYTES
    a = min(int(AUDIT_SHARE * budget / T / audit_item), n_heldout_per_task)
    fixed = 8 * dim + 8
    left = budget - fixed - T * a * audit_item
    mem = int(left // (IMAGE_BYTES + LABEL_BYTES))
    charged = fixed + T * a * audit_item + mem * (IMAGE_BYTES + LABEL_BYTES)
    assert charged <= budget
    return {"audit_per_task": a, "audit_item_bytes": audit_item, "fixed_bytes": fixed,
            "mem_size": mem, "charged_bytes": int(charged)}


def load_c0(path: str) -> dict:
    """A C0 result in the authors' layout (their script writes it directly; run_cop2l.py --arm C0
    --cached nests it under cop2l_log and records wall time separately)."""
    import json

    d = json.load(open(path))
    if "cop2l_log" in d:
        log = dict(d["cop2l_log"])
        log["time"] = {"total_time": d["wall_seconds"]}
        return log
    return d
