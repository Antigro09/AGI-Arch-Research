"""Phase 6 unit tests that need neither CIFAR-100 nor the PSMU repository."""
import os
import sys

import numpy as np
import pytest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "phase6"))
import common6 as C  # noqa: E402
import score6  # noqa: E402
import tune6  # noqa: E402

Y = np.random.default_rng(0).permutation(np.repeat(np.arange(100), 500))


def test_layouts():
    assert C.BOX_BYTES == 410_400
    big, small = C.layout(C.BIG_BUDGET, 500), C.layout(C.BOX_BYTES, 500)
    p2 = C.layout(C.BIG_BUDGET, 500, extra_bytes=C.BOX_BYTES)
    assert big["audit_per_task"] == p2["audit_per_task"] == 500 and small["audit_per_task"] == 39
    assert big["slots"] - p2["slots"] in (C.BOX_BYTES // C.SLOT_BYTES, C.BOX_BYTES // C.SLOT_BYTES + 1)
    for lay, b in ((big, C.BIG_BUDGET), (small, C.BOX_BYTES), (p2, C.BIG_BUDGET)):
        assert b - C.SLOT_BYTES < lay["total"] <= b


def test_floor_ceilings():
    assert C.cp_lower(39, 39, C.DELTA_OURS) == pytest.approx(0.8357, abs=1e-3)
    assert C.cp_lower(500, 500, C.DELTA_PSMU) == pytest.approx(0.9897, abs=1e-3)


def test_dev_roles_are_disjoint_and_leave_the_audit_pool_alone():
    ids = C.split_ids(Y, "dev", 80)
    pool = C.data_c100.role_indices(Y)["audit"]
    used = np.concatenate([np.concatenate(ids[k]) for k in ("train", "decide", "heldout")])
    assert not np.intersect1d(used, pool).size and len(used) == 45_000
    for t in range(C.T):
        assert len(ids["train"][t]) == 3750 and len(ids["decide"][t]) == 300 and len(ids["heldout"][t]) == 450
        assert np.isin(ids["fit"][t], ids["train"][t]).all() and len(ids["fit"][t]) == C.FIT_SIZE
        a = C.audit_ids(ids, 80, t, 39)
        assert np.isin(a, ids["heldout"][t]).all() and len(np.unique(a)) == 39


def test_confirmatory_needs_the_lock(monkeypatch):
    monkeypatch.setattr(C, "PREREG", "/nonexistent")
    with pytest.raises(PermissionError):
        C.split_ids(Y, "confirmatory", 800)
    with pytest.raises(SystemExit):
        C.role_of_seed(800)
    with pytest.raises(SystemExit):
        C.role_of_seed(700)


def test_grids_start_with_the_released_setting():
    p1 = tune6.grid_p1()
    assert p1[0] == {"inc": 0.2, "lr": 0.02, "epochs": 5} and len(p1) == 24
    p2 = tune6.grid_p2(p1[0])
    assert p2[0] == {"inc": 0.2, "target": 0.65, "carve": 1, "policy": "released", "lr": 0.02, "epochs": 5}
    assert len(p2) == 36
    moved = tune6.grid_p2({"inc": 0.1, "lr": 0.02, "epochs": 20})
    assert moved[0] == p2[0] and len(moved) == 37 and all(h["epochs"] == 20 for h in moved[1:])


def test_edges_and_pick(tmp_path):
    def put(arm, hp, f1):
        for s in C.TUNE_SEEDS:
            n = len(list(tmp_path.iterdir()))
            C.write_json(str(tmp_path / f"{arm}_s{s}_{n}.json"), {"hp": hp, "seed": s, "F1": f1})

    for hp in tune6.grid_p1():
        put("P1", hp, 7.0 if hp == {"inc": 0.1, "lr": 0.02, "epochs": 20} else 5.0)
    res = str(tmp_path)
    e1 = tune6.edge("P1", tune6.ranking(res, "P1", tune6.grid(res, "P1"))[0][1])
    assert [h["inc"] for h in e1] == [0.05, 0.02] and all(h["epochs"] == 20 for h in e1)
    with pytest.raises(SystemExit):
        tune6.final(res, "P1")  # edge runs missing
    put("P1", e1[0], 8.0)
    put("P1", e1[1], 6.0)
    assert tune6.final(res, "P1")[0][1] == e1[0]
    assert len(tune6.grid(res, "P2")) == 37
    assert tune6.edge("P2", {"inc": 0.2}) == [] and len(tune6.edge("P2", {"inc": 0.35, "carve": 0})) == 4


def test_verdict():
    s = {"diff1": {"mean": 5.0}, "diff2": {"mean": 9.9}, **{a: {"validity_runs": 3} for a in score6.CLAIM_ARMS}}
    lock = {"t1": 5.0, "t2": 10.0, "K1_claimed": True, "K2_claimed": True}
    assert score6.verdict(s, lock)[1] == "FAIL: K2"
    assert score6.verdict(s, {**lock, "K2_claimed": False})[1] == "PASS"
