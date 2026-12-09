"""Round-4 unit tests: the bounds (coverage by exact enumeration or simulation), the round-4
arm (unchanged learner, 1-bit storage, byte accounting, the disjointness assertion), the
runner (held-out guard, records) and the scoring. Synthetic data, plus the committed round-3
result files for the baseline check. No MNIST download.
Run: python -m pytest continual/tests"""
import json
import math
import os
import sys

import numpy as np
import pytest
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, ".."))
sys.path.insert(0, HERE)

import bounds_round4 as B  # noqa: E402
import data  # noqa: E402
import run_dev  # noqa: E402
import run_round3  # noqa: E402
import run_round4  # noqa: E402
import summarize_round4 as S  # noqa: E402
from arms import EXAMPLE_BYTES, Ledger  # noqa: E402
from arms_round3 import AuditLeakError, tag_labels  # noqa: E402
from arms_round4 import (  # noqa: E402
    B1_BYTES,
    PackedRows,
    Round4Arm,
    encode_b1,
    pack_b1,
    unpack_b1,
    unpack_outcomes,
)
from gate import clopper_pearson_lb, int_predict  # noqa: E402
from test_lid import CFG as LID_CFG  # noqa: E402
from test_lid import toy_tasks  # noqa: E402
from test_round3 import A_TEST, CFG, M_TEST, N_TASKS, make_tasks, state_equal, tagged_setup  # noqa: E402


# --- helpers -------------------------------------------------------------------------
def binom_pmf(n, p):
    if p <= 0:
        return np.eye(1, n + 1, 0)[0]
    if p >= 1:
        return np.eye(1, n + 1, n)[0]
    k = np.arange(n + 1)
    logc = np.array([math.lgamma(n + 1) - math.lgamma(i + 1) - math.lgamma(n - i + 1) for i in k])
    return np.exp(logc + k * math.log(p) + (n - k) * math.log(1 - p))


def ones_first(k, n):
    return np.concatenate([np.ones(k), np.zeros(n - k)])


def split_count(s, sizes):
    """Any per-task outcomes with s correct in total (the pooled bounds only see the total)."""
    out = []
    for n in sizes:
        k = min(s, n)
        out.append(ones_first(k, n))
        s -= k
    return out


def run4(tagged, n_images, codec="u8", a=A_TEST, replay_bytes=785, seed=0, memory=M_TEST):
    return run_round4.run_variant(tagged, n_images, codec, a, replay_bytes, seed, base_cfg=CFG, memory=memory)


class LeakyRound4(Round4Arm):
    """Feeds stored audit rows back into training. Used only to show the assertion firing."""

    def step(self, xb, yb):
        if self.audits:
            stored, ya, ids = self.audits[min(self.audits)]
            xa = unpack_b1(stored) if self.codec == "b1" else stored
            xb = np.concatenate([xb, xa[:2]])
            yb = np.concatenate([yb, tag_labels(ya[:2], ids[:2])])
        super().step(xb, yb)


# --- the split of the 5% ---------------------------------------------------------------
def test_claim_1_shares_the_five_percent_evenly_over_all_floors_of_a_run():
    assert B.n_floors(5) == 15 and B.n_floors(10) == 55
    assert B.delta_each(5) == pytest.approx(0.05 / 15) and B.delta_each(10) == pytest.approx(0.05 / 55)
    x = ones_first(90, 100)
    assert B.task_floor(x, 5) == clopper_pearson_lb(90, 100, 0.05 / 15)
    assert B.task_floor(x, 10) < B.task_floor(x, 5), "more floors in the family, lower floor"


# --- one mean: coverage by exact enumeration -------------------------------------------
@pytest.mark.parametrize("name", ["cp", "hoeffding", "kl", "bernstein"])
@pytest.mark.parametrize("n,delta", [(50, 0.05), (200, 0.05 / 15), (600, 0.05 / 55)])
def test_bound_covers_a_bernoulli_rate_exactly(name, n, delta):
    """These four bounds depend on 0/1 outcomes only through the count, so the chance that
    the bound is above the true rate can be summed exactly over the binomial."""
    bound = np.array([B.BOUNDS[name](ones_first(k, n), delta) for k in range(n + 1)])
    assert (np.diff(bound) >= -1e-12).all(), "more correct outcomes never lower the bound"
    assert (bound <= np.arange(n + 1) / n + 1e-12).all(), "never above the observed rate"
    for p in np.linspace(0.02, 0.995, 80):
        miss = float(binom_pmf(n, p)[bound > p].sum())
        assert miss <= delta * (1 + 1e-9), (name, n, p, miss)


def test_clopper_pearson_is_the_tightest_of_the_count_bounds():
    for n, delta in [(100, 0.05 / 15), (600, 0.05 / 55)]:
        for k in range(1, n + 1):
            x = ones_first(k, n)
            c = B.cp(x, delta)
            assert c >= B.hoeffding(x, delta) - 1e-12 and c >= B.kl(x, delta) - 1e-9


# --- the betting bound -------------------------------------------------------------------
def test_betting_bound_basic_properties():
    assert B.betting(np.zeros(50), 0.05) == 0.0
    assert B.betting(np.array([]), 0.05) == 0.0
    full = B.betting(np.ones(200), 0.05)
    assert 0.95 < full < 1.0
    rng = np.random.default_rng(0)
    for _ in range(50):
        x = (rng.random(300) < 0.9).astype(float)
        b = B.betting(x, 0.05)
        assert 0.0 <= b < 1.0
        worse = x.copy()
        worse[np.flatnonzero(worse)[:5]] = 0.0
        assert B.betting(worse, 0.05) <= b + 1e-9, "turning correct outcomes into errors never raises it"


def test_betting_rejection_is_monotone_in_the_candidate_mean():
    """The bisection is only valid if the wealth falls as the candidate mean rises."""
    rng = np.random.default_rng(1)
    for _ in range(20):
        x = rng.random(120) if rng.random() < 0.5 else (rng.random(120) < 0.8).astype(float)
        n, delta, c = len(x), 0.05, 0.5
        idx = np.arange(n)
        mu_incl = (0.5 + np.cumsum(x)) / (idx + 2.0)
        var_prev = (0.25 + np.concatenate([[0.0], np.cumsum((x - mu_incl) ** 2)[:-1]])) / (idx + 1.0)
        b = np.sqrt(2 * math.log(1 / delta) / (n * var_prev))
        ms = np.linspace(0.01, 0.99, 99)
        wealth = np.array([np.max(np.cumsum(np.log1p(np.minimum(b, c / m) * (x - m)))) for m in ms])
        assert (np.diff(wealth) <= 1e-9).all()


@pytest.mark.parametrize("p", [0.5, 0.8, 0.95])
def test_betting_bound_covers_by_simulation(p):
    rng = np.random.default_rng(int(1000 * p))
    sims, n, delta = 2000, 200, 0.05
    miss = sum(B.betting((rng.random(n) < p).astype(float), delta) > p for _ in range(sims))
    assert miss / sims <= delta + 3 * math.sqrt(delta * (1 - delta) / sims), miss


def test_betting_bound_covers_at_the_small_level_of_claim_1():
    rng = np.random.default_rng(7)
    sims, n, delta, p = 3000, 100, 0.05 / 15, 0.9
    miss = sum(B.betting((rng.random(n) < p).astype(float), delta) > p for _ in range(sims))
    assert miss <= sims * delta + 3 * math.sqrt(sims * delta), miss


def test_empirical_bernstein_and_betting_cover_a_per_index_average():
    """Claim 2 on Y_i = average over tasks of the i-th outcome: values in [0, 1], not 0/1."""
    rng = np.random.default_rng(3)
    rates = np.array([0.99, 0.9, 0.7, 0.4])
    sims, n, delta = 1500, 150, 0.05
    miss = {"bernstein": 0, "betting": 0}
    for _ in range(sims):
        oc = [(rng.random(n) < r).astype(float) for r in rates]
        miss["bernstein"] += B.avg_bernstein(oc, delta) > rates.mean()
        miss["betting"] += B.avg_betting(oc, delta) > rates.mean()
    limit = delta + 3 * math.sqrt(delta * (1 - delta) / sims)
    assert miss["bernstein"] / sims <= limit and miss["betting"] / sims <= limit, miss


# --- claim 2: pooled Clopper-Pearson with unequal per-task rates -----------------------
def poisson_binomial(rates, a):
    """Distribution of the pooled count: a outcomes at each rate."""
    dist = np.array([1.0])
    for r in rates:
        dist = np.convolve(dist, binom_pmf(a, r))
    return dist


POOLED_CASES = [
    ((0.9, 0.9, 0.9, 0.9), 25),
    ((1.0, 0.5), 30),
    ((0.99, 0.9, 0.6, 0.2), 25),
    ((1.0, 1.0, 1.0, 0.0), 20),
    ((0.999, 0.98, 0.95, 0.9, 0.85, 0.8, 0.7, 0.6, 0.5), 20),
    ((0.5, 0.01, 0.01, 0.01), 25),
    ((0.03, 0.0, 0.0, 0.0), 25),  # average rate below 1/n: the guard's case
    ((0.02, 0.01, 0.0, 0.0), 25),
    ((0.0, 0.0), 10),
]


@pytest.mark.parametrize("rates,a", POOLED_CASES)
@pytest.mark.parametrize("delta", [0.05, 0.2])
def test_pooled_clopper_pearson_covers_the_task_average_exactly(rates, a, delta):
    J, n = len(rates), len(rates) * a
    p_bar = float(np.mean(rates))
    dist = poisson_binomial(rates, a)
    bound = np.array([B.avg_pooled_cp(split_count(s, [a] * J), delta) for s in range(n + 1)])
    miss = float(dist[bound > p_bar].sum())
    assert miss <= delta * (1 + 1e-9), (rates, a, miss)


def test_pooled_clopper_pearson_covers_for_random_unequal_rates():
    rng = np.random.default_rng(11)
    for _ in range(300):
        J, a = int(rng.integers(2, 6)), int(rng.integers(5, 30))
        rates = rng.beta(*rng.choice([0.3, 1.0, 5.0], size=2), size=J)
        n, p_bar = J * a, float(rates.mean())
        dist = poisson_binomial(rates, a)
        bound = np.array([B.avg_pooled_cp(split_count(s, [a] * J)) for s in range(n + 1)])
        assert float(dist[bound > p_bar].sum()) <= 0.05 * (1 + 1e-9), (rates, a)


@pytest.mark.parametrize("n", [200, 450, 2400, 5400])  # 50 or 600 audit examples, 4 or 9 old tasks
def test_the_condition_the_pooled_bound_rests_on(n):
    """For every average rate above 1/n, P(Bin(n, p_bar) >= ceil(n p_bar)) > delta. The tail
    grows with p_bar, so it is enough to check just above each integer mean m >= 1."""
    for m in range(1, n):
        tail = float(binom_pmf(n, m / n)[m + 1 :].sum())
        assert tail > 0.05, (n, m, tail)


def test_pooled_bound_guard_and_equal_sizes():
    assert B.avg_pooled_cp([ones_first(1, 50), ones_first(0, 50)]) == 0.0  # raw bound is below 1/n
    assert clopper_pearson_lb(1, 100, 0.05) > 0.0
    with pytest.raises(ValueError):
        B.avg_pooled_cp([np.ones(10), np.ones(12)])
    with pytest.raises(ValueError):
        B.avg_kl([np.ones(10), np.ones(12)])
    with pytest.raises(ValueError):
        B.avg_bernstein([np.ones(10), np.ones(12)])


@pytest.mark.parametrize("rates,a", POOLED_CASES[:6])
def test_pooled_chernoff_bound_covers_the_task_average_exactly(rates, a):
    J, n = len(rates), len(rates) * a
    dist = poisson_binomial(rates, a)
    bound = np.array([B.avg_kl(split_count(s, [a] * J)) for s in range(n + 1)])
    assert float(dist[bound > np.mean(rates)].sum()) <= 0.05 * (1 + 1e-9)


# --- "hierarchical" per-task floors -----------------------------------------------------
def test_hierarchical_floor_formula_and_family_size():
    T, a = 5, 100
    oc = [ones_first(k, a) for k in (100, 95, 90, 80)]
    d = B.delta_each(T)
    l_avg = B.kl(np.concatenate(oc), d / 2)
    ups = [1.0 - clopper_pearson_lb(a - int(o.sum()), a, (d / 2) / 3) for o in oc]
    want = [max(0.0, 4 * l_avg - (sum(ups) - ups[j])) for j in range(4)]
    assert B.hierarchical_floors(oc, T) == pytest.approx(want)
    assert all(u >= o.mean() for u, o in zip(ups, oc))


def test_hierarchical_floors_need_equal_audit_sizes():
    with pytest.raises(ValueError):
        B.hierarchical_floors([np.ones(1000), ones_first(5, 10)], 5)


def test_hierarchical_floors_cover_by_simulation(monkeypatch):
    """With a large level so that misses can be counted: each floor may fail at most
    delta_each of the time."""
    monkeypatch.setattr(B, "DELTA", 0.6)  # T = 2 gives 3 floors, 0.2 each
    rng = np.random.default_rng(5)
    rates = np.array([0.95, 0.85, 0.6])
    sims, a = 1500, 80
    miss = np.zeros(3)
    for _ in range(sims):
        oc = [(rng.random(a) < r).astype(float) for r in rates]
        miss += np.array(B.hierarchical_floors(oc, 2)) > rates
    assert (miss / sims <= 0.2 + 3 * math.sqrt(0.2 * 0.8 / sims)).all(), miss


# --- the prior-art baseline's floors ----------------------------------------------------
def test_count_floor_is_the_better_of_hoeffding_and_clopper_pearson():
    for k, n in [(0, 100), (50, 100), (99, 100), (1126, 1126), (190, 200)]:
        d = 0.05 / 5
        hoef = max(0.0, k / n - math.sqrt(math.log(1 / d) / (2 * n)))
        assert B.count_floor(k, n, d) == max(clopper_pearson_lb(k, n, d), hoef)
        assert B.count_floor(k, n, d) <= k / n
    assert B.count_floor(0, 0, 0.05) == 0.0


def test_count_avg_floor_covers_exactly_and_handles_unequal_sizes():
    rates, a = (0.99, 0.0, 0.0, 0.0), 30
    dist = poisson_binomial(rates, a)
    bound = np.array([B.count_avg_floor([int(o.sum()) for o in split_count(s, [a] * 4)], [a] * 4) for s in range(4 * a + 1)])
    assert float(dist[bound > np.mean(rates)].sum()) <= 0.05 * (1 + 1e-9)
    ks, ns = [90, 150], [100, 200]
    mean = (0.9 + 0.75) / 2
    want = mean - math.sqrt(math.log(20) / 2 * (1 / (4 * 100) + 1 / (4 * 200)))
    assert B.count_avg_floor(ks, ns) == pytest.approx(want)
    assert B.count_avg_floor([], []) == 0.0


# --- the 1-bit codec -----------------------------------------------------------------------
def test_one_bit_codec_round_trip_and_size():
    rng = np.random.default_rng(0)
    x = rng.integers(0, 256, size=(17, 784)).astype(np.uint8)
    enc = encode_b1(x)
    assert set(np.unique(enc)) <= {0, 255}
    assert np.array_equal(enc == 255, x >= 128)
    packed = pack_b1(enc)
    assert packed.shape == (17, 98) and packed.dtype == np.uint8 and B1_BYTES == 98 + 1
    assert np.array_equal(unpack_b1(packed), enc)
    assert np.array_equal(encode_b1(enc), enc), "reducing twice changes nothing"


# --- the arm ------------------------------------------------------------------------------
@pytest.mark.parametrize("layout", ["split", "permuted"])
def test_u8_configuration_is_the_round_3_arm_bit_for_bit(layout):
    _, tagged, _, n_images = tagged_setup(layout)
    _, out3, arm3 = run_round3.run_cell(tagged, n_images, A_TEST, M_TEST, 0, base_cfg=CFG)
    _, out4, arm4 = run4(tagged, n_images)
    assert out4["acc"] == out3["acc"] and out4["R"] == out3["R"]
    assert out4["units_used_per_task"] == out3["units_used_per_task"]
    assert out4["memory_bytes"] == out3["memory_bytes"]
    assert out4["arm_extra"]["audit_counts"] == out3["arm_extra"]["audit_counts"]
    assert state_equal(arm4.model.state_dict(), arm3.model.state_dict())
    assert np.array_equal(arm4.bx[: arm4.filled], arm3.bx[: arm3.filled])


def test_stored_outcomes_reproduce_the_counts_and_the_round_3_floor():
    _, tagged, _, n_images = tagged_setup("split")
    _, out, _ = run4(tagged, n_images)
    ex = out["arm_extra"]
    for counts, entry in zip(ex["audit_counts"], ex["audit_outcomes"]):
        assert entry["after_task"] == counts["after_task"] and entry["n"] == A_TEST
        for j, k in counts["correct"].items():
            oc = unpack_outcomes(entry["outcomes"][j], entry["n"])
            assert len(oc) == A_TEST and int(oc.sum()) == k
            assert B.task_floor(oc, N_TASKS) == clopper_pearson_lb(k, A_TEST, 0.05 / 6)
    assert ex["bounds_used"] == ex["bounds_declared"] == 6


def test_stored_outcomes_are_checked_when_read():
    ok = np.array([1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0], dtype=bool)
    packed = np.packbits(ok).tobytes().hex()
    assert np.array_equal(unpack_outcomes(packed, 11), ok.astype(np.uint8))
    with pytest.raises(ValueError):
        unpack_outcomes(packed, 20)  # more outcomes asked for than were stored
    with pytest.raises(ValueError):
        unpack_outcomes(packed, 3)
    with pytest.raises(ValueError):
        unpack_outcomes(np.packbits(np.ones(16, dtype=bool)).tobytes().hex(), 11)  # padding bits set
    rec = fake_record([9, 8, 7], 10, [0.9, 0.8, 0.7])
    S.score_run(rec, "cp", "pooled_cp")
    rec["arm_extra"]["audit_outcomes"][-1]["after_task"] = 1  # not the final system
    with pytest.raises(ValueError):
        S.score_run(rec, "cp", "pooled_cp")


def test_reduced_input_twins_are_counted_on_what_the_system_sees():
    """A pool row that differs from a training row only below the 1-bit threshold is a
    different image and a different example, but the same input to the 1-bit system."""
    tasks, indices, n_images = make_tasks("split")
    n_pool = len(tasks[0].y_pool)
    for t in tasks:
        near = t.x_train[:n_pool].astype(np.int64)
        near = np.where(near >= 128, np.minimum(near + 1, 255), np.maximum(near - 1, 0)).astype(np.uint8)
        t.x_pool, t.y_pool = near, t.y_train[:n_pool].copy()
        assert not (t.x_pool == t.x_train[:n_pool]).all()
    tagged = run_round3.tag_tasks(tasks, indices, n_images)
    _, out, _ = run4(tagged, n_images, codec="b1", a=40)
    assert out["audit_examples_with_reduced_input_twin_in_own_training_data"] == 40 * N_TASKS
    assert out["arm_extra"]["disjointness"]["violations"] == 0, "different examples: the assertion is by example id"
    _, clean, _ = run4(tagged_setup("split")[1], n_images, codec="b1", a=40)
    assert clean["audit_examples_with_reduced_input_twin_in_own_training_data"] == 0
    _, raw, _ = run4(tagged, n_images, codec="u8", a=10)
    assert "audit_examples_with_reduced_input_twin_in_own_training_data" not in raw


def test_one_bit_run_stores_reduced_real_pool_rows_and_counts_bytes():
    tasks, tagged, indices, n_images = tagged_setup("split")
    a = 40
    _, out, arm = run4(tagged, n_images, codec="b1", a=a)
    assert set(np.unique(arm.bx[: arm.filled])) <= {0, 255}
    budget = M_TEST * EXAMPLE_BYTES
    assert arm.capacity == (budget - a * N_TASKS * B1_BYTES) // EXAMPLE_BYTES
    used = out["arm_extra"]["bytes"]
    assert used == {"replay": arm.capacity * 785, "audit": a * N_TASKS * 99, "total": arm.capacity * 785 + a * N_TASKS * 99,
                    "budget": budget, "replay_pixel_bytes_held": arm.capacity * 784}
    assert out["memory_bytes"] == used["total"] <= budget
    for t, (stored, ya, ids) in arm.audits.items():
        rows = arm.audit_pool_rows[t]
        assert stored.shape == (a, 98) and stored.dtype == np.uint8
        # the stored rows are the reduction of real held-out pool rows of that task ...
        assert np.array_equal(unpack_b1(stored), encode_b1(tasks[t].x_pool[rows]))
        assert np.array_equal(ya, tasks[t].y_pool[rows])
        # ... which are pool examples and were never trained on
        assert np.array_equal(ids, t * n_images + indices[t][1][rows])
        assert not arm.trained[ids].any() and arm.is_audit[ids].all()
    assert out["arm_extra"]["disjointness"]["violations"] == 0
    assert out["arm_extra"]["audit_examples_total"] == a * N_TASKS


def test_one_bit_audit_stores_more_examples_in_the_bytes_of_fewer_raw_ones():
    _, tagged, _, n_images = tagged_setup("split")
    _, _, raw = run4(tagged, n_images, codec="u8", a=10)
    _, _, bit = run4(tagged, n_images, codec="b1", a=40)
    assert bit.bytes_used()["audit"] < raw.bytes_used()["audit"] and bit.capacity > raw.capacity


def test_packed_rows_hold_98_bytes_per_row_and_return_what_was_written():
    rng = np.random.default_rng(0)
    rows = encode_b1(rng.integers(0, 256, size=(9, 784)).astype(np.uint8))
    buf = PackedRows(9)
    assert buf.data.shape == (9, 98) and buf.nbytes == 9 * 98 and len(buf) == 9
    for i, r in enumerate(rows):  # the learner writes one row at a time
        buf[i] = r
    assert np.array_equal(buf[np.array([3, 3, 0, 8])], rows[[3, 3, 0, 8]])  # reads by index array
    assert np.array_equal(buf[:5], rows[:5]) and np.array_equal(buf[4], rows[4])
    assert buf[:5].dtype == np.uint8
    raw = rng.integers(1, 255, size=784).astype(np.uint8)
    with pytest.raises(ValueError):
        buf[0] = raw  # a raw row does not fit in 1 bit per pixel
    with pytest.raises(ValueError):
        buf[0] = rows[0][:700]


def test_one_bit_replay_slots_cost_99_bytes_and_are_stored_packed():
    _, tagged, _, n_images = tagged_setup("split")
    _, out, arm = run4(tagged, n_images, codec="b1", a=40, replay_bytes=99)
    budget = M_TEST * EXAMPLE_BYTES
    assert arm.capacity == (budget - 40 * N_TASKS * 99) // 99
    assert isinstance(arm.bx, PackedRows) and arm.bx.data.shape == (arm.capacity, 98)
    used = out["arm_extra"]["bytes"]
    assert used["replay"] == arm.capacity * 99 and used["replay_pixel_bytes_held"] == arm.capacity * 98
    assert used["replay_pixel_bytes_held"] + arm.capacity <= used["replay"], "pixels plus one label byte per slot"
    assert out["memory_bytes"] == used["total"] <= budget
    assert set(np.unique(arm.bx[: arm.filled])) <= {0, 255}
    assert out["arm_extra"]["disjointness"]["violations"] == 0 and out["arm_extra"]["disjointness"]["buffer_rows_checked"] > 0


def test_packed_buffer_trains_exactly_like_an_unpacked_buffer_of_the_same_capacity(monkeypatch):
    """Packing changes how rows are held, not what the learner sees."""
    _, tagged, _, n_images = tagged_setup("split")
    _, packed_out, packed = run4(tagged, n_images, codec="b1", a=40, replay_bytes=99)

    class Unpacked(Round4Arm):
        def __init__(self, cfg, rng, ledger):
            super().__init__(cfg, rng, ledger)
            self.bx = np.zeros((self.capacity, 784), dtype=np.uint8)

        def bytes_used(self):  # the plain array holds 784 bytes per row; only the comparison matters here
            return {"replay": 0, "audit": 0, "total": 0, "budget": self.bytes_budget}

    monkeypatch.setattr(run_round4, "Round4Arm", Unpacked)
    _, plain_out, plain = run4(tagged, n_images, codec="b1", a=40, replay_bytes=99)
    assert plain.capacity == packed.capacity and not isinstance(plain.bx, PackedRows)
    assert state_equal(packed.model.state_dict(), plain.model.state_dict())
    assert packed_out["R"] == plain_out["R"]
    assert packed_out["arm_extra"]["audit_counts"] == plain_out["arm_extra"]["audit_counts"]
    assert np.array_equal(packed.bx[: packed.filled], plain.bx[: plain.filled])


def test_a_leak_into_a_packed_buffer_is_still_caught(monkeypatch):
    _, tagged, _, n_images = tagged_setup("split")
    monkeypatch.setattr(run_round4, "Round4Arm", LeakyRound4)
    with pytest.raises(AuditLeakError):
        run4(tagged, n_images, codec="b1", a=40, replay_bytes=99)


def test_the_tested_system_is_the_audited_system():
    """Test accuracy and audit counts both come from integer inference on the reduced input."""
    tasks, tagged, _, n_images = tagged_setup("split")
    _, out, arm = run4(tagged, n_images, codec="b1", a=40)
    q = arm._q()
    for t, task in enumerate(tasks):
        assert np.array_equal(arm.predict(task.x_test), int_predict(q, encode_b1(task.x_test)))
        assert out["R"][-1][t] == float((int_predict(q, encode_b1(task.x_test)) == task.y_test).mean())
        stored, ya, _ = arm.audits[t]
        k = int((int_predict(q, unpack_b1(stored)) == ya).sum())
        assert out["arm_extra"]["audit_counts"][-1]["correct"][str(t)] == k


def test_one_bit_run_differs_from_the_raw_run_only_through_the_reduction():
    """On inputs that are already 0/255 the two codecs are the same learner."""
    tasks, indices, n_images = make_tasks("split")
    for t in tasks:
        for name in ("x_train", "x_pool", "x_test"):
            setattr(t, name, encode_b1(getattr(t, name)))
    tagged = run_round3.tag_tasks(tasks, indices, n_images)
    _, _, raw = run4(tagged, n_images, codec="u8", a=10)
    cfg = dict(CFG, memory=M_TEST, n_tasks=N_TASKS, r4_codec="b1", r4_audit_per_task=10, r3_audit_seed=0,
               r3_n_example_ids=N_TASKS * n_images)
    torch.manual_seed(0)
    bit = Round4Arm(cfg, np.random.default_rng(0), Ledger())
    assert bit.capacity >= raw.capacity  # more room, so compare the reduction itself:
    assert np.array_equal(bit._enc(tasks[0].x_train), raw._enc(tasks[0].x_train))


@pytest.mark.parametrize("codec", ["u8", "b1"])
@pytest.mark.parametrize("layout", ["split", "permuted"])
def test_assertion_fires_when_a_round_4_arm_trains_on_audit_rows(monkeypatch, codec, layout):
    _, tagged, _, n_images = tagged_setup(layout)
    monkeypatch.setattr(run_round4, "Round4Arm", LeakyRound4)
    with pytest.raises(AuditLeakError):
        run4(tagged, n_images, codec=codec, a=A_TEST if codec == "u8" else 40)


def test_infeasible_or_undeclared_configurations_are_refused():
    def make(**kw):
        cfg = dict(CFG, memory=M_TEST, n_tasks=N_TASKS, r4_audit_per_task=10, r3_audit_seed=0, r3_n_example_ids=10)
        cfg.update(kw)
        return Round4Arm(cfg, np.random.default_rng(0), Ledger())

    with pytest.raises(ValueError):
        make(r4_audit_per_task=M_TEST)  # audit sets alone exceed the budget
    with pytest.raises(ValueError):
        make(r4_audit_per_task=0)
    with pytest.raises(ValueError):
        make(r4_codec="jpeg")
    with pytest.raises(ValueError):
        make(r4_codec="u8", r4_replay_bytes=99)  # raw rows cannot be charged at 99 bytes
    with pytest.raises(ValueError):
        make(r4_codec="b1", r4_replay_bytes=50)
    arm = make(r4_codec="b1", r4_audit_per_task=40)
    arm.capacity += 10_000
    with pytest.raises(RuntimeError):
        arm.memory_bytes()


def test_audit_pool_too_small_is_an_error_not_a_smaller_audit_set():
    _, tagged, _, n_images = tagged_setup("split")
    with pytest.raises(ValueError):
        run4(tagged, n_images, codec="b1", a=121, memory=600)  # the toy pools hold 120


# --- the runner ---------------------------------------------------------------------------
def test_seed_guard(tmp_path):
    lock = tmp_path / run_round4.LOCK_FILE
    assert run_round4.check_seeds([0, 1, 2, 3, 4], False, str(lock)) is None
    refused = [([100], False), ([100], True), ([0, 100], True), ([120], True), ([-1], False), ([0], True),
               ([5], False), ([99], False), ([], False)]  # dev is 0-4 and nothing else
    for seeds, heldout in refused:
        with pytest.raises(SystemExit):
            run_round4.check_seeds(seeds, heldout, str(lock))
    # a file that only mentions the phrase, or whose status is something else, is not locked
    for text in ("STATUS: DRAFT\n", "STATUS: DRAFT\nSet this to STATUS: LOCKED when the owner approves.\n",
                 "STATUS: LOCKED-PENDING-OWNER\n", "<!-- STATUS: LOCKED -->\n", "status: locked\n"):
        lock.write_text(text)
        assert not run_round4.is_locked(str(lock))
        with pytest.raises(SystemExit):
            run_round4.check_seeds([100], True, str(lock))
    lock.write_text("# Preregistration\n\nSTATUS: LOCKED\n\nbody\n")
    assert run_round4.is_locked(str(lock))
    with pytest.raises(SystemExit):
        run_round4.check_seeds([100], False, str(lock))  # the flag is still needed
    with pytest.raises(SystemExit):
        run_round4.check_seeds([4, 100], True, str(lock))  # never a mix
    assert run_round4.check_seeds(list(range(100, 120)), True, str(lock)) == run_round4.file_sha256(str(lock))


def test_the_existing_template_does_not_count_as_a_lock():
    template = os.path.join(os.path.dirname(run_round4.__file__), "PREREG_S1_TEMPLATE.md")
    assert os.path.exists(template) and not run_round4.is_locked(template)


# The owner had the preregistration locked on 2026-12-09 (LOG.md, note N21). The lock file's
# SHA-256 is typed here on purpose: a lock file that changes after the lock must fail a test,
# and not only the scoring.
LOCK_SHA256 = "17440fad48547832ce739e6856f55ead44e14a8d1dad8fb76a4a655ce299093d"
REAL_LOCK = os.path.join(os.path.dirname(run_round4.__file__), run_round4.LOCK_FILE)


def test_round_4_ships_the_lock_file_and_it_is_the_one_that_was_locked():
    """Until the lock this test said that round 4 ships no lock file."""
    assert os.path.exists(REAL_LOCK) and run_round4.is_locked(REAL_LOCK)
    assert run_round4.file_sha256(REAL_LOCK) == LOCK_SHA256, "the lock file changed after it was locked"
    assert open(REAL_LOCK).read().splitlines().count("STATUS: LOCKED") == 1


def _patch_runner(monkeypatch, tmp_path, *extra, layout="split"):
    tasks, indices, n_images = make_tasks(layout)
    monkeypatch.setattr(data, "load_benchmark", lambda name, root: tasks)
    monkeypatch.setattr(run_round3, "source_indices", lambda b, r, t: (indices, n_images))
    monkeypatch.setattr(run_dev, "DEFAULT_CFG", CFG)
    monkeypatch.setattr(run_dev, "git_rev", lambda: "test")
    monkeypatch.setattr(sys, "argv", ["run_round4.py", "--benchmark", "split", "--out", str(tmp_path), "--threads", "1", *extra])


def test_runner_refuses_held_out_seeds_without_the_flag(monkeypatch, tmp_path):
    _patch_runner(monkeypatch, tmp_path, "--audit", "10", "--seeds", "100")
    with pytest.raises(SystemExit) as stop:
        run_round4.main()
    assert "Held-out" in str(stop.value.code)
    assert not any(tmp_path.iterdir())


def test_runner_writes_a_complete_record(monkeypatch, tmp_path):
    _patch_runner(monkeypatch, tmp_path, "--codec", "b1", "--audit", "40", "--seeds", "0")
    run_round4.main()
    rec = json.load(open(tmp_path / "runs" / "b1_a40_r785" / "split" / "s0.json"))
    for key in ("acc", "R", "wall_seconds", "over_budget", "code_sha256", "declaration_sha256", "acc_float",
                "memory_bytes", "audit_examples_whose_image_was_trained_in_another_task",
                "audit_examples_with_pixel_twin_in_own_training_data",
                "audit_examples_with_reduced_input_twin_in_own_training_data"):
        assert key in rec, key
    assert rec["what"] == "runs/b1_a40_r785" and rec["memory"] == 2000 and rec["heldout"] is False
    assert rec["prereg_sha256"] is None and rec["declaration_sha256"] is not None
    assert rec["arm_extra"]["codec"] == "b1" and rec["arm_extra"]["disjointness"]["violations"] == 0
    assert rec["memory_bytes"] <= 2000 * 785
    score = S.score_run(rec, "cp", "pooled_cp")
    assert 0.0 <= score["F1"] <= 1.0 and 0.0 <= score["F2"] <= 1.0
    assert not (tmp_path / run_round4.STOP_MARKER).exists()


def test_runner_round_3_baseline_path_is_the_round_3_arm(monkeypatch, tmp_path):
    _patch_runner(monkeypatch, tmp_path, "--baseline", "r3", "--audit", "10", "--seeds", "0")
    run_round4.main()
    rec = json.load(open(tmp_path / "baseline_r3" / "a10" / "split" / "s0.json"))
    _, tagged, _, n_images = tagged_setup("split")
    _, want, _ = run_round3.run_cell(tagged, n_images, 10, 2000, 0, base_cfg=CFG)
    assert rec["acc"] == want["acc"] and rec["floors"] == json.loads(json.dumps(want["floors"]))


def test_runner_stops_and_marks_when_the_assertion_fires(monkeypatch, tmp_path):
    _patch_runner(monkeypatch, tmp_path, "--audit", "10", "--seeds", "0", "1")
    monkeypatch.setattr(run_round4, "Round4Arm", LeakyRound4)
    with pytest.raises(SystemExit) as stop:
        run_round4.main()
    assert stop.value.code == 3
    text = open(tmp_path / "runs" / "u8_a10_r785" / "split" / "s0.json").read()
    rec = json.loads(text)
    assert "disjointness_violation" in rec and "acc" not in rec
    assert os.path.expanduser("~") not in text, "no machine-local path in a committed record"
    assert (tmp_path / run_round4.STOP_MARKER).exists()
    assert not (tmp_path / "runs" / "u8_a10_r785" / "split" / "s1.json").exists(), "nothing runs after a violation"
    monkeypatch.setattr(run_round4, "Round4Arm", Round4Arm)
    with pytest.raises(SystemExit) as again:
        run_round4.main()
    assert "stopped" in str(again.value.code)


def test_held_out_results_go_to_their_own_folder_and_are_never_rerun(monkeypatch, tmp_path):
    """The guard itself is replaced here (no lock file is created anywhere); what is tested is
    what happens after the guard has let a held-out run through."""
    _patch_runner(monkeypatch, tmp_path, "--audit", "10", "--seeds", "100", "--heldout")
    monkeypatch.setattr(run_round4, "check_seeds", lambda seeds, heldout, path: "locked-hash")
    run_round4.main()
    path = tmp_path / "heldout" / "runs" / "u8_a10_r785" / "split" / "s100.json"
    rec = json.load(open(path))
    assert rec["heldout"] is True and rec["prereg_sha256"] == "locked-hash" and rec["seed"] == 100
    before = open(path).read()
    with pytest.raises(SystemExit) as stop:
        run_round4.main()
    assert "never rerun" in str(stop.value.code) and open(path).read() == before


# --- the prior-art baseline through the runner ------------------------------------------
def test_lid_names_match_the_declared_configurations():
    names = [run_round4.lid_name(m, acc, False) for m in (0, 2000) for acc in (0.65, 0.80, 0.90)]
    assert names == S.LID_CONFIGS
    assert run_round4.lid_name(0, 0.65, True) == S.LID_EXTRA[0]


@pytest.mark.parametrize("lid_memory", [0, 60])
def test_lid_runs_through_the_runner_and_is_scored(lid_memory):
    tasks = toy_tasks(3)
    cfg, out = run_round4.run_lid(tasks, "split", lid_memory, 0.65, False, 0, base_cfg=LID_CFG)
    assert cfg["lid_max_calls"] == 7 and cfg["lid_cert_n"] == 200
    rec = json.loads(json.dumps(out))
    score = S.score_lid(rec)
    ex = rec["arm_extra"]
    assert ex["floors_declared"] == (6 if lid_memory else 3)
    per = {int(k): v for c in ex["certificates"] for k, v in c["tasks"].items()} if not lid_memory else \
        {int(k): v for k, v in ex["certificates"][-1]["tasks"].items()}
    want = [B.count_floor(per[j]["certified"], per[j]["n"], 0.05 / ex["floors_declared"]) for j in (0, 1)]
    assert score["floors"] == want and score["F1"] == pytest.approx(np.mean(want))
    assert 0.0 <= score["F2"] <= np.mean([per[j]["certified"] / per[j]["n"] for j in (0, 1)]) + 1e-12
    assert score["units_over_budget"] > 1.0, "the box search is charged on top of the task budget"


def test_lid_literal_setting_stops_at_the_papers_200_iterations():
    tasks = toy_tasks(2)
    cfg, _ = run_round4.run_lid(tasks, "permuted", 0, 0.65, True, 0, base_cfg=LID_CFG)
    assert cfg["lid_max_iters"] == cfg["lid_iters"] and cfg["lid_max_calls"] == 3


# --- scoring ---------------------------------------------------------------------------------
def fake_record(counts, a, test_acc, wall=1.0):
    """A final-system record with the given correct counts per task (T = len(counts))."""
    T = len(counts)
    packed = {str(j): np.packbits(ones_first(k, a).astype(bool)).tobytes().hex() for j, k in enumerate(counts)}
    R = [[None] * T for _ in range(T - 1)] + [list(test_acc)]
    return {"R": R, "acc": float(np.mean(test_acc)), "wall_seconds": wall,
            "arm_extra": {"audit_outcomes": [{"after_task": T - 1, "n": a, "outcomes": packed}]}}


def test_scoring_keeps_the_two_claims_apart():
    a, counts, test = 100, [95, 90, 80, 99], [0.94, 0.91, 0.5, 0.99]
    rec = fake_record(counts, a, test)
    sc = S.score_run(rec, "cp", "pooled_cp")
    floors = [clopper_pearson_lb(k, a, 0.05 / 10) for k in counts[:3]]  # old tasks only, 10 floors in the family
    assert sc["floors"] == floors and sc["F1"] == pytest.approx(np.mean(floors))
    assert sc["F2"] == clopper_pearson_lb(95 + 90 + 80, 300, 0.05)
    assert sc["F2"] > sc["F1"], "claim 2 is a weaker statement and gives a higher number"
    assert sc["test_old"] == pytest.approx(np.mean(test[:3])) and sc["wall"] == 1.0
    assert sc["floors_above_test"] == 1  # task 2: floor above its test accuracy of 0.5
    hier = S.score_run(rec, "hier", "kl")
    assert hier["floors"] == B.hierarchical_floors([ones_first(k, a) for k in counts[:3]], 4)
    for b1 in B.BOUNDS:
        for b2 in B.AVG_BOUNDS:
            S.score_run(rec, b1, b2)


def test_rule_needs_three_points_over_both_baselines_on_both_benchmarks():
    base_a = {"split": {"F1": 0.80}, "permuted": {"F1": 0.80}}
    base_b = {"split": {"F1": 0.20, "complete": True}, "permuted": {"F1": 0.82, "complete": True}}
    ok = S.rule({"split": {"F1": 0.8301}, "permuted": {"F1": 0.8501}}, base_a, base_b, "F1")
    assert ok["met"] is True and ok["worst_margin"] == pytest.approx(3.01)
    assert ok["margins"]["permuted"] == {"over_a": pytest.approx(5.01), "over_b": pytest.approx(3.01)}
    near = S.rule({"split": {"F1": 0.83}, "permuted": {"F1": 0.8499}}, base_a, base_b, "F1")
    assert near["met"] is False, "2.99 points is not 3"
    one = S.rule({"split": {"F1": 0.99}, "permuted": {"F1": 0.84}}, base_a, base_b, "F1")
    assert one["met"] is False, "both benchmarks, not the average"
    assert S.rule({"split": {"F1": 0.99}}, base_a, base_b, "F1")["met"] is None
    assert S.rule({"split": {"F1": 0.9}, "permuted": {"F1": 0.9}}, base_a, {"split": {}, "permuted": {}}, "F1")["met"] is None
    partial = {"split": {"F1": 0.20, "complete": True}, "permuted": {"F1": 0.10, "complete": False}}
    assert S.rule({"split": {"F1": 0.9}, "permuted": {"F1": 0.9}}, base_a, partial, "F1")["met"] is None, \
        "no verdict against a baseline with a missing or failed configuration"


def test_a_failed_lid_configuration_leaves_the_baseline_incomplete(tmp_path):
    for name in S.LID_CONFIGS:
        for b in S.BENCHMARKS:
            d = tmp_path / "baseline_lid" / name / b
            d.mkdir(parents=True)
            for seed in S.SEEDS:
                T = 3
                rec = {"seed": seed, "R": [[0.0] * T] * (T - 1) + [[0.9, 0.5, 0.5]], "acc": 0.6, "wall_seconds": 1.0,
                       "units_used_per_task": [2] * T, "budget_units_per_task": [1] * T, "memory_bytes": 10,
                       "arm_extra": {"algorithm": 1, "floors_declared": T,
                                     "certificates": [{"after_task": t, "tasks": {str(t): {"certified": 90, "n": 100}}} for t in range(T)]}}
                (d / f"s{seed}.json").write_text(json.dumps(rec))
    full = S.baseline_b(str(tmp_path))
    assert full["split"]["complete"] and full["split"]["failed"] == [] and "F1" in full["split"]
    bad = tmp_path / "baseline_lid" / S.LID_CONFIGS[2] / "split" / "s3.json"
    bad.write_text(json.dumps({"seed": 3, "error": "boom"}))
    broken = S.baseline_b(str(tmp_path))
    assert not broken["split"]["complete"] and broken["split"]["failed"] == [S.LID_CONFIGS[2]]
    assert "F1" not in broken["split"], "no baseline value from five of six configurations"
    base_a = {b: {"F1": 0.5} for b in S.BENCHMARKS}
    assert S.rule({b: {"F1": 0.99} for b in S.BENCHMARKS}, base_a, broken, "F1")["met"] is None


def test_baseline_a_recomputed_from_committed_round_3_files_matches_the_declaration():
    root3 = os.path.join(os.path.dirname(S.__file__), "results", "round3")
    A = S.baseline_a(root3)
    for (claim, b), (value, audit) in S.DECLARED_A.items():
        key = "F1" if claim == 1 else "F2"
        assert round(100 * A[b][key], 2) == value, (claim, b, A[b][key])
        assert A[b]["best"][claim] == audit
    # round 3's own floors are the Clopper-Pearson floors of claim 1
    rec = json.load(open(os.path.join(root3, "split", "a200_M2000_s0.json")))
    fin = rec["floors"][-1]["tasks"]
    assert fin["0"]["floor"] == clopper_pearson_lb(fin["0"]["correct"], 200, 0.05 / 15)


def test_summary_runs_on_an_empty_round_4_folder(tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(sys, "argv", ["summarize_round4.py", "--root4", str(tmp_path), "--json", str(tmp_path / "s.json")])
    S.main()
    text = capsys.readouterr().out
    assert "MISMATCH" not in text and "not run" in text
    facts = json.load(open(tmp_path / "s.json"))
    assert facts["baseline_b"]["split"]["complete"] is False


# --- held-out scoring (no held-out seed is run here; synthetic records only) ---------------
# Rewritten on 2026-12-08 for addendum 1 to the declaration (LOG.md, note N9). The held-out
# protocol now has three benchmarks, the control, the addendum's hash in every record, and
# baseline (b) only if its reproduction check passed. What is checked is what round 4
# checked: both rules, the validity check, a miss as a miss, no verdict for an incomplete or
# foreign record.
# Changed again on 2026-12-09 (LOG.md, note N17): the owner preregisters claim 1 only, the two
# MNIST benchmarks decide and Split CIFAR-10 is secondary. The scoring now scores the claims
# in PREREGISTERED_CLAIMS. Tests that check the machinery for both claims ask for both with
# the `both_claims` fixture; the tests of what is preregistered are at the end of the file.
TEST_A = {1: {"split": 200, "permuted": 100, "split_cifar10": 100},
          2: {"split": 50, "permuted": 50, "split_cifar10": 50}}


@pytest.fixture
def both_claims(monkeypatch):
    monkeypatch.setattr(S, "PREREGISTERED_CLAIMS", (1, 2))


@pytest.fixture
def held_a(monkeypatch, tmp_path_factory):
    """Audit sizes of baseline (a) for the synthetic folders, whatever the dev runs chose, and
    a lock file made up for the test (the real one is never edited or removed here)."""
    monkeypatch.setattr(S, "HELDOUT_A", TEST_A)
    lock = tmp_path_factory.mktemp("lock") / "PREREG_R4.md"
    lock.write_text("# a lock file made up for a test\n\nSTATUS: LOCKED\n")
    monkeypatch.setattr(S, "LOCK_PATH", str(lock))


def _r3_record(counts, a, test_acc, T_floors):
    fin = {str(j): {"correct": k, "n": a, "floor": clopper_pearson_lb(k, a, 0.05 / T_floors), "test_acc": test_acc[j]}
           for j, k in enumerate(counts)}
    T = len(counts)
    return {"R": [[None] * T for _ in range(T - 1)] + [list(test_acc)], "acc": float(np.mean(test_acc)),
            "wall_seconds": 2.0, "floors": [{"after_task": T - 1, "tasks": fin}]}


def _lid_record(k, n, T=3):
    return {"R": [[0.0] * T] * (T - 1) + [[0.9, 0.2, 0.2]], "acc": 0.4, "wall_seconds": 3.0,
            "units_used_per_task": [2] * T, "budget_units_per_task": [1] * T, "memory_bytes": 10,
            "arm_extra": {"algorithm": 1, "floors_declared": T,
                          "certificates": [{"after_task": t, "tasks": {str(t): {"certified": k if t == 0 else 0, "n": n}}} for t in range(T)]}}


def _write_heldout(root, frozen_counts, frozen_test, bad_seeds=(), with_b=False, bad_on=None):
    """A complete synthetic held-out folder with T = 3 tasks on all three benchmarks."""
    frozen = dict(S.FROZEN)
    for b in S.ALL_BENCHMARKS:
        for seed in S.HELDOUT_SEEDS:
            def put(what, rec):
                d = root / what / b
                d.mkdir(parents=True, exist_ok=True)
                (d / f"s{seed}.json").write_text(json.dumps(dict(
                    rec, seed=seed, heldout=True, benchmark=b, what=what, over_budget=False,
                    code_sha256=S.FROZEN_CODE_SHA256, declaration_sha256=S.DECLARATION_SHA256,
                    addendum_sha256=S.ADDENDUM_SHA256, prereg_sha256=S.lock_hash(S.LOCK_PATH))))

            bad = seed in bad_seeds and (bad_on is None or b in bad_on)
            test = [0.0, 0.0, 0.9] if bad else frozen_test
            put(f"runs/{S.frozen_run(frozen, b)}", dict(fake_record(frozen_counts, 600, test), acc_float=float(np.mean(test))))
            for claim in S.PREREGISTERED_CLAIMS:
                a = S.HELDOUT_A[claim][b]
                if b in S.BENCHMARKS:
                    put(f"baseline_r3/a{a}", _r3_record([int(0.8 * a)] * 3, a, [0.85, 0.85, 0.85], 6))
                else:  # on CIFAR baseline (a) is the round-3 recipe through the round-4 arm
                    put("runs/" + S.CIFAR_A_RUN.format(a=a), fake_record([int(0.8 * a)] * 3, a, [0.85, 0.85, 0.85]))
            put(f"control/{S.CONTROL_RUN[b]}", {"R": [[None] * 3] * 2 + [[0.98, 0.97, 0.99]], "acc": 0.98, "wall_seconds": 1.5})
            if with_b and b in S.HELDOUT_LID:
                for name in S.HELDOUT_LID[b]:
                    put(f"baseline_lid/{name}", _lid_record(180, 200))
    return frozen


def test_heldout_scoring_applies_both_rules_and_the_validity_check(tmp_path, held_a, both_claims):
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert h["complete"] and h["missing"] == [] and h["baseline_b_used"] is False
    assert set(h["benchmarks"]) == {"split", "permuted", "split_cifar10"}
    for b in S.ALL_BENCHMARKS:
        res = h["benchmarks"][b]
        assert res["frozen"]["F1"] == pytest.approx(np.mean([clopper_pearson_lb(k, 600, 0.05 / 6) for k in (570, 560)]))
        assert res["frozen"]["F2"] == pytest.approx(clopper_pearson_lb(1130, 1200, 0.05))
        assert res["a_claim1"]["audit_per_task"] == TEST_A[1][b] and res["a_claim2"]["audit_per_task"] == TEST_A[2][b]
        assert "b" not in res and "b_configs" not in res, "an unreproduced baseline takes no part"
        assert res["control"]["acc"] == pytest.approx(0.98) and res["control"]["test_old"] == pytest.approx(0.975)
        assert set(h["rule1"]["margins"][b]) == {"over_a"}
        assert h["cost"][b]["acc"] == pytest.approx(100 * (0.98 - np.mean([0.97, 0.96, 0.99])))
        assert h["cost"][b]["test_old"] == pytest.approx(100 * (0.975 - 0.965))
    assert h["rule1"]["holds"] and h["rule1"]["valid"] and h["rule1"]["margin_met"]
    assert h["rule2"]["holds"]
    assert h["rule1"]["bad_runs"] == {"split": 0, "permuted": 0, "split_cifar10": 0}
    assert h["rule1"]["per_benchmark"]["split_cifar10"]["holds"] and "all_three" not in h["rule1"]


def test_heldout_scoring_uses_baseline_b_only_when_it_was_reproduced(tmp_path, held_a):
    frozen = _write_heldout(tmp_path / "with", [570, 560, 590], [0.97, 0.96, 0.99], with_b=True)
    h = S.heldout_scores(str(tmp_path / "with"), frozen, use_b=True)
    assert h["complete"] and h["baseline_b_used"] is True
    for b in S.BENCHMARKS:
        assert set(h["benchmarks"][b]["b_configs"]) == set(S.HELDOUT_LID[b])
        assert set(h["rule1"]["margins"][b]) == {"over_a", "over_b"}
    assert set(h["rule1"]["margins"]["split_cifar10"]) == {"over_a"}, "baseline (b) is not run on CIFAR in this protocol"
    # without its files: complete when it takes no part, incomplete when it does
    frozen = _write_heldout(tmp_path / "without", [570, 560, 590], [0.97, 0.96, 0.99])
    assert S.heldout_scores(str(tmp_path / "without"), frozen, use_b=False)["complete"]
    missing = S.heldout_scores(str(tmp_path / "without"), frozen, use_b=True)
    assert not missing["complete"] and missing["rule1"] is None
    # the default follows the recorded result of the reproduction check
    assert S.heldout_scores(str(tmp_path / "without"), frozen)["baseline_b_used"] is (S.BASELINE_B_REPRODUCED is True)
    assert S.heldout_scores(str(tmp_path / "without"), frozen)["complete"] is (S.BASELINE_B_REPRODUCED is False)


def test_heldout_validity_check_fails_the_claim_at_four_bad_runs_of_twenty(tmp_path, held_a, both_claims):
    three = _write_heldout(tmp_path / "three", [570, 560, 590], [0.97, 0.96, 0.99], bad_seeds=(100, 101, 102))
    h3 = S.heldout_scores(str(tmp_path / "three"), three, use_b=False)
    assert h3["rule1"]["bad_runs"]["split"] == 3 and h3["rule1"]["valid"] and h3["rule1"]["holds"]
    four = _write_heldout(tmp_path / "four", [570, 560, 590], [0.97, 0.96, 0.99], bad_seeds=(100, 101, 102, 103))
    h4 = S.heldout_scores(str(tmp_path / "four"), four, use_b=False)
    assert h4["rule1"]["bad_runs"]["split"] == 4 and not h4["rule1"]["valid"]
    assert h4["rule1"]["margin_met"] and not h4["rule1"]["holds"], "a margin does not rescue a failed certificate"
    assert not h4["rule2"]["valid"] and not h4["rule2"]["holds"]


def test_heldout_cifar_is_secondary_and_decides_nothing(tmp_path, held_a):
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99], bad_seeds=(100, 101, 102, 103),
                            bad_on=("split_cifar10",))
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    r = h["rule1"]
    assert r["holds"], "Split-MNIST and Permuted-MNIST decide the claim"
    assert r["bad_runs"]["split_cifar10"] == 4 and not r["per_benchmark"]["split_cifar10"]["holds"]
    assert r["per_benchmark"]["split"]["holds"] and r["per_benchmark"]["permuted"]["holds"]
    # and the other way round: a miss on a deciding benchmark is not rescued by CIFAR
    miss = _write_heldout(tmp_path / "miss", [570, 560, 590], [0.97, 0.96, 0.99], bad_seeds=(100, 101, 102, 103), bad_on=("permuted",))
    r = S.heldout_scores(str(tmp_path / "miss"), miss, use_b=False)["rule1"]
    assert not r["holds"] and r["per_benchmark"]["split_cifar10"]["holds"]


def test_heldout_scoring_reports_a_miss_as_a_miss(tmp_path, held_a):
    frozen = _write_heldout(tmp_path, [450, 440, 590], [0.9, 0.9, 0.99], with_b=True)  # floors below baseline (a)'s
    h = S.heldout_scores(str(tmp_path), frozen, use_b=True)
    assert h["complete"] and not h["rule1"]["margin_met"] and not h["rule1"]["holds"] and h["rule1"]["valid"]
    assert h["rule1"]["margins"]["split"]["over_a"] < 3.0 < h["rule1"]["margins"]["split"]["over_b"]
    alone = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert not alone["rule1"]["holds"] and not alone["rule1"]["per_benchmark"]["split_cifar10"]["holds"]


def test_heldout_scoring_gives_no_verdict_when_a_run_is_missing_or_failed(tmp_path, held_a):
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99], with_b=True)
    (tmp_path / "runs" / frozen["run"] / "split" / "s119.json").unlink()
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert not h["complete"] and h["rule1"] is None and h["rule2"] is None
    assert h["missing"] == [f"runs/{frozen['run']}/split"]
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99], with_b=True)
    bad = tmp_path / "baseline_lid" / S.HELDOUT_LID["permuted"][0] / "permuted" / "s105.json"
    bad.write_text(json.dumps({"seed": 105, "error": "boom"}))
    assert S.heldout_scores(str(tmp_path), frozen, use_b=True)["rule1"] is None
    # a missing or failed run on Split CIFAR-10, or of the control, also leaves no verdict
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    bad = tmp_path / "control" / S.CONTROL_RUN["split_cifar10"] / "split_cifar10" / "s105.json"
    bad.write_text(json.dumps({"seed": 105, "error": "boom"}))
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert h["rule1"] is None and h["missing"] == [f"control/{S.CONTROL_RUN['split_cifar10']}/split_cifar10"]
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    (tmp_path / "runs" / frozen["run_cifar"] / "split_cifar10" / "s100.json").unlink()
    assert S.heldout_scores(str(tmp_path), frozen, use_b=False)["rule1"] is None


def test_heldout_scoring_gives_no_verdict_without_a_dev_best_audit_size(tmp_path, monkeypatch, held_a):
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    assert S.heldout_scores(str(tmp_path), frozen, use_b=False)["rule1"]["holds"]
    unset = {1: dict(TEST_A[1], split_cifar10=None), 2: TEST_A[2]}
    monkeypatch.setattr(S, "HELDOUT_A", unset)
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert not h["complete"] and h["rule1"] is None
    assert any("no dev-best audit size" in line for line in h["provenance"])


def test_heldout_baselines_are_the_dev_best_settings():
    root = os.path.join(os.path.dirname(S.__file__), "results")
    A = S.baseline_a(os.path.join(root, "round3"))
    cifar = S.baseline_a_cifar(os.path.join(root, "round4"))
    for claim in (1, 2):
        for b in S.BENCHMARKS:
            assert S.HELDOUT_A[claim][b] == A[b]["best"][claim]
        # on Split CIFAR-10 the dev-best size exists once its three audit sizes have been run
        assert S.HELDOUT_A[claim]["split_cifar10"] == (None if cifar is None else cifar["best"][claim])
    for b in S.BENCHMARKS:
        assert S.HELDOUT_LID[b][0] in S.LID_CONFIGS and S.HELDOUT_LID[b][1] in S.LID_EXTRA


def test_the_frozen_variant_is_attempt_6_the_charged_one():
    assert S.FROZEN == {"run": "b1_a600_r99_charged", "run_cifar": "b1_a600_r385_charged", "bound1": "cp", "bound2": "pooled_cp"}
    last = S.ATTEMPTS[-1]
    assert last["id"] == 6 and {k: last[k] for k in ("run", "bound1", "bound2")} == {k: S.FROZEN[k] for k in ("run", "bound1", "bound2")}
    assert [a["id"] for a in S.ATTEMPTS] == [1, 2, 3, 4, 5, 6], "no attempt was removed"
    assert S.VARIANT_RUN == {"split": S.FROZEN["run"], "permuted": S.FROZEN["run"], "split_cifar10": S.FROZEN["run_cifar"]}


def test_attempt_5_still_scores_as_it_did():
    """The uncharged variant's dev record is kept: rule 1 met against both baselines, rule 2 not."""
    root = os.path.join(os.path.dirname(S.__file__), "results")
    A, Bb = S.baseline_a(os.path.join(root, "round3")), S.baseline_b(os.path.join(root, "round4"))
    att5 = S.ATTEMPTS[4]
    assert att5["id"] == 5 and att5["run"] == "b1_a600_r99"
    sc = S.score_attempt(att5, os.path.join(root, "round4"))
    r1, r2 = S.rule(sc, A, Bb, "F1"), S.rule(sc, A, Bb, "F2")
    assert r1["met"] is True and r1["met_a"] is True and r1["worst_margin"] >= 3.0
    assert r2["met"] is False and r2["met_a"] is False, "claim 2 is reported as not met; it is never folded into claim 1"
    assert sc["split"]["bytes"]["total"] <= 1_570_000 and sc["permuted"]["bytes"]["total"] <= 1_570_000


def test_the_heldout_command_line_refuses_to_score_an_empty_folder(tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(sys, "argv", ["summarize_round4.py", "--heldout", "--root4", str(tmp_path)])
    S.main()
    assert "Incomplete: no verdict" in capsys.readouterr().out


def _edit(path, **changes):
    rec = json.load(open(path))
    rec.update(changes)
    path.write_text(json.dumps(rec))


@pytest.mark.parametrize("changes, said", [
    ({"code_sha256": "0" * 64}, "code hash is not the frozen one"),
    ({"declaration_sha256": "0" * 64}, "declaration hash differs"),
    ({"addendum_sha256": "0" * 64}, "addendum hash differs"),
    ({"addendum_sha256": None}, "addendum hash differs"),
    ({"heldout": False}, "not marked as a held-out run"),
    ({"prereg_sha256": None}, "no lock-file hash"),
    ({"seed": 3}, "the record's seed is not the file's"),
    ({"prereg_sha256": "0" * 64}, "lock-file hash is not that of the lock file as it is now"),
    ({"benchmark": "permuted"}, "the record is of another benchmark"),
    ({"what": "baseline_r3/a999"}, "the record is of another run configuration"),
    ({"over_budget": True}, "the run is over a budget"),
    ({"over_budget": None}, "the run is over a budget"),
])
def test_heldout_scoring_gives_no_verdict_for_a_record_of_other_code_or_another_lock(tmp_path, changes, said, capsys, held_a):
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    assert S.heldout_scores(str(tmp_path), frozen, use_b=False)["rule1"]["holds"]
    _edit(tmp_path / "baseline_r3" / f"a{S.HELDOUT_A[1]['split']}" / "split" / "s107.json", **changes)
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert not h["complete"] and h["rule1"] is None and h["rule2"] is None
    assert any(said in line for line in h["provenance"])
    S.print_heldout(h, frozen)
    text = capsys.readouterr().out
    assert "no verdict" in text and said in text and "holds on held-out" not in text


def test_heldout_scoring_checks_the_records_against_the_lock_file_itself(tmp_path, held_a):
    """Records that agree with each other are not enough: the lock file is read."""
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    assert S.heldout_scores(str(tmp_path), frozen, use_b=False)["rule1"]["holds"]
    lock = S.LOCK_PATH
    # this test edits and removes its lock file: the made-up one of the fixture, never the real one
    assert os.path.dirname(os.path.realpath(lock)) != os.path.dirname(os.path.realpath(REAL_LOCK))
    original = open(lock).read()
    # the lock file is edited after the runs and still says it is locked
    open(lock, "w").write(original + "\nOne more sentence, added after the held-out run.\n")
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert h["rule1"] is None and any("not that of the lock file as it is now" in line for line in h["provenance"])
    # the lock file no longer says it is locked, or is gone
    open(lock, "w").write(original.replace("STATUS: LOCKED", "STATUS: DRAFT"))
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert h["rule1"] is None and any("no locked preregistration file" in line for line in h["provenance"])
    os.remove(lock)
    assert S.heldout_scores(str(tmp_path), frozen, use_b=False)["rule1"] is None
    # another lock file can be named, and the unchanged one gives the verdict back
    other = tmp_path / "PREREG_R4.md"
    other.write_text(original)
    assert S.heldout_scores(str(tmp_path), frozen, use_b=False, lock_path=str(other))["rule1"]["holds"]
    assert S.lock_hash(str(other)) == run_round4.file_sha256(str(other)), "the scoring and the runner hash the lock the same way"
    assert run_round4.LOCK_FILE == os.path.basename(S.LOCK_PATH)
    # until the lock this line said that no real lock file exists; now it says that the real one is untouched
    assert run_round4.file_sha256(REAL_LOCK) == LOCK_SHA256


def test_heldout_scoring_refuses_records_that_sit_in_another_runs_folder(tmp_path, held_a, both_claims):
    """The baseline's files at one audit size, copied into the folder of another size."""
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    src = tmp_path / "runs" / S.CIFAR_A_RUN.format(a=TEST_A[2]["split_cifar10"]) / "split_cifar10"
    dst = tmp_path / "runs" / S.CIFAR_A_RUN.format(a=TEST_A[1]["split_cifar10"]) / "split_cifar10"
    assert src != dst
    for seed in S.HELDOUT_SEEDS:
        (dst / f"s{seed}.json").write_text((src / f"s{seed}.json").read_text())
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert not h["complete"] and h["rule1"] is None
    assert sum("another run configuration" in line for line in h["provenance"]) == len(S.HELDOUT_SEEDS)


def test_heldout_scoring_gives_no_verdict_while_the_reproduction_check_has_no_result(tmp_path, monkeypatch, held_a):
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    monkeypatch.setattr(S, "BASELINE_B_REPRODUCED", None)
    h = S.heldout_scores(str(tmp_path), frozen)
    assert not h["complete"] and h["rule1"] is None and h["rule2"] is None
    assert any("reproduction check of baseline (b) has no recorded result" in line for line in h["provenance"])
    monkeypatch.setattr(S, "BASELINE_B_REPRODUCED", False)
    assert S.heldout_scores(str(tmp_path), frozen)["rule1"]["holds"]


def test_the_pinned_hashes_are_those_of_the_frozen_code_the_declaration_and_the_addendum():
    here = os.path.dirname(S.__file__)
    root4 = os.path.join(here, "results", "round4")
    assert S.FROZEN_CODE_SHA256 == run_round4.code_sha256(), "the system's code changed after the freeze"
    assert S.DECLARATION_SHA256 == run_round4.file_sha256(os.path.join(root4, "DECLARATION.md"))
    assert S.ADDENDUM_SHA256 == run_round4.file_sha256(os.path.join(root4, run_round4.ADDENDUM))
    # every dev run of the addendum, and its timing rerun, is that code under that addendum
    folders = []
    for b in S.ALL_BENCHMARKS:
        folders += [os.path.join("runs", S.VARIANT_RUN[b], b), os.path.join("control", S.CONTROL_RUN[b], b)]
    folders += [os.path.join("runs", S.CIFAR_A_RUN.format(a=a), "split_cifar10") for a in S.CIFAR_A_SIZES]
    # the timing reruns of baseline (a) on the two MNIST benchmarks
    for b in S.BENCHMARKS:
        folders += [os.path.join("timing_addendum", "baseline_r3", f"a{a}", b) for a in {S.HELDOUT_A[1][b], S.HELDOUT_A[2][b]}]
    n = 0
    for folder in folders:
        for rec in S.load_dir(os.path.join(root4, folder)) or []:
            assert rec["code_sha256"] == S.FROZEN_CODE_SHA256 and rec["heldout"] is False
            assert rec["addendum_sha256"] == S.ADDENDUM_SHA256 and rec["seed"] in S.SEEDS
            n += 1
    assert n in (0, 5 * len(folders)), "some runs of the addendum are missing"


def test_the_heldout_table_shows_the_baselines_own_validity_counts(tmp_path, capsys, held_a, both_claims):
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    S.print_heldout(S.heldout_scores(str(tmp_path), frozen, use_b=False), frozen)
    text = capsys.readouterr().out
    assert "Runs with a floor above test accuracy, of 20" in text
    assert "no claim of beating it is made" in text and "over baseline (b)" not in text
    assert text.count("holds on held-out") == 2 and text.count("Secondary, decides nothing: on Split CIFAR-10") == 2
    assert "control: uncertified 1-bit replay" in text and "What certification cost in accuracy" in text
    with_b = _write_heldout(tmp_path / "b", [570, 560, 590], [0.97, 0.96, 0.99], with_b=True)
    S.print_heldout(S.heldout_scores(str(tmp_path / "b"), with_b, use_b=True), with_b)
    text = capsys.readouterr().out
    assert "can only raise the bar" in text and "over baseline (b)" in text


# --- what is preregistered: claim 1 only (LOG.md, note N17) ---------------------------------
def test_only_claim_1_is_preregistered_and_claim_2_is_neither_scored_nor_printed(tmp_path, capsys, held_a):
    assert S.PREREGISTERED_CLAIMS == (1,)
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    # baseline (a) is run at its claim-1 audit size only
    assert (tmp_path / "baseline_r3" / f"a{TEST_A[1]['split']}").exists()
    assert not (tmp_path / "baseline_r3" / f"a{TEST_A[2]['split']}").exists()
    h = S.heldout_scores(str(tmp_path), frozen, use_b=False)
    assert h["complete"] and h["claims"] == [1] and h["rule1"]["holds"] and h["rule2"] is None
    for b in S.ALL_BENCHMARKS:
        assert h["benchmarks"][b]["frozen"]["F1"] == pytest.approx(np.mean([clopper_pearson_lb(k, 600, 0.05 / 6) for k in (570, 560)]))
        assert "a_claim2" not in h["benchmarks"][b]
    saved = json.dumps(h)
    assert "F2" not in saved and "f2" not in saved, "nothing of the dropped claim is computed into the result"
    S.print_heldout(h, frozen)
    text = capsys.readouterr().out
    assert "## Claim 1" in text and "Claim 2 (one bound on the" in text and "## Claim 2" not in text
    assert "dropped before any held-out run" in text and "F2 |" not in text and "pooled_cp" not in text
    assert text.count("holds on held-out") == 1
    assert "Split-MNIST and Permuted-MNIST decide it" in text
    assert "Secondary, decides nothing: on Split CIFAR-10" in text and "(secondary)" in text


def test_a_dropped_claim_needs_no_audit_size_and_no_runs(tmp_path, monkeypatch, held_a):
    unset = {1: dict(TEST_A[1]), 2: dict(TEST_A[2], split=None)}
    monkeypatch.setattr(S, "HELDOUT_A", unset)
    frozen = _write_heldout(tmp_path, [570, 560, 590], [0.97, 0.96, 0.99])
    assert S.heldout_scores(str(tmp_path), frozen, use_b=False)["complete"]
