"""Round-2 unit tests: Clopper-Pearson soundness, fallback (A), bound switch (B), audit
reuse (C), all three (D). Synthetic data only, no MNIST download.
Run: python -m pytest continual/tests"""
import copy
import math
import os
import sys

import numpy as np
import pytest
import torch
import torch.nn as nn

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import run_dev  # noqa: E402
import run_round2  # noqa: E402
from arms import ARMS, EXAMPLE_BYTES, CertifiedBacktrackingReplay, Ledger, make_model  # noqa: E402
from arms_round2 import ROUND2_FLAGS, Round2CBR  # noqa: E402
from data import Task  # noqa: E402
from gate import (  # noqa: E402
    Gate,
    GateConfig,
    clopper_pearson_lb,
    hoeffding_lb,
    int_predict,
    quantize,
)

DELTA_EACH = 0.05 / 20000  # the value every round-1 and round-2 run uses
AUDIT_SIZES = (10, 20, 25, 50, 100, 200)  # audit examples per task in the dev grid
CFG = dict(run_dev.DEFAULT_CFG, hidden=32, batch=32, epochs=2, cbr_K=4)
M_TEST = 60  # 3 tasks -> 10 audit examples per task, replay capacity 30


# --- helpers -------------------------------------------------------------------------
def make_tasks(n_tasks=3, n_train=384, n_pool=120, n_test=100, seed=0):
    """Two-class tasks. Pixel 0 marks where a row came from: 0 train, 255 pool, 128 test."""
    rng = np.random.default_rng(seed)
    protos = rng.integers(0, 256, size=(2 * n_tasks, 784)).astype(np.float64)

    def draw(classes, n, marker):
        y = rng.choice(classes, size=n).astype(np.int64)
        x = np.clip(protos[y] + rng.normal(0, 60, size=(n, 784)), 0, 255).astype(np.uint8)
        x[:, 0] = marker
        return x, y

    tasks = []
    for t in range(n_tasks):
        cl = (2 * t, 2 * t + 1)
        xtr, ytr = draw(cl, n_train, 0)
        xp, yp = draw(cl, n_pool, 255)
        xte, yte = draw(cl, n_test, 128)
        tasks.append(Task(f"syn{t}", cl, xtr, ytr, xp, yp, xte, yte))
    return tasks


def build(cls, flags, seed=0, n_tasks=3):
    torch.manual_seed(seed)
    rng = np.random.default_rng(seed)
    ledger = Ledger()
    cfg = dict(CFG, memory=M_TEST, n_tasks=n_tasks, **flags)
    return cls(cfg, rng, ledger), ledger


def drive(arm, task, n_steps):
    pos = 0
    for _ in range(n_steps):
        nb = arm.new_batch_size()
        arm.step(task.x_train[pos : pos + nb], task.y_train[pos : pos + nb])
        pos += nb


def force_gate(arm, verdict):
    calls = {"n": 0}

    def check(q):
        calls["n"] += 1
        return verdict, {}

    arm.gate.check = check
    return calls


def state_equal(a, b):
    return all(torch.equal(a[k], b[k]) for k in a)


def int_pred_of_state(arm, state, x):
    m = make_model(arm.cfg["hidden"])
    m.load_state_dict(state)
    lin = [l for l in m if isinstance(l, nn.Linear)]
    return int_predict(quantize([(l.weight.detach().numpy(), l.bias.detach().numpy()) for l in lin]), x)


def binom_pmf(n, p):
    return [math.comb(n, j) * p**j * (1.0 - p) ** (n - j) for j in range(n + 1)]


# --- soundness of the Clopper-Pearson bound (change B) -------------------------------
@pytest.mark.parametrize("n", AUDIT_SIZES)
@pytest.mark.parametrize("delta", [DELTA_EACH, 0.05])
def test_clopper_pearson_coverage_is_exact_and_sound(n, delta):
    """For every true accuracy p, P(LB(K, n) > p) <= delta when K ~ Binomial(n, p).
    Checked by exact enumeration (no sampling), including p just below every LB value,
    which is where the failure probability is largest."""
    lbs = [clopper_pearson_lb(k, n, delta) for k in range(n + 1)]
    assert all(b >= a for a, b in zip(lbs, lbs[1:])), "bound must not decrease in k"
    assert all(0.0 <= lb <= k / n for k, lb in enumerate(lbs))
    ps = [i / 100 for i in range(1, 100)]
    for lb in lbs:
        if lb > 0.0:
            ps += [lb, lb - 1e-9, lb - 1e-4]
    worst = 0.0
    for p in ps:
        if not 0.0 < p < 1.0:
            continue
        pmf = binom_pmf(n, p)
        fail = math.fsum(pmf[k] for k in range(n + 1) if lbs[k] > p)
        worst = max(worst, fail)
        assert fail <= delta * (1 + 1e-6), (n, delta, p, fail)
    assert worst > 0.5 * delta, "bound should be close to exact, not vacuous"


@pytest.mark.parametrize("n", AUDIT_SIZES)
def test_clopper_pearson_is_tight_and_never_below_hoeffding(n):
    for k in range(n + 1):
        cp = clopper_pearson_lb(k, n, DELTA_EACH)
        assert cp >= hoeffding_lb(k, n, DELTA_EACH) - 1e-12
        if k >= 1 and cp + 1e-6 < 1.0:
            # just above the bound the upper tail already exceeds delta (independent pmf)
            tail = math.fsum(binom_pmf(n, cp + 1e-6)[k:])
            assert tail > DELTA_EACH


def test_clopper_pearson_gate_rejects_harm_and_accepts_noop():
    rng = np.random.default_rng(5)
    shapes = [(64, 784), (64, 64), (10, 64)]
    layers = [(rng.normal(0, 1 / np.sqrt(s[1]), s), rng.normal(0, 0.1, s[0])) for s in shapes]
    q = quantize(layers)
    x = rng.integers(0, 256, size=(200, 784), dtype=np.uint8)
    y = int_predict(q, x)  # current model is 100% correct on this audit set
    gate = Gate(GateConfig(eps=0.02, delta=0.05, max_evaluations=100, bound="clopper_pearson"))
    floor = gate.add_task(0, x, y, q)
    assert abs(floor - (0.05 / 100) ** (1 / 200)) < 1e-9
    assert gate.check(q)[0]
    broken = [(w.copy(), b.copy()) for w, b in layers]
    broken[-1] = (np.zeros_like(broken[-1][0]), np.eye(10)[0] * 5.0)
    assert not gate.check(quantize(broken))[0]


# --- no switch on: identical to round 1 ----------------------------------------------
def test_all_switches_off_reproduces_round1_cbr():
    tasks = make_tasks()
    _, ref = run_dev.run_one(tasks, "cbr", M_TEST, 0, CFG)
    ARMS["r2_plain_test"] = Round2CBR
    try:
        _, new = run_dev.run_one(tasks, "r2_plain_test", M_TEST, 0, CFG)
    finally:
        ARMS.pop("r2_plain_test")
    assert new["R"] == ref["R"]
    assert new["units_used_per_task"] == ref["units_used_per_task"]
    assert new["arm_extra"]["floors"] == ref["arm_extra"]["floors"]
    assert new["arm_extra"]["gate_queries"] == ref["arm_extra"]["gate_queries"]


# --- change A: fallback ---------------------------------------------------------------
def _three_twins():
    """Same seed, same data, same steps. Only the forced gate verdict and the arm differ."""
    tasks = make_tasks()
    out = {}
    for key, cls, flags, verdict in [
        ("fallback_reject", Round2CBR, {"r2_fallback": True}, False),
        ("fallback_accept", Round2CBR, {"r2_fallback": True}, True),
        ("round1_reject", CertifiedBacktrackingReplay, {}, False),
    ]:
        arm, ledger = build(cls, flags)
        arm.begin_task(0, tasks[0])
        drive(arm, tasks[0], 8)  # two gate rounds with nothing to protect
        arm.end_task(0, tasks[0])
        deployed0 = copy.deepcopy(arm.accepted)
        calls = force_gate(arm, verdict)
        arm.begin_task(1, tasks[1])
        drive(arm, tasks[1], 4)  # exactly one gate round
        out[key] = (arm, ledger, deployed0, calls)
    return tasks, out


def test_fallback_keeps_plain_replay_steps_but_deploys_last_accepted():
    tasks, tw = _three_twins()
    rej, _, rej_dep0, rej_calls = tw["fallback_reject"]
    acc, _, _, acc_calls = tw["fallback_accept"]
    r1, _, r1_dep0, r1_calls = tw["round1_reject"]
    assert state_equal(rej_dep0, r1_dep0)
    plain_replay_weights = acc.model.state_dict()  # K plain replay steps, accepted as is
    assert acc_calls["n"] == 1 and rej_calls["n"] == 4 and r1_calls["n"] == 4

    # round 1 skips: the K steps are gone
    assert state_equal(r1.model.state_dict(), r1_dep0) and r1.reverts == 1
    # change A: the working weights are exactly the K plain replay steps ...
    assert state_equal(rej.model.state_dict(), plain_replay_weights)
    assert not state_equal(rej.model.state_dict(), rej_dep0)
    assert rej.fallbacks == 1 and rej.reverts == 0
    # ... while the deployed (certified) model has not moved
    assert state_equal(rej.accepted, rej_dep0)
    x = tasks[0].x_test
    assert np.array_equal(rej.predict(x), int_pred_of_state(rej, rej_dep0, x))
    assert np.array_equal(rej.predict(x), r1.predict(x))


def test_fallback_costs_the_same_compute_as_round1():
    _, tw = _three_twins()
    assert tw["fallback_reject"][1].total_units == tw["round1_reject"][1].total_units


def test_fallback_task_boundary_floor_comes_from_deployed_model():
    tasks, tw = _three_twins()
    rej, _, dep0, _ = tw["fallback_reject"]
    working = copy.deepcopy(rej.model.state_dict())
    rej.end_task(1, tasks[1])  # forced reject again
    assert state_equal(rej.accepted, dep0), "deployed model must still be the accepted one"
    assert state_equal(rej.model.state_dict(), working), "learner keeps its weights"
    xa, ya = rej.gate.audits[1]
    k = int((int_pred_of_state(rej, dep0, xa) == ya).sum())
    assert rej.gate.floors[1] == hoeffding_lb(k, len(ya), rej.gate.delta_each)


def test_fallback_accept_path_is_round1():
    """When the gate accepts, working and deployed weights coincide, as in round 1."""
    _, tw = _three_twins()
    acc = tw["fallback_accept"][0]
    assert state_equal(acc.model.state_dict(), acc.accepted)
    assert acc.fallbacks == 0


# --- change B: bound switch -----------------------------------------------------------
def test_cp_arm_sets_floor_with_clopper_pearson():
    tasks = make_tasks()
    arm, _ = build(Round2CBR, ROUND2_FLAGS["cbrB_cp"])
    assert arm.gate.cfg.bound == "clopper_pearson"
    arm.begin_task(0, tasks[0])
    drive(arm, tasks[0], 8)
    arm.end_task(0, tasks[0])
    xa, ya = arm.gate.audits[0]
    k = int((arm.predict(xa) == ya).sum())
    assert arm.gate.floors[0] == clopper_pearson_lb(k, len(ya), DELTA_EACH)
    assert arm.gate.floors[0] >= hoeffding_lb(k, len(ya), DELTA_EACH)


# --- change C: audit reuse ------------------------------------------------------------
class _Spy(Round2CBR):
    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.task_idx = -1
        self.batches = []  # (task index, batch size, rows whose marker says "pool")

    def begin_task(self, t, task):
        self.task_idx = t
        super().begin_task(t, task)

    def _sgd(self, xb, yb, extra_loss=None):
        xb = np.asarray(xb)
        self.batches.append((self.task_idx, len(yb), [bytes(r) for r in xb[xb[:, 0] == 255]]))
        return super()._sgd(xb, yb, extra_loss)


def _run_spy(flags):
    tasks = make_tasks()
    holder = {}

    def factory(cfg, rng, ledger):
        holder["arm"] = _Spy(cfg, rng, ledger)
        return holder["arm"]

    ARMS["r2_spy_test"] = factory
    try:
        _, out = run_dev.run_one(tasks, "r2_spy_test", M_TEST, 0, dict(CFG, **flags))
    finally:
        ARMS.pop("r2_spy_test")
    return tasks, holder["arm"], out


def test_without_reuse_audit_examples_are_never_trained_on():
    _, arm, _ = _run_spy({})
    assert sum(len(rows) for _, _, rows in arm.batches) == 0
    assert arm.audit_replay_draws == 0


def test_with_reuse_audit_examples_of_finished_tasks_are_replayed():
    tasks, arm, out = _run_spy({"r2_audit_reuse": True})
    audit_rows = {j: {bytes(r) for r in arm.gate.audits[j][0]} for j in arm.gate.audits}
    n_pool_rows = 0
    for task_idx, batch_size, rows in arm.batches:
        assert batch_size == arm.batch
        allowed = set().union(*[audit_rows[j] for j in audit_rows if j < task_idx]) if task_idx else set()
        assert all(r in allowed for r in rows), "only audit rows of finished tasks may be replayed"
        n_pool_rows += len(rows)
    assert n_pool_rows > 0
    assert n_pool_rows == arm.audit_replay_draws == out["arm_extra"]["audit_replay_draws"]
    # the memory split and the byte count are the round-1 ones
    ref, _ = build(CertifiedBacktrackingReplay, {})
    assert (arm.audit_per_task, arm.capacity) == (ref.audit_per_task, ref.capacity)
    assert arm.memory_bytes() == ref.memory_bytes() == M_TEST * EXAMPLE_BYTES


def test_reuse_draws_uniformly_from_buffer_plus_audits():
    tasks = make_tasks()
    arm, _ = build(_Spy, {"r2_audit_reuse": True})
    arm.begin_task(0, tasks[0])
    drive(arm, tasks[0], 8)
    arm.end_task(0, tasks[0])
    force_gate(arm, True)
    real = arm.rng
    seen = {}

    class FixedRng:  # replay indices are fixed; everything else uses the real generator
        def integers(self, low, high=None, size=None, **kw):
            if size is None:
                return real.integers(low, high, **kw)
            seen["high"] = high
            return (np.arange(size) * 7) % high

        def __getattr__(self, name):
            return getattr(real, name)

    arm.rng = FixedRng()
    captured = {}
    orig = Round2CBR._sgd

    def grab(xb, yb, extra_loss=None):
        captured["x"], captured["y"] = np.array(xb), np.array(yb)
        return orig(arm, xb, yb, extra_loss)

    arm._sgd = grab
    filled, n_aud = arm.filled, len(arm._aud_y)
    bx, by = arm.bx.copy(), arm.by.copy()
    nb = arm.new_batch_size()
    arm.step(tasks[1].x_train[:nb], tasks[1].y_train[:nb])
    assert seen["high"] == filled + n_aud and n_aud == arm.audit_per_task
    k = arm.batch - nb
    idx = (np.arange(k) * 7) % (filled + n_aud)
    assert (idx >= filled).any() and (idx < filled).any()
    for i, j in enumerate(idx):
        want_x, want_y = (bx[j], by[j]) if j < filled else (arm._aud_x[j - filled], arm._aud_y[j - filled])
        assert np.array_equal(captured["x"][nb + i], want_x) and captured["y"][nb + i] == want_y
    assert np.array_equal(captured["x"][:nb], tasks[1].x_train[:nb])


# --- all arms: budget, memory, bookkeeping -------------------------------------------
@pytest.mark.parametrize("arm_name", list(ROUND2_FLAGS))
def test_round2_arm_runs_within_compute_and_memory_budget(arm_name):
    tasks = make_tasks()
    cfg, out, arm = run_round2.run_cell(tasks, arm_name, M_TEST, 0, base_cfg=CFG)
    assert arm_name not in ARMS, "registration must not leak into the round-1 arm table"
    assert out["over_budget"] is False
    assert all(u <= b for u, b in zip(out["units_used_per_task"], out["budget_units_per_task"]))
    assert out["memory_bytes"] == M_TEST * EXAMPLE_BYTES
    flags = ROUND2_FLAGS[arm_name]
    ex = out["arm_extra"]
    assert ex["bound"] == flags.get("bound", "hoeffding") == cfg["bound"]
    assert ex["r2_fallback"] == bool(flags.get("r2_fallback", False))
    assert ex["r2_audit_reuse"] == bool(flags.get("r2_audit_reuse", False))
    assert ex["gate_exhausted"] is False
    assert set(out["cert_margins"]) == set(ex["floors"]) == {"0", "1", "2"}
    assert 0.0 <= out["acc"] <= 1.0 and 0.0 <= out["working_final_acc"] <= 1.0
    if not flags.get("r2_fallback"):
        # without fallback the learner and the deployed model end identical
        assert out["working_final_per_task"] == out["R"][-1]
        assert ex["fallbacks"] == 0
    else:
        assert ex["reverts"] == 0
    if not flags.get("r2_audit_reuse"):
        assert ex["audit_replay_draws"] == 0


def test_round2_cert_margin_formula_matches_run_dev():
    tasks = make_tasks()
    _, ref = run_dev.run_one(tasks, "cbr", M_TEST, 0, CFG)
    saved = dict(ROUND2_FLAGS)
    ROUND2_FLAGS["r2_noflags_test"] = {}
    try:
        _, out, _ = run_round2.run_cell(tasks, "r2_noflags_test", M_TEST, 0, base_cfg=CFG)
    finally:
        ROUND2_FLAGS.clear()
        ROUND2_FLAGS.update(saved)
    assert out["cert_margins"] == ref["cert_margins"]
    assert out["acc"] == ref["acc"]


def test_runner_refuses_non_dev_seeds(monkeypatch):
    monkeypatch.setattr(sys, "argv", ["run_round2.py", "--benchmark", "split", "--seeds", "100"])
    with pytest.raises(SystemExit):
        run_round2.main()
