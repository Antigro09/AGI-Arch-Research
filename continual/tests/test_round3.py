"""Round-3 unit tests: the disjointness assertion (including cases where it fires), the
learner being the unchanged replay learner, the audit draw, the accounting and the floors.
Synthetic data only, no MNIST download.
Run: python -m pytest continual/tests"""
import json
import os
import sys

import numpy as np
import pytest
import torch

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
import data  # noqa: E402
import run_dev  # noqa: E402
import run_round3  # noqa: E402
from arms import ARMS, EXAMPLE_BYTES, Ledger, Replay  # noqa: E402
from arms_round3 import (  # noqa: E402
    ARM_NAME,
    AuditedReplay,
    AuditLeakError,
    audit_order,
    tag_labels,
    untag,
)
from data import Task  # noqa: E402
from gate import clopper_pearson_lb, int_predict, quantize  # noqa: E402

CFG = dict(run_dev.DEFAULT_CFG, hidden=32, batch=32, epochs=2)
N_TASKS, N_TRAIN, N_POOL, N_TEST = 3, 384, 120, 100
A_TEST, M_TEST = 10, 60  # 3 tasks -> 30 audit examples, replay capacity 30


# --- helpers -------------------------------------------------------------------------
def make_tasks(layout="split", seed=0):
    """Returns (tasks, indices, n_images) in the shape run_round3 works with.
    layout "split": every image belongs to one task.
    layout "permuted": every task is the same images under its own pixel order, with its
    own random pool, so an image can be in one task's pool and another task's training data."""
    rng = np.random.default_rng(seed)
    tasks, indices = [], []
    per_task = N_TRAIN + N_POOL
    if layout == "split":
        n_images = N_TASKS * per_task
        protos = rng.integers(0, 256, size=(2 * N_TASKS, 784)).astype(np.float64)
        for t in range(N_TASKS):
            cl = (2 * t, 2 * t + 1)

            def draw(n):
                y = rng.choice(cl, size=n).astype(np.int64)
                x = np.clip(protos[y] + rng.normal(0, 60, size=(n, 784)), 0, 255).astype(np.uint8)
                return x, y

            xtr, ytr = draw(N_TRAIN)
            xp, yp = draw(N_POOL)
            xte, yte = draw(N_TEST)
            tasks.append(Task(f"syn{t}", cl, xtr, ytr, xp, yp, xte, yte))
            base = t * per_task
            indices.append((base + np.arange(N_TRAIN), base + N_TRAIN + np.arange(N_POOL)))
    else:
        n_images = per_task
        protos = rng.integers(0, 256, size=(4, 784)).astype(np.float64)
        y_all = rng.integers(0, 4, size=n_images).astype(np.int64)
        x_all = np.clip(protos[y_all] + rng.normal(0, 60, size=(n_images, 784)), 0, 255).astype(np.uint8)
        y_te = rng.integers(0, 4, size=N_TEST).astype(np.int64)
        x_te = np.clip(protos[y_te] + rng.normal(0, 60, size=(N_TEST, 784)), 0, 255).astype(np.uint8)
        for t in range(N_TASKS):
            perm = np.arange(784) if t == 0 else rng.permutation(784)
            idx = rng.permutation(n_images)
            po, tr = idx[:N_POOL], idx[N_POOL:]
            tasks.append(
                Task(f"perm{t}", (0, 1, 2, 3), x_all[tr][:, perm], y_all[tr], x_all[po][:, perm], y_all[po],
                     x_te[:, perm], y_te)
            )
            indices.append((tr, po))
    return tasks, indices, n_images


def tagged_setup(layout="split", seed=0):
    tasks, indices, n_images = make_tasks(layout, seed)
    return tasks, run_round3.tag_tasks(tasks, indices, n_images), indices, n_images


def build(cls, n_ids, seed=0, audit_seed=0, a=A_TEST, memory=M_TEST, **kw):
    torch.manual_seed(seed)
    rng = np.random.default_rng(seed)
    ledger = Ledger()
    cfg = dict(CFG, memory=memory, n_tasks=N_TASKS, r3_audit_per_task=a, r3_audit_seed=audit_seed,
               r3_n_example_ids=n_ids)
    return cls(cfg, rng, ledger, **kw), ledger


def drive(arm, task, n_steps, start=0):
    pos = start
    for _ in range(n_steps):
        nb = arm.new_batch_size()
        arm.step(task.x_train[pos : pos + nb], task.y_train[pos : pos + nb])
        pos += nb
    return pos


def state_equal(a, b):
    return all(torch.equal(a[k], b[k]) for k in a)


def run_with(tagged, n_images, cls=AuditedReplay, seed=0, audit_seed=0, a=A_TEST, memory=M_TEST):
    """run_dev.run_one, unchanged, on the round-3 arm. Returns (out, arm)."""
    holder = {}

    def factory(c, rng, ledger):
        holder["arm"] = cls(c, rng, ledger)
        return holder["arm"]

    cfg = dict(CFG, r3_audit_per_task=a, r3_audit_seed=audit_seed, r3_n_example_ids=len(tagged) * n_images)
    ARMS[ARM_NAME] = factory
    try:
        _, out = run_dev.run_one(tagged, ARM_NAME, memory, seed, cfg)
    finally:
        ARMS.pop(ARM_NAME, None)
    return out, holder["arm"]


class LeakyReplay(AuditedReplay):
    """Round-2 change C in miniature: audit rows of finished tasks are fed back as
    training data. Used only to show the assertion firing."""

    def step(self, xb, yb):
        if self.audits:
            xa, ya, ids = self.audits[min(self.audits)]
            xb = np.concatenate([xb, xa[:2]])
            yb = np.concatenate([yb, tag_labels(ya[:2], ids[:2])])
        super().step(xb, yb)


# --- tagging -------------------------------------------------------------------------
def test_tag_and_untag_are_inverse_and_reject_bad_values():
    y = np.array([0, 9, 3, 255], dtype=np.int64)
    ids = np.array([0, 1, 599_999, 123_456], dtype=np.int64)
    back_ids, back_y = untag(tag_labels(y, ids))
    assert np.array_equal(back_ids, ids) and np.array_equal(back_y, y)
    with pytest.raises(ValueError):
        tag_labels(np.array([256]), np.array([0]))
    with pytest.raises(ValueError):
        tag_labels(np.array([1]), np.array([-1]))
    with pytest.raises(ValueError):
        tag_labels(np.array([1, 2]), np.array([0]))


def test_tagging_changes_only_the_train_and_pool_labels():
    tasks, tagged, indices, n_images = tagged_setup("split")
    seen = []
    for t, (plain, tag) in enumerate(zip(tasks, tagged)):
        assert tag.x_train is plain.x_train and tag.x_pool is plain.x_pool
        assert tag.x_test is plain.x_test and tag.y_test is plain.y_test
        ids_tr, y_tr = untag(tag.y_train)
        ids_po, y_po = untag(tag.y_pool)
        assert np.array_equal(y_tr, plain.y_train) and np.array_equal(y_po, plain.y_pool)
        assert np.array_equal(ids_tr, t * n_images + indices[t][0])
        assert np.array_equal(ids_po, t * n_images + indices[t][1])
        seen += [ids_tr, ids_po]
    all_ids = np.concatenate(seen)
    assert len(np.unique(all_ids)) == len(all_ids), "every (task, image) pair has its own id"


# --- the disjointness assertion ------------------------------------------------------
def test_clean_run_checks_every_training_row_and_never_fires():
    _, tagged, _, n_images = tagged_setup("split")
    out, arm = run_with(tagged, n_images)
    d = out["arm_extra"]["disjointness"]
    T = N_TASKS
    audit_units = A_TEST * T * (T + 1) // 2
    trained_rows = (sum(out["units_used_per_task"]) - audit_units) / 3
    assert d["violations"] == 0
    assert d["training_rows_checked"] == trained_rows > 0, "no gradient step escaped the check"
    assert d["audit_examples_drawn"] == d["audit_rows_checked_at_draw"] == A_TEST * T
    assert d["buffer_rows_checked"] > 0
    assert not (arm.trained & arm.is_audit).any()
    # audit ids are pool ids, never training ids
    pool_ids = np.concatenate([untag(t.y_pool)[0] for t in tagged])
    train_ids = np.concatenate([untag(t.y_train)[0] for t in tagged])
    audit_ids = np.flatnonzero(arm.is_audit)
    assert np.isin(audit_ids, pool_ids).all() and not np.isin(audit_ids, train_ids).any()


def test_assertion_fires_when_audit_examples_enter_a_training_batch():
    """The detector can fail: a learner that replays audit rows is stopped at once."""
    _, tagged, _, n_images = tagged_setup("split")
    arm, _ = build(LeakyReplay, N_TASKS * n_images)
    drive(arm, tagged[0], 4)  # no audit set yet, so nothing to leak
    arm.end_task(0, tagged[0])
    before = {k: v.clone() for k, v in arm.model.state_dict().items()}
    with pytest.raises(AuditLeakError, match="training batch"):
        drive(arm, tagged[1], 1)
    assert state_equal(before, arm.model.state_dict()), "the leaking batch was stopped before the gradient step"


def test_assertion_fires_inside_the_unchanged_training_loop():
    _, tagged, _, n_images = tagged_setup("split")
    with pytest.raises(AuditLeakError):
        run_with(tagged, n_images, cls=LeakyReplay)


def test_assertion_fires_when_a_trained_example_is_drawn_for_audit():
    _, tagged, _, n_images = tagged_setup("split")
    arm, _ = build(AuditedReplay, N_TASKS * n_images)
    drive(arm, tagged[0], 6)
    trained_ids = np.flatnonzero(arm.trained)
    bad_pool = tagged[0].y_pool.copy()
    _, pool_y = untag(bad_pool)
    row = audit_order(0, 0, len(pool_y))[0]  # a row the audit draw will take
    bad_pool[row] = tag_labels(pool_y[row : row + 1], trained_ids[:1])[0]
    bad_task = Task("bad", tagged[0].classes, tagged[0].x_train, tagged[0].y_train, tagged[0].x_pool,
                    bad_pool, tagged[0].x_test, tagged[0].y_test)
    with pytest.raises(AuditLeakError, match="already trained"):
        arm.end_task(0, bad_task)


def test_assertion_fires_when_the_replay_buffer_holds_an_audit_example():
    _, tagged, _, n_images = tagged_setup("split")
    arm, _ = build(AuditedReplay, N_TASKS * n_images)
    drive(arm, tagged[0], 4)
    arm.end_task(0, tagged[0])
    xa, ya, ids = arm.audits[0]
    arm.bx[0], arm.by[0] = xa[0], tag_labels(ya[:1], ids[:1])[0]  # plant an audit row
    with pytest.raises(AuditLeakError, match="replay buffer"):
        arm._check_buffer()
    with pytest.raises(AuditLeakError):
        arm.end_task(1, tagged[1])


def test_final_check_fires_if_an_example_is_both_trained_and_audited():
    _, tagged, _, n_images = tagged_setup("split")
    out, arm = run_with(tagged, n_images)
    arm.trained[np.flatnonzero(arm.is_audit)[0]] = True
    with pytest.raises(AuditLeakError, match="both"):
        arm.extra()


# --- the learner is unchanged replay, and the audit cannot reach it --------------------
def test_learner_is_unchanged_replay_with_the_smaller_buffer():
    tasks, tagged, _, n_images = tagged_setup("split")
    arm, ledger = build(AuditedReplay, N_TASKS * n_images)
    twin, twin_ledger = build(Replay, 0, capacity=M_TEST - A_TEST * N_TASKS)
    twin_cfg_keys = {"r3_audit_per_task", "r3_audit_seed", "r3_n_example_ids"}
    assert twin_cfg_keys <= set(twin.cfg), "twin gets the same cfg; Replay ignores the extra keys"
    assert arm.capacity == twin.capacity == 30
    for t in range(2):
        pos_a = drive(arm, tagged[t], 9)
        pos_b = drive(twin, tasks[t], 9)
        assert pos_a == pos_b
        arm.end_task(t, tagged[t])
        twin.end_task(t, tasks[t])
    assert state_equal(arm.model.state_dict(), twin.model.state_dict()), "weights are bit-identical"
    assert arm.filled == twin.filled and arm.seen == twin.seen
    assert np.array_equal(arm.bx, twin.bx)
    assert np.array_equal(untag(arm.by[: arm.filled])[1], twin.by[: twin.filled])
    assert arm.rng.bit_generator.state == twin.rng.bit_generator.state, "audit draw is off the learner's stream"
    audit_units = A_TEST * (1 + 2)
    assert ledger.total_units == twin_ledger.total_units + audit_units


def test_which_audit_examples_are_drawn_does_not_change_the_weights():
    _, tagged, _, n_images = tagged_setup("split")
    out1, arm1 = run_with(tagged, n_images, seed=0, audit_seed=0)
    out2, arm2 = run_with(tagged, n_images, seed=0, audit_seed=7)
    assert not np.array_equal(np.flatnonzero(arm1.is_audit), np.flatnonzero(arm2.is_audit))
    assert state_equal(arm1.model.state_dict(), arm2.model.state_dict())
    assert out1["R"] == out2["R"] and out1["units_used_per_task"] == out2["units_used_per_task"]


def test_audit_sets_are_nested_across_sizes_and_fixed_by_seed_and_task():
    _, tagged, _, n_images = tagged_setup("split")
    _, small = run_with(tagged, n_images, a=5, memory=M_TEST)
    _, large = run_with(tagged, n_images, a=10, memory=M_TEST)
    for t in range(N_TASKS):
        assert np.array_equal(small.audits[t][2], large.audits[t][2][:5])
        assert np.array_equal(large.audit_pool_rows[t], audit_order(0, t, N_POOL)[:10])
    assert not np.array_equal(audit_order(0, 0, N_POOL), audit_order(1, 0, N_POOL))
    assert not np.array_equal(audit_order(0, 0, N_POOL), audit_order(0, 1, N_POOL))
    assert sorted(audit_order(0, 0, N_POOL)) == list(range(N_POOL)), "without replacement"


# --- the measured model, the floors, the accounting -----------------------------------
def test_counts_come_from_integer_inference_of_the_current_weights():
    _, tagged, _, n_images = tagged_setup("split")
    out, arm = run_with(tagged, n_images)
    lin = [m for m in arm.model if isinstance(m, torch.nn.Linear)]
    q = quantize([(m.weight.detach().numpy(), m.bias.detach().numpy()) for m in lin])
    assert np.array_equal(arm.predict(tagged[0].x_test), int_predict(q, tagged[0].x_test))
    last = out["arm_extra"]["audit_counts"][-1]
    assert last["after_task"] == N_TASKS - 1 and sorted(last["correct"]) == ["0", "1", "2"]
    for j in range(N_TASKS):
        xa, ya, _ = arm.audits[j]
        assert last["correct"][str(j)] == int((int_predict(q, xa) == ya).sum())
    counts = out["arm_extra"]["audit_counts"]
    assert [sorted(c["correct"]) for c in counts] == [["0"], ["0", "1"], ["0", "1", "2"]]
    assert out["arm_extra"]["bounds_used"] == out["arm_extra"]["bounds_declared"] == 6


def test_run_cell_floors_gap_and_accounting():
    _, tagged, _, n_images = tagged_setup("split")
    cfg, out, arm = run_round3.run_cell(tagged, n_images, A_TEST, M_TEST, 0, base_cfg=CFG)
    T = N_TASKS
    delta_each = 0.05 / (T * (T + 1) // 2)
    assert out["delta_each"] == pytest.approx(delta_each)
    R = np.array(out["R"])
    for entry in out["floors"]:
        t = entry["after_task"]
        for j, cell in entry["tasks"].items():
            assert cell["n"] == A_TEST
            assert cell["floor"] == clopper_pearson_lb(cell["correct"], A_TEST, delta_each)
            assert cell["test_acc"] == R[t, int(j)]
    final = out["floors"][-1]["tasks"]
    gaps = {j: final[j]["test_acc"] - final[j]["floor"] for j in ("0", "1")}  # old tasks only
    assert out["gap_old_tasks"] == gaps
    assert out["mean_gap_old_tasks"] == pytest.approx(np.mean(list(gaps.values())))
    # memory: audit and replay add up to M, at 785 bytes per example
    extra = out["arm_extra"]
    assert extra["audit_examples_total"] == A_TEST * T and extra["replay_capacity"] == M_TEST - A_TEST * T
    assert out["memory_bytes"] == M_TEST * EXAMPLE_BYTES
    # compute: audit passes are charged and reserved, so no task goes over the round-1 budget
    assert out["over_budget"] is False
    for t, (used, budget) in enumerate(zip(out["units_used_per_task"], out["budget_units_per_task"])):
        assert used <= budget
        assert (used - A_TEST * (t + 1)) % 3 == 0
    assert out["audit_examples_whose_image_was_trained_in_another_task"] == 0, "split layout"
    assert cfg["r3_audit_per_task"] == A_TEST and cfg["memory"] == M_TEST


def test_cross_task_image_count_on_a_permuted_layout():
    tasks, tagged, indices, n_images = tagged_setup("permuted")
    twins = run_round3.pool_twins(tasks)  # pixel twins are looked up on the untagged tasks, as in main()
    _, out, arm = run_round3.run_cell(tagged, n_images, A_TEST, M_TEST, 0, twins=twins, base_cfg=CFG)
    expected = 0
    for j in range(N_TASKS):
        for image in np.flatnonzero(arm.is_audit.reshape(N_TASKS, n_images)[j]):
            if any(arm.trained[t * n_images + image] for t in range(N_TASKS) if t != j):
                expected += 1
    assert out["audit_examples_whose_image_was_trained_in_another_task"] == expected > 0
    assert out["arm_extra"]["disjointness"]["violations"] == 0, "same image, other task, is not a leak"
    assert out["audit_examples_with_pixel_twin_in_own_training_data"] == 0


def test_pool_twins_finds_pixel_identical_rows():
    tasks, _, _, _ = tagged_setup("split")
    t0 = tasks[0]
    xp = t0.x_pool.copy()
    yp = t0.y_pool.copy()
    xp[3], yp[3] = t0.x_train[5], t0.y_train[5]
    twins = run_round3.pool_twins([Task("t", t0.classes, t0.x_train, t0.y_train, xp, yp, t0.x_test, t0.y_test)])
    assert twins[0].sum() == 1 and twins[0][3]


def test_infeasible_cells_raise_like_round_1():
    _, tagged, _, n_images = tagged_setup("split")
    with pytest.raises(ValueError, match="infeasible"):
        build(AuditedReplay, N_TASKS * n_images, a=20, memory=60)  # 60 audit, 0 replay


def test_feasible_gives_exactly_the_declared_grid():
    declared = {
        5: {200: [10, 25], 500: [10, 25, 50], 2000: [10, 25, 50, 100, 200], 10000: [10, 25, 50, 100, 200, 500]},
        10: {200: [10], 500: [10, 25], 2000: [10, 25, 50, 100], 10000: [10, 25, 50, 100, 200, 500]},
    }
    cells = 0
    for T, by_m in declared.items():
        for M in run_round3.MEMORY:
            got = [a for a in run_round3.AUDIT_SIZES if run_round3.feasible(a, M, T)]
            assert got == by_m[M]
            cells += len(got)
    assert cells == 29


# --- rebuilding example indices from data.py's split ----------------------------------
def _fake_mnist(monkeypatch, n=2000):
    rng = np.random.default_rng(5)
    xtr = rng.integers(0, 256, size=(n, 784)).astype(np.uint8)
    ytr = (np.arange(n) % 10).astype(np.int64)
    xte = rng.integers(0, 256, size=(200, 784)).astype(np.uint8)
    yte = (np.arange(200) % 10).astype(np.int64)
    monkeypatch.setattr(data, "load_mnist", lambda root: (xtr, ytr, xte, yte))
    return xtr, ytr


@pytest.mark.parametrize("benchmark", ["split", "permuted"])
def test_source_indices_reproduce_data_py(monkeypatch, benchmark):
    xtr, ytr = _fake_mnist(monkeypatch)
    tasks = data.load_benchmark(benchmark, "unused")
    indices, n_images = run_round3.source_indices(benchmark, "unused", tasks)
    assert n_images == len(ytr) and len(indices) == len(tasks)
    for task, (tr, po) in zip(tasks, indices):
        assert len(tr) == len(task.y_train) and len(po) == len(task.y_pool)
        assert np.intersect1d(tr, po).size == 0
        assert np.array_equal(ytr[tr], task.y_train) and np.array_equal(ytr[po], task.y_pool)
    if benchmark == "split":
        everything = np.concatenate([np.concatenate(p) for p in indices])
        assert sorted(everything) == list(range(len(ytr))), "each image is in exactly one task"


def test_source_indices_refuse_arrays_that_do_not_match(monkeypatch):
    _fake_mnist(monkeypatch)
    tasks = data.load_benchmark("split", "unused")
    tasks[2].x_pool[0, 0] ^= 1
    with pytest.raises(RuntimeError, match="do not match"):
        run_round3.source_indices("split", "unused", tasks)


# --- the runner -----------------------------------------------------------------------
def _patch_runner(monkeypatch, tmp_path, layout="split"):
    tasks, indices, n_images = make_tasks(layout)
    monkeypatch.setattr(data, "load_benchmark", lambda name, root: tasks)
    monkeypatch.setattr(run_round3, "source_indices", lambda b, r, t: (indices, n_images))
    monkeypatch.setattr(run_dev, "DEFAULT_CFG", CFG)
    monkeypatch.setattr(run_dev, "git_rev", lambda: "test")
    monkeypatch.setattr(
        sys, "argv",
        ["run_round3.py", "--benchmark", "split", "--audit", "10", "--memory", "200", "--seeds", "0",
         "--out", str(tmp_path), "--threads", "1"],
    )


def test_runner_writes_a_complete_record(monkeypatch, tmp_path):
    _patch_runner(monkeypatch, tmp_path)
    run_round3.main()
    rec = json.load(open(tmp_path / "split" / "a10_M200_s0.json"))
    for key in ("acc", "R", "floors", "gap_old_tasks", "mean_gap_old_tasks", "over_budget", "code_sha256",
                "audit_examples_whose_image_was_trained_in_another_task",
                "audit_examples_with_pixel_twin_in_own_training_data", "acc_float"):
        assert key in rec, key
    assert rec["audit_per_task"] == 10 and rec["memory"] == 200 and rec["seed"] == 0
    assert rec["arm_extra"]["disjointness"]["violations"] == 0
    assert not (tmp_path / run_round3.STOP_MARKER).exists()


def test_runner_stops_and_marks_when_the_assertion_fires(monkeypatch, tmp_path):
    _patch_runner(monkeypatch, tmp_path)
    monkeypatch.setattr(run_round3, "AuditedReplay", LeakyReplay)
    with pytest.raises(SystemExit) as stop:
        run_round3.main()
    assert stop.value.code == 3
    text = open(tmp_path / "split" / "a10_M200_s0.json").read()
    rec = json.loads(text)
    assert "disjointness_violation" in rec and "acc" not in rec
    assert os.path.expanduser("~") not in text, "no machine-local path in a committed record"
    assert (tmp_path / run_round3.STOP_MARKER).exists()
    # any later round-3 process stops before its next run, even with a clean learner
    monkeypatch.setattr(run_round3, "AuditedReplay", AuditedReplay)
    with pytest.raises(SystemExit) as again:
        run_round3.main()
    assert "stopped" in str(again.value.code)


def test_runner_refuses_non_dev_seeds(monkeypatch):
    monkeypatch.setattr(sys, "argv", ["run_round3.py", "--benchmark", "split", "--seeds", "100"])
    with pytest.raises(SystemExit) as stop:
        run_round3.main()
    assert "dev seeds" in str(stop.value.code)


def test_scrub_removes_machine_local_paths():
    here = os.path.dirname(os.path.abspath(run_round3.__file__))
    text = f'File "{here}/run_round3.py", line 1\nFile "{os.path.expanduser("~")}/x.py"'
    cleaned = run_round3.scrub(text)
    assert os.path.expanduser("~") not in cleaned and "<repo>" in cleaned
