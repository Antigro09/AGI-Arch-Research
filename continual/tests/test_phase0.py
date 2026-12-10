"""Phase 0 tests: the image-level split (needs the MNIST files in continual/data), the
image-level assertion on synthetic tasks, exact Clopper-Pearson coverage at the audit sizes
used, and the scoring on synthetic records.
Run: python -m pytest continual/tests/test_phase0.py"""
import os
import sys

import numpy as np
import pytest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)

import run_dev  # noqa: E402
import summarize_phase0 as S  # noqa: E402
from arms import ARMS  # noqa: E402
from arms_phase0 import P0BaselineA, P0Variant  # noqa: E402
from arms_round3 import AuditedReplay, AuditLeakError  # noqa: E402
from gate import clopper_pearson_lb  # noqa: E402
from test_round3 import A_TEST, CFG, M_TEST, tagged_setup  # noqa: E402

DATA = os.path.join(HERE, "..", "data")
HAVE_MNIST = os.path.isdir(os.path.join(DATA, "MNIST"))


def _run(cls, layout, name="p0_test"):
    tasks, tagged, indices, n_images = tagged_setup(layout)
    T = len(tasks)
    verify = {}
    for j, (_, po) in enumerate(indices):
        verify[j] = (tasks[j].x_pool[:5], tasks[j].y_pool[:5], np.array([], dtype=int))
    cfg = dict(CFG, r3_audit_per_task=A_TEST, r3_audit_seed=0, r3_n_example_ids=T * n_images,
               p0_n_images=n_images)
    if cls is P0Variant:
        cfg.update(r4_codec="b1", r4_audit_per_task=A_TEST, r4_replay_bytes=99)

    def factory(c, rng, ledger):
        arm = cls(c, rng, ledger)
        if hasattr(arm, "p0_n"):
            arm.p0_verify = verify
        return arm

    ARMS[name] = factory
    try:
        return run_dev.run_one(tagged, name, M_TEST, 0, cfg)
    finally:
        ARMS.pop(name, None)


def test_round3_check_misses_image_reuse_that_phase0_catches():
    # The round-3 (task, image) assertion passes on a permuted-style layout in which a pool
    # image of one task is a training image of another; the image-level assertion raises.
    _run(AuditedReplay, "permuted")
    with pytest.raises(AuditLeakError):
        _run(P0BaselineA, "permuted")
    with pytest.raises(AuditLeakError):
        _run(P0Variant, "permuted")


def test_image_level_passes_on_disjoint_layout():
    for cls in (P0BaselineA, P0Variant):
        _, out = _run(cls, "split")
        assert out["arm_extra"]["image_level"]["violations"] == 0
        assert len(out["arm_extra"]["verify_acc"]) == 3


def _pmf(n, p):
    k = np.arange(n + 1)
    from math import lgamma, log
    lg = np.array([lgamma(n + 1) - lgamma(i + 1) - lgamma(n - i + 1) for i in k])
    with np.errstate(divide="ignore"):
        return np.exp(lg + k * log(p) + (n - k) * np.log1p(-p))


@pytest.mark.parametrize("n", [100, 200, 600])
@pytest.mark.parametrize("T", [5, 10])
def test_cp_exact_coverage_enumerated(n, T):
    d = S.DELTA / (T * (T + 1) // 2)
    lb = np.array([clopper_pearson_lb(k, n, d) for k in range(n + 1)])
    for p in np.linspace(0.5, 0.999, 120):
        miss = _pmf(n, p)[lb > p].sum()
        assert miss <= d * (1 + 1e-9), (n, T, p, miss, d)


def _fake(arm, b, T, n, rng):
    """A record in run_phase0's format with known outcomes."""
    R = rng.uniform(0.8, 0.95, size=(T, T)).tolist()
    ver = [{"after_task": t, "acc": {str(j): 0.9 for j in range(t + 1)}} for t in range(T)]
    if arm == "variant":
        oc = [{"after_task": t, "n": n, "outcomes": {
            str(j): np.packbits(rng.random(n) < 0.9).tobytes().hex() for j in range(t + 1)}} for t in range(T)]
        extra = {"audit_outcomes": oc, "verify_acc": ver}
    else:
        extra = {"audit_counts": [{"after_task": t, "correct": {str(j): int(0.9 * n) for j in range(t + 1)}}
                                  for t in range(T)], "verify_acc": ver}
    return {"R": R, "arm_extra": extra}


def test_scoring_nested_and_selection():
    rng = np.random.default_rng(0)
    T = 5
    rec = _fake("variant", "split", T, 600, rng)
    full = S.score(rec, "variant", "split")
    oc = S.final_counts(rec, "variant", "split")
    d = 0.05 / 15
    want = np.mean([clopper_pearson_lb(int(oc[j].sum()), 600, d) for j in range(T - 1)])
    assert abs(full["F1"] - want) < 1e-12
    n100 = S.score(rec, "variant", "split", n_use=100)
    want100 = np.mean([clopper_pearson_lb(int(oc[j][:100].sum()), 100, d) for j in range(T - 1)])
    assert abs(n100["F1"] - want100) < 1e-12
    adj = S.score(rec, "variant", "split", k_designs=6)
    assert adj["F1"] < full["F1"]
    base = S.score(_fake("baseline", "split", T, 200, rng), "baseline", "split")
    assert abs(base["F1"] - clopper_pearson_lb(180, 200, d)) < 1e-12


@pytest.mark.skipif(not HAVE_MNIST, reason="MNIST files not present")
def test_mnist_image_level_split():
    import data_phase0 as D
    for b in ("split", "permuted"):
        s = D.build_split(b, DATA)
        allpool = np.unique(np.concatenate(s.pool_idx))
        alltrain = np.unique(np.concatenate(s.train_idx))
        assert np.intersect1d(allpool, alltrain).size == 0
        assert np.intersect1d(allpool, s.old_pool_images).size == 0
        if b == "permuted":
            assert len(allpool) == 6000 and len(alltrain) == 54000
            ch = D.chunk_rows(200)
            assert len(np.unique(np.concatenate(ch))) == 6000
            assert all(len(c) == 600 for c in ch)
        for seed in (200, 219):
            for a in (100, 200, 600):
                if b == "split" and a == 100:
                    continue
                ver = D.verification_sets(s, DATA, seed, a)
                tasks, tagged, idx = D.tasks_for_seed(s, DATA, seed)
                from arms_round3 import audit_order
                for j, (tr, pool) in enumerate(idx):
                    drawn = pool[audit_order(seed, j, len(pool))[:a]]
                    assert np.intersect1d(drawn, ver[j][2]).size == 0
                    assert np.intersect1d(ver[j][2], alltrain).size == 0
