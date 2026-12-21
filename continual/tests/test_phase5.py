"""Phase 5 unit tests that need neither MNIST nor the PSMU repository."""
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, os.path.join(HERE, "..", "phase5"))
import common5 as C  # noqa: E402
from bounds_round4 import cp  # noqa: E402


def test_cp_matches_round4():
    for k, n in [(0, 18), (18, 18), (550, 600), (300, 2400), (1, 1)]:
        x = np.r_[np.ones(k), np.zeros(n - k)]
        assert abs(C.cp_lower(k, n, 0.05 / 15) - cp(x, 0.05 / 15)) < 1e-12


def test_layouts():
    box = C.box_bytes(6179)
    assert box == 49_432
    big = C.ours_layout(C.BIG_BUDGET)
    assert big["audit_per_task"] == 600 and big["slots"] == 12_231 and big["total"] <= C.BIG_BUDGET
    small = C.ours_layout(box)
    assert small["audit_per_task"] == 18 and small["slots"] == 389 and small["total"] <= box
    p2 = C.ours_layout(C.BIG_BUDGET, extra_bytes=box)
    assert p2["audit_per_task"] == 600 and p2["slots"] == 11_751 and p2["total"] <= C.BIG_BUDGET


def test_floor_ceiling_at_psmu_bytes():
    # 18 of 18 correct at 0.05/15 caps a floor near 72.8: the price of PSMU's byte count for us
    assert abs(C.cp_lower(18, 18, C.DELTA_OURS) - (C.DELTA_OURS) ** (1 / 18)) < 1e-9


def test_codec():
    x = np.array([0, 127, 128, 255], dtype=np.uint8)
    assert C.b1(x).tolist() == [0, 0, 255, 255]
