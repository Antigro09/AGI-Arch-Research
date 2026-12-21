"""Shared Phase 4 settings: Split Tiny ImageNet in 40 tasks of 5 classes (CoP2L's benchmark).

PREREG_PHASE4_DRAFT.md is the plan; the audit pool and seeds >= 600 are refused until
PREREG_PHASE4.md exists and says STATUS: LOCKED.

Label order. Phase 2's arrays (data_tiny.load_tiny, its feature caches) number the classes by
the wnids sorted as strings, and Phase 2's roles (data_tiny.role_indices) are defined on that
numbering. Avalanche's TinyImagenet numbers them in wnids.txt FILE order, and CoP2L's task t is
Avalanche classes 5t..5t+4 (fixed_class_order = arange(200), patch P0-T). So the roles are
always computed on Phase 2 labels, and the learners see `to_avalanche(y)`.
"""
from __future__ import annotations

import os
import re
import sys
import zipfile

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "phase2"))
sys.path.insert(0, os.path.join(HERE, "..", "phase3"))
import data_tiny  # noqa: E402

PREREG = os.path.join(HERE, "PREREG_PHASE4.md")
DEV_SEEDS = (60, 61, 62, 63, 64)
GATE_SEEDS = (60, 61, 62)
CONF_SEEDS = tuple(range(600, 620))
T, CPT, NC = 40, 5, 200
IMAGE_BYTES, LABEL_BYTES = data_tiny.IMAGE_BYTES, 1  # 12,288 + 1
COP2L_MEM = 2000
BUDGET_C = COP2L_MEM * (IMAGE_BYTES + LABEL_BYTES)  # 24,578,000: CoP2L's own buffer
BUDGET_E = (1_536_500, 6_146_000)  # E arms: Phase 3's budgets (a 384-d code costs the same)
AUDIT_SHARE = 0.25
PUBLISHED_FAA = 51.59  # arXiv 2503.10503v4, Table 11, CoP2L (ViT), class-incremental, 40 tasks
ENCODERS = {"dino": 384, "places365": 512}


def prereg_locked() -> bool:
    if not os.path.exists(PREREG):
        return False
    with open(PREREG) as f:
        return re.search(r"^STATUS: LOCKED", f.read(), re.M) is not None


def check_seed(seed: int, role: str) -> None:
    if role == "confirmatory" or seed >= 600:
        if not prereg_locked():
            raise SystemExit(f"seed {seed} / role {role} needs PREREG_PHASE4.md STATUS: LOCKED")
        if role != "confirmatory" or seed not in CONF_SEEDS:
            raise SystemExit(f"confirmatory runs use seeds {CONF_SEEDS[0]}-{CONF_SEEDS[-1]} only")
    elif seed not in DEV_SEEDS:
        raise SystemExit(f"dev runs use seeds {DEV_SEEDS}")


def roles(y_phase2: np.ndarray, role: str) -> tuple[np.ndarray, np.ndarray]:
    """(train indices, held-out indices) per role; Phase 2's split, seed 20261214, on Phase 2 labels."""
    r = data_tiny.role_indices(np.asarray(y_phase2))
    if role == "dev":
        return r["train"], r["val"]
    if role == "confirmatory":
        if not prereg_locked():
            raise PermissionError("the audit pool is only read after PREREG_PHASE4.md is LOCKED")
        return np.sort(np.concatenate([r["train"], r["val"]])), r["audit"]
    raise ValueError(role)


def wnids_file_order(data_root: str) -> list[str]:
    """wnids.txt as listed in the archive (Avalanche's class numbering). Reads that one member."""
    path = os.path.join(data_root, data_tiny.ARCHIVE)
    data_tiny.check_archive(path)
    with zipfile.ZipFile(path) as zf:
        w = zf.read("tiny-imagenet-200/wnids.txt").decode("ascii").split()
    if len(w) != NC or len(set(w)) != NC:
        raise ValueError("wnids.txt does not list 200 distinct classes")
    return w


def avalanche_map(wnids_in_file_order: list[str]) -> np.ndarray:
    """m[phase2_label] = avalanche_label."""
    srt = sorted(wnids_in_file_order)
    pos = {w: i for i, w in enumerate(wnids_in_file_order)}
    return np.array([pos[w] for w in srt], dtype=np.int64)


def code_bytes(dim: int) -> float:
    return dim * 4 / 8  # int4


def c1_plan(budget: int, n_heldout_per_task: int, dim: int) -> dict:
    """Arm C1 (Phase 3's rule, Tiny bytes): audit as int4 codes (25% share, capped at the
    held-out images per task), quantiser tables and an 8-byte counter, the rest raw images."""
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
    """A C0 result in the authors' layout (as Phase 3's common3.load_c0)."""
    import json

    d = json.load(open(path))
    if "cop2l_log" in d:
        log = dict(d["cop2l_log"])
        log["time"] = {"total_time": d["wall_seconds"]}
        log["acc_test_matrix"] = d.get("acc_test")
        return log
    return d
