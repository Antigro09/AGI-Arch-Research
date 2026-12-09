"""Tests for addendum 1 to the round-4 declaration (results/round4/DECLARATION_ADDENDUM_1.md):
charged memory for the variant, the uncertified control, wider inputs, and the Split
CIFAR-10 loader. Toy data only, except one test that reads the real CIFAR-10 archive when it
is on disk. No held-out seed of a benchmark is used.
"""
import dataclasses
import hashlib
import io
import json
import os
import sys
import tarfile

import numpy as np
import pytest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
sys.path.insert(0, HERE)

import data  # noqa: E402
import data_cifar  # noqa: E402
import run_dev  # noqa: E402
import run_round3  # noqa: E402
import run_round4  # noqa: E402
import summarize_round4 as S  # noqa: E402
from arms import ARMS, EXAMPLE_BYTES, Arm, Ledger, Replay  # noqa: E402
from arms_round3 import AuditLeakError, audit_order, tag_labels  # noqa: E402
from arms_round4 import (  # noqa: E402
    COUNT_BYTES,
    ID_BYTES,
    ControlReplay,
    PackedRows,
    PackedTags,
    Round4Arm,
    b1_bytes,
    encode_b1,
    pack_b1,
    unpack_b1,
    unpack_outcomes,
)
from test_round3 import CFG, M_TEST, N_TASKS, make_tasks, state_equal, tagged_setup  # noqa: E402
from gate import clopper_pearson_lb  # noqa: E402
from test_round4 import LeakyRound4, fake_record  # noqa: E402

A = 40  # audit examples per task in the toy runs
BUDGET = M_TEST * EXAMPLE_BYTES
N_FLOORS = N_TASKS * (N_TASKS + 1) // 2


def run_charged(tagged, n_images, seed=0, **kw):
    return run_round4.run_variant(tagged, n_images, "b1", A, 99, seed, base_cfg=CFG, memory=M_TEST, charged=True, **kw)


def charged_capacity(budget=BUDGET, a=A, stored=99):
    log_and_counts = N_FLOORS * ((a + 7) // 8) + N_FLOORS * COUNT_BYTES
    return (budget - a * N_TASKS * (stored + ID_BYTES) - log_and_counts) // (stored + ID_BYTES)


# --- section A: charged memory --------------------------------------------------------------
def test_packed_tags_hold_five_bytes_per_slot_and_return_what_was_written():
    rng = np.random.default_rng(0)
    ids = rng.integers(0, 600_000, size=9)
    y = rng.integers(0, 10, size=9)
    tags = PackedTags(9)
    assert tags.nbytes == 9 * (1 + ID_BYTES) and len(tags) == 9
    for i, t in enumerate(tag_labels(y, ids)):  # the learner writes one entry at a time
        tags[i] = t
    assert np.array_equal(tags[np.array([3, 3, 0, 8])], tag_labels(y, ids)[[3, 3, 0, 8]])
    assert np.array_equal(tags[:5], tag_labels(y, ids)[:5]) and tags[:5].dtype == np.int64
    assert int(tags[4]) == int(tag_labels(y, ids)[4])
    with pytest.raises(ValueError):
        tags[0] = tag_labels(np.array(1), np.array(2**32))  # an id that needs more than 4 bytes


def test_charged_run_pays_for_ids_log_and_counts_and_holds_no_more_than_it_pays_for():
    tasks, tagged, indices, n_images = tagged_setup("split")
    _, out, arm = run_charged(tagged, n_images)
    assert arm.capacity == charged_capacity() < (BUDGET - A * N_TASKS * 99) // 99, "charging costs replay slots"
    used = out["arm_extra"]["bytes"]
    assert used["replay"] == arm.capacity * 103 and used["audit"] == A * N_TASKS * 103
    assert used["outcome_log"] == N_FLOORS * 5 and used["counts"] == N_FLOORS * 2
    assert used["total"] == used["replay"] + used["audit"] + used["outcome_log"] + used["counts"] <= BUDGET
    assert out["memory_bytes"] == used["total"]
    assert used["of_which_ids"] == (arm.capacity + A * N_TASKS) * 4
    # what is held, item by item, is what is charged
    assert used["held"] == {"replay": arm.capacity * (98 + 5), "audit": A * N_TASKS * (98 + 1 + 4),
                            "outcome_log": N_FLOORS * 5, "counts": N_FLOORS * 2}
    assert all(used["held"][k] <= used[k] for k in used["held"])
    assert isinstance(arm.bx, PackedRows) and isinstance(arm.by, PackedTags)
    assert arm.audit_pool_rows == {}, "the pool rows are not kept; the runner recomputes them"
    for t, (stored, ya, ids) in arm.audits.items():
        rows = audit_order(0, t, len(tasks[t].y_pool))[:A]
        assert stored.dtype == np.uint8 and stored.shape == (A, 98) and ya.dtype == np.uint8 and ids.dtype == np.uint32
        assert np.array_equal(unpack_b1(stored), encode_b1(tasks[t].x_pool[rows]))
        assert np.array_equal(ya, tasks[t].y_pool[rows])
        assert np.array_equal(ids, t * n_images + indices[t][1][rows])
        assert not arm.trained[ids].any() and arm.is_audit[ids].all()
    assert used["assertion_tables_not_charged"] == 2 * N_TASKS * n_images
    ex = out["arm_extra"]
    assert ex["charged"] is True and ex["charged_bytes_per_replay_slot"] == 103 and ex["charged_bytes_per_audit_example"] == 103
    assert ex["disjointness"]["violations"] == 0 and ex["disjointness"]["buffer_rows_checked"] > 0


def test_charged_log_is_recorded_in_the_format_the_scoring_reads():
    _, tagged, _, n_images = tagged_setup("split")
    _, out, arm = run_charged(tagged, n_images)
    ex = out["arm_extra"]
    assert [e["after_task"] for e in ex["audit_counts"]] == list(range(N_TASKS))
    assert ex["bounds_used"] == ex["bounds_declared"] == N_FLOORS
    # which row of the log is which floor follows from the row number alone: nothing is held for it
    assert not hasattr(arm, "log_rows")
    k = 0
    for t in range(N_TASKS):
        for j in range(t + 1):
            assert arm.log[k].tobytes().hex() == ex["audit_outcomes"][t]["outcomes"][str(j)]
            assert int(arm.counts[k]) == ex["audit_counts"][t]["correct"][str(j)]
            k += 1
    for counts, entry in zip(ex["audit_counts"], ex["audit_outcomes"]):
        assert entry["n"] == A and sorted(entry["outcomes"]) == sorted(counts["correct"])
        for j, h in entry["outcomes"].items():
            assert int(unpack_outcomes(h, A).sum()) == counts["correct"][j]
    rec = json.loads(json.dumps(out))
    score = S.score_run(rec, "cp", "pooled_cp")
    assert 0.0 <= score["F1"] <= 1.0 and 0.0 <= score["F2"] <= 1.0


def test_charging_changes_the_number_of_slots_and_nothing_else(monkeypatch):
    """A charged run trains exactly like an uncharged run that is given the same number of slots."""
    _, tagged, _, n_images = tagged_setup("split")
    _, charged_out, charged = run_charged(tagged, n_images)

    class SameSlots(Round4Arm):
        def __init__(self, cfg, rng, ledger):
            super().__init__(dict(cfg, r4_charged=False), rng, ledger)
            self.capacity = charged_capacity()
            self.bx = PackedRows(self.capacity)
            self.by = np.zeros(self.capacity, dtype=np.int64)

        def bytes_used(self):  # only the comparison matters here
            return {"replay": 0, "audit": 0, "total": 0, "budget": self.bytes_budget}

    monkeypatch.setattr(run_round4, "Round4Arm", SameSlots)
    _, plain_out, plain = run_charged(tagged, n_images)
    assert plain.capacity == charged.capacity and not isinstance(plain.by, PackedTags)
    assert state_equal(charged.model.state_dict(), plain.model.state_dict())
    assert charged_out["R"] == plain_out["R"]
    assert charged_out["arm_extra"]["audit_counts"] == plain_out["arm_extra"]["audit_counts"]
    assert charged_out["arm_extra"]["audit_outcomes"] == plain_out["arm_extra"]["audit_outcomes"]
    assert np.array_equal(charged.bx[: charged.filled], plain.bx[: plain.filled])
    assert np.array_equal(charged.by[: charged.filled], plain.by[: plain.filled])


def test_charged_accounting_is_refused_for_rows_that_are_not_one_bit():
    def make(**kw):
        cfg = dict(CFG, memory=M_TEST, n_tasks=N_TASKS, r4_audit_per_task=10, r3_audit_seed=0, r3_n_example_ids=10,
                   r4_charged=True)
        cfg.update(kw)
        return Round4Arm(cfg, np.random.default_rng(0), Ledger())

    with pytest.raises(ValueError):
        make(r4_codec="u8")
    with pytest.raises(ValueError):
        make(r4_codec="b1")  # replay rows still raw
    assert make(r4_codec="b1", r4_replay_bytes=99).charged
    with pytest.raises(ValueError):  # a count that large does not fit in the 2 bytes it is charged
        make(r4_codec="b1", r4_replay_bytes=99, r4_audit_per_task=65_536, memory=100_000)


def test_a_charged_arm_that_holds_more_than_it_pays_for_fails():
    _, tagged, _, n_images = tagged_setup("split")
    _, _, arm = run_charged(tagged, n_images)
    arm.bytes_used()
    held = arm.by
    arm.by = np.zeros(arm.capacity, dtype=np.int64)  # 8 bytes per label and id, as before the addendum
    with pytest.raises(RuntimeError):
        arm.bytes_used()
    arm.by = held
    arm.log = np.zeros((N_FLOORS, A), dtype=np.uint8)  # a byte per outcome instead of a bit
    with pytest.raises(RuntimeError):
        arm.bytes_used()


def test_a_leak_is_still_caught_with_charged_storage(monkeypatch):
    _, tagged, _, n_images = tagged_setup("split")
    monkeypatch.setattr(run_round4, "Round4Arm", LeakyRound4)
    with pytest.raises(AuditLeakError):
        run_charged(tagged, n_images)


def test_uncharged_runs_still_keep_the_rows_the_runner_recomputes():
    tasks, tagged, _, n_images = tagged_setup("split")
    _, _, arm = run_round4.run_variant(tagged, n_images, "b1", A, 99, 3, base_cfg=CFG, memory=M_TEST)
    for t, rows in arm.audit_pool_rows.items():
        assert np.array_equal(rows, audit_order(3, t, len(tasks[t].y_pool))[:A])


def _numpy_bytes(obj, seen=None):
    """Bytes of every numpy array reachable from an object through its attributes, dicts,
    lists and tuples. Torch modules and the optimiser are left out (not charged, declared)."""
    seen = set() if seen is None else seen
    if id(obj) in seen:
        return 0
    seen.add(id(obj))
    if isinstance(obj, np.ndarray):
        return int(obj.nbytes)
    if isinstance(obj, dict):
        return sum(_numpy_bytes(v, seen) for v in obj.values())
    if isinstance(obj, (list, tuple)):
        return sum(_numpy_bytes(v, seen) for v in obj)
    if isinstance(obj, (PackedRows, PackedTags)):
        return sum(_numpy_bytes(v, seen) for v in vars(obj).values())
    return 0


def test_the_charged_arm_holds_no_array_it_is_not_charged_for():
    """Everything numpy the arm holds after a run: the charged items and the two lookup tables
    of the disjointness check, which the addendum declares as not charged. Nothing else."""
    _, tagged, _, n_images = tagged_setup("split")
    _, out, arm = run_charged(tagged, n_images)
    used = out["arm_extra"]["bytes"]
    held = sum(_numpy_bytes(v) for name, v in vars(arm).items())
    assert held == used["total"] + used["assertion_tables_not_charged"]
    assert used["assertion_tables_not_charged"] == arm.trained.nbytes + arm.is_audit.nbytes
    # and no Python container grows with the data: only the report copies made at the end
    grown = {name: len(v) for name, v in vars(arm).items() if isinstance(v, (list, dict)) and len(v) and name not in ("cfg",)}
    assert set(grown) <= {"audits", "audit_counts", "audit_outcomes"}, grown
    assert len(arm.audits) == N_TASKS


@pytest.mark.parametrize("n_tasks, input_dim, stored, n_images, slots, total", [
    (5, 784, 99, 60_000, 12_231, 1_569_948),     # Split-MNIST
    (10, 784, 99, 60_000, 9_201, 1_569_938),     # Permuted-MNIST
    (5, 3072, 385, 50_000, 12_796, 6_145_799),   # Split CIFAR-10
])
def test_declared_slot_counts_of_the_addendum(n_tasks, input_dim, stored, n_images, slots, total):
    """Sections A and C of the addendum state these numbers before any run. Here they come
    from the arm itself, built with the harness's real settings and a budget of 2000 examples."""
    cfg = dict(run_dev.DEFAULT_CFG, memory=2000, n_tasks=n_tasks, r4_codec="b1", r4_audit_per_task=600,
               r4_replay_bytes=stored, r3_audit_seed=0, r3_n_example_ids=n_tasks * n_images, r4_charged=True)
    if input_dim != 784:
        cfg["r4_input_dim"] = input_dim
    arm = Round4Arm(cfg, np.random.default_rng(0), Ledger())
    assert b1_bytes(input_dim) == stored and arm.capacity == slots
    assert arm.bx.nbytes + arm.by.nbytes == slots * (stored + ID_BYTES), "the buffer is allocated at what it is charged"
    n = n_tasks * (n_tasks + 1) // 2
    assert arm.log.nbytes == n * 75 and arm.counts.nbytes == n * COUNT_BYTES
    budget = 2000 * (input_dim + 1)
    charged = slots * (stored + ID_BYTES) + 600 * n_tasks * (stored + ID_BYTES) + n * 75 + n * COUNT_BYTES
    assert charged == total <= budget and budget - charged < stored + ID_BYTES, "one more slot does not fit"
    # the control at the same budget: every byte in replay rows
    control = ControlReplay(dict(run_dev.DEFAULT_CFG, memory=2000, n_tasks=n_tasks, **({"r4_input_dim": input_dim} if input_dim != 784 else {})),
                            np.random.default_rng(0), Ledger())
    assert control.capacity == budget // stored == {784: 15_858, 3072: 15_963}[input_dim]


# --- section B: the control ------------------------------------------------------------------
def test_control_spends_every_byte_on_one_bit_replay_rows_and_certifies_nothing():
    tasks, _, _ = make_tasks("split")
    _, out, arm = run_round4.run_control(tasks, 0, base_cfg=CFG, memory=M_TEST)
    assert arm.capacity == BUDGET // 99 and isinstance(arm.bx, PackedRows) and arm.by.dtype == np.uint8
    used = out["arm_extra"]["bytes"]
    assert used["replay"] == used["total"] == arm.capacity * 99 <= BUDGET and used["audit"] == 0
    assert used["held"]["replay"] == arm.capacity * 99 and out["memory_bytes"] == used["total"]
    assert BUDGET - used["total"] < 99, "no room for one more row is left unused"
    for key in ("audit_counts", "audit_outcomes", "disjointness", "audit_per_task"):
        assert key not in out["arm_extra"]
    assert set(np.unique(arm.bx[: arm.filled])) <= {0, 255}
    # it predicts with the float model on the reduced input
    want = [float((Arm.predict(arm, encode_b1(t.x_test)) == t.y_test).mean()) for t in tasks]
    assert out["R"][-1] == want
    assert not out["over_budget"]


def test_control_is_the_harness_replay_learner_on_reduced_inputs():
    tasks, _, _ = make_tasks("split")
    _, out, arm = run_round4.run_control(tasks, 0, base_cfg=CFG, memory=M_TEST)
    reduced = [dataclasses.replace(t, x_train=encode_b1(t.x_train), x_test=encode_b1(t.x_test)) for t in tasks]
    holder = {}

    def factory(c, rng, ledger):
        holder["arm"] = Replay(c, rng, ledger, capacity=arm.capacity)
        return holder["arm"]

    ARMS["plain_replay_for_test"] = factory
    try:
        _, plain = run_dev.run_one(reduced, "plain_replay_for_test", M_TEST, 0, CFG)
    finally:
        ARMS.pop("plain_replay_for_test")
    assert state_equal(arm.model.state_dict(), holder["arm"].model.state_dict())
    assert out["R"] == plain["R"] and out["units_used_per_task"] == plain["units_used_per_task"]
    assert np.array_equal(arm.bx[: arm.filled], holder["arm"].bx[: arm.filled])


def test_control_has_more_replay_slots_than_the_charged_variant():
    tasks, tagged, _, n_images = tagged_setup("split")
    _, _, control = run_round4.run_control(tasks, 0, base_cfg=CFG, memory=M_TEST)
    _, _, variant = run_charged(tagged, n_images)
    assert control.capacity > variant.capacity


# --- section C: wider inputs and the CIFAR-10 loader --------------------------------------------
def narrow(tasks, d):
    return [dataclasses.replace(t, x_train=t.x_train[:, :d], x_pool=t.x_pool[:, :d], x_test=t.x_test[:, :d]) for t in tasks]


def wide(tasks, d):
    def w(x):
        return np.tile(x, (1, d // x.shape[1] + 1))[:, :d]

    return [dataclasses.replace(t, x_train=w(t.x_train), x_pool=w(t.x_pool), x_test=w(t.x_test)) for t in tasks]


@pytest.mark.parametrize("d", [48, 50])
def test_packed_rows_of_any_width(d):
    rng = np.random.default_rng(0)
    rows = encode_b1(rng.integers(0, 256, size=(5, d)).astype(np.uint8))
    buf = PackedRows(5, d)
    assert buf.data.shape == (5, (d + 7) // 8) and b1_bytes(d) == (d + 7) // 8 + 1
    for i, r in enumerate(rows):
        buf[i] = r
    assert np.array_equal(buf[:], rows) and np.array_equal(unpack_b1(pack_b1(rows), d), rows)
    with pytest.raises(ValueError):
        buf[0] = rows[0][: d - 1]


def test_wider_inputs_get_a_wider_model_and_a_budget_of_wider_examples():
    d = 48
    tasks, _, indices, n_images = tagged_setup("split")
    tagged = run_round3.tag_tasks(narrow(tasks, d), indices, n_images)
    # the round-3 recipe on raw inputs
    _, raw_out, raw = run_round4.run_variant(tagged, n_images, "u8", 10, d + 1, 0, base_cfg=CFG, memory=M_TEST, input_dim=d)
    assert raw.model[0].in_features == d and raw.bx.shape == (M_TEST - 10 * N_TASKS, d)
    assert raw_out["memory_bytes"] == M_TEST * (d + 1) == raw.bytes_budget
    # the charged 1-bit variant
    _, out, arm = run_round4.run_variant(tagged, n_images, "b1", A, b1_bytes(d), 0, base_cfg=CFG, memory=M_TEST,
                                         charged=True, input_dim=d)
    stored = b1_bytes(d)
    assert stored == 7 and arm.capacity == charged_capacity(M_TEST * (d + 1), A, stored)
    assert arm.bx.data.shape == (arm.capacity, 6) and arm.model[0].in_features == d
    used = out["arm_extra"]["bytes"]
    assert used["total"] <= used["budget"] == M_TEST * (d + 1) and all(used["held"][k] <= used[k] for k in used["held"])
    assert out["arm_extra"]["input_dim"] == d
    score = S.score_run(json.loads(json.dumps(out)), "cp", "pooled_cp")
    assert 0.0 <= score["F1"] <= 1.0
    # the control
    _, c_out, control = run_round4.run_control(narrow(tasks, d), 0, base_cfg=CFG, memory=M_TEST, input_dim=d)
    assert control.capacity == (M_TEST * (d + 1)) // stored and control.model[0].in_features == d
    assert c_out["memory_bytes"] <= M_TEST * (d + 1)


def test_default_width_leaves_the_mnist_model_and_config_untouched():
    _, tagged, _, n_images = tagged_setup("split")
    cfg, out, arm = run_round4.run_variant(tagged, n_images, "b1", A, 99, 0, base_cfg=CFG, memory=M_TEST)
    assert "r4_charged" not in cfg and "r4_input_dim" not in cfg and arm.model[0].in_features == 784
    assert "charged" not in out["arm_extra"] and set(out["arm_extra"]["bytes"]) == {
        "replay", "audit", "total", "budget", "replay_pixel_bytes_held"}


def _fake_archive(tmp_path, per_batch=40, seed=0):
    """A tiny file in the layout of cifar-10-binary.tar.gz, and the loader constants that match it."""
    rng = np.random.default_rng(seed)
    root = tmp_path / "CIFAR10"
    root.mkdir()
    path = root / "cifar-10-binary.tar.gz"
    files = {}
    with tarfile.open(path, "w:gz") as tar:
        for name in data_cifar.TRAIN_FILES + [data_cifar.TEST_FILE, "batches.meta.txt"]:
            if name.endswith(".bin"):
                rec = rng.integers(0, 256, size=(per_batch, data_cifar.RECORD_BYTES)).astype(np.uint8)
                rec[:, 0] = np.arange(per_batch) % 10
                blob = rec.tobytes()
                files[name] = rec
            else:
                blob = b"airplane\n"
            info = tarfile.TarInfo(f"cifar-10-batches-bin/{name}")
            info.size = len(blob)
            tar.addfile(info, io.BytesIO(blob))
    raw = path.read_bytes()
    consts = {"ARCHIVE_BYTES": len(raw), "ARCHIVE_MD5": hashlib.md5(raw).hexdigest(),
              "ARCHIVE_SHA256": hashlib.sha256(raw).hexdigest()}
    return path, files, consts


def test_cifar_loader_reads_records_as_bytes_and_splits_like_split_mnist(tmp_path, monkeypatch):
    path, files, consts = _fake_archive(tmp_path)
    for k, v in consts.items():
        monkeypatch.setattr(data_cifar, k, v)
    xtr, ytr, xte, yte = data_cifar.load_cifar10(str(tmp_path))
    want = np.concatenate([files[n] for n in data_cifar.TRAIN_FILES])
    assert np.array_equal(xtr, want[:, 1:]) and np.array_equal(ytr, want[:, 0]) and xtr.dtype == np.uint8
    assert np.array_equal(xte, files[data_cifar.TEST_FILE][:, 1:]) and xtr.shape[1] == 3072 == data_cifar.INPUT_DIM
    tasks, indices, n_images = data_cifar.split_cifar10(str(tmp_path))
    assert n_images == len(ytr) and [t.classes for t in tasks] == data_cifar.PAIRS and len(tasks) == 5
    seen = []
    for t, (task, (tr, po)) in enumerate(zip(tasks, indices)):
        a, b = task.classes
        members = np.flatnonzero((ytr == a) | (ytr == b))
        assert len(po) == int(round(data.HELDOUT_FRACTION * len(members))) and len(tr) + len(po) == len(members)
        assert not np.intersect1d(tr, po).size and np.array_equal(np.sort(np.concatenate([tr, po])), members)
        assert np.array_equal(task.x_train, xtr[tr]) and np.array_equal(task.y_train, ytr[tr])
        assert np.array_equal(task.x_pool, xtr[po]) and np.array_equal(task.y_pool, ytr[po])
        assert set(np.unique(task.y_test)) <= {a, b} and len(task.y_test) == int(((yte == a) | (yte == b)).sum())
        seen.append(members)
    assert len(np.unique(np.concatenate(seen))) == len(ytr), "every image belongs to exactly one task"
    again, again_idx, _ = data_cifar.split_cifar10(str(tmp_path))
    assert all(np.array_equal(i[1], j[1]) for i, j in zip(indices, again_idx)), "the split does not depend on a run seed"


def test_cifar_loader_refuses_a_file_that_is_not_the_published_archive(tmp_path, monkeypatch):
    with pytest.raises(FileNotFoundError):
        data_cifar.load_cifar10(str(tmp_path))
    path, _, consts = _fake_archive(tmp_path)
    with pytest.raises(ValueError):  # the real constants do not match a made-up file
        data_cifar.load_cifar10(str(tmp_path))
    for k, v in consts.items():
        monkeypatch.setattr(data_cifar, k, v)
    data_cifar.load_cifar10(str(tmp_path))
    raw = bytearray(path.read_bytes())
    raw[len(raw) // 2] ^= 1
    path.write_bytes(bytes(raw))  # same size, one bit changed
    with pytest.raises(ValueError):
        data_cifar.load_cifar10(str(tmp_path))


REAL_CIFAR = os.path.join(os.path.dirname(HERE), "data")


@pytest.mark.skipif(not os.path.exists(os.path.join(REAL_CIFAR, data_cifar.ARCHIVE)), reason="CIFAR-10 is not on disk")
def test_the_real_cifar_archive_has_the_published_shape():
    tasks, indices, n_images = data_cifar.split_cifar10(REAL_CIFAR)
    assert n_images == 50_000 and len(tasks) == 5
    for task, (tr, po) in zip(tasks, indices):
        assert task.x_train.shape == (9_000, 3072) and task.x_pool.shape == (1_000, 3072) and task.x_test.shape == (2_000, 3072)
        assert task.x_train.dtype == np.uint8 and set(np.unique(task.y_train)) == set(task.classes)
        assert not np.intersect1d(tr, po).size
    assert data_cifar.CLASS_NAMES[tasks[0].classes[0]] == "airplane" and data_cifar.CLASS_NAMES[tasks[4].classes[1]] == "truck"


# --- the runner ---------------------------------------------------------------------------------
def _patch(monkeypatch, tmp_path, benchmark, *extra):
    tasks, indices, n_images = make_tasks("split")
    if benchmark == "split_cifar10":
        tasks = wide(tasks, 3072)
        monkeypatch.setattr(data_cifar, "split_cifar10", lambda root: (tasks, indices, n_images))
    monkeypatch.setattr(data, "load_benchmark", lambda name, root: tasks)
    monkeypatch.setattr(run_round3, "source_indices", lambda b, r, t: (indices, n_images))
    monkeypatch.setattr(run_dev, "DEFAULT_CFG", CFG)
    monkeypatch.setattr(run_dev, "git_rev", lambda: "test")
    monkeypatch.setattr(sys, "argv", ["run_round4.py", "--benchmark", benchmark, "--out", str(tmp_path), "--threads", "1", *extra])


def test_runner_writes_a_charged_record_with_the_addendum_hash(monkeypatch, tmp_path):
    _patch(monkeypatch, tmp_path, "split", "--codec", "b1", "--audit", "40", "--replay-bytes", "99", "--charged", "--seeds", "0")
    run_round4.main()
    rec = json.load(open(tmp_path / "runs" / "b1_a40_r99_charged" / "split" / "s0.json"))
    assert rec["config"]["r4_charged"] is True and rec["arm_extra"]["charged"] is True
    here = os.path.dirname(run_round4.__file__)
    assert rec["addendum_sha256"] == run_round4.file_sha256(os.path.join(here, "results", "round4", run_round4.ADDENDUM))
    assert rec["addendum_sha256"] is not None and rec["memory_bytes"] <= 2000 * 785
    assert rec["audit_examples_with_reduced_input_twin_in_own_training_data"] >= 0
    assert S.score_run(rec, "cp", "pooled_cp")["F1"] >= 0.0


def test_runner_writes_a_control_record(monkeypatch, tmp_path):
    _patch(monkeypatch, tmp_path, "split", "--control", "--seeds", "0")
    run_round4.main()
    rec = json.load(open(tmp_path / "control" / "b1_r99" / "split" / "s0.json"))
    assert rec["what"] == "control/b1_r99" and rec["arm_extra"]["certifies"] == "nothing"
    assert rec["arm_extra"]["replay_capacity"] == 1_570_000 // 99 and rec["memory_bytes"] <= 1_570_000
    assert "acc" in rec and "R" in rec and "wall_seconds" in rec and rec["heldout"] is False


@pytest.mark.parametrize("extra", [("--control", "--audit", "10"), ("--control", "--charged"), ("--control", "--baseline", "r3")])
def test_control_takes_no_audit_no_charging_and_no_baseline(monkeypatch, tmp_path, extra):
    _patch(monkeypatch, tmp_path, "split", *extra, "--seeds", "0")
    with pytest.raises(SystemExit):
        run_round4.main()
    assert not any(tmp_path.iterdir())


def test_runner_on_split_cifar10_uses_3072_inputs_and_a_budget_of_3073_byte_examples(monkeypatch, tmp_path):
    _patch(monkeypatch, tmp_path, "split_cifar10", "--codec", "b1", "--audit", "40", "--replay-bytes", "385", "--charged", "--seeds", "0")
    run_round4.main()
    rec = json.load(open(tmp_path / "runs" / "b1_a40_r385_charged" / "split_cifar10" / "s0.json"))
    assert rec["config"]["r4_input_dim"] == 3072 and rec["arm_extra"]["input_dim"] == 3072
    used = rec["arm_extra"]["bytes"]
    assert used["budget"] == 2000 * 3073 and used["total"] <= used["budget"]
    assert rec["arm_extra"]["charged_bytes_per_replay_slot"] == 389
    # baseline (a) there: the round-3 recipe on raw inputs, by default at 3073 bytes per slot
    _patch(monkeypatch, tmp_path, "split_cifar10", "--codec", "u8", "--audit", "10", "--seeds", "0")
    run_round4.main()
    raw = json.load(open(tmp_path / "runs" / "u8_a10_r3073" / "split_cifar10" / "s0.json"))
    assert raw["arm_extra"]["replay_capacity"] == 2000 - 10 * N_TASKS and raw["memory_bytes"] == 2000 * 3073
    _patch(monkeypatch, tmp_path, "split_cifar10", "--control", "--seeds", "0")
    run_round4.main()
    control = json.load(open(tmp_path / "control" / "b1_r385" / "split_cifar10" / "s0.json"))
    assert control["arm_extra"]["replay_capacity"] == (2000 * 3073) // 385


@pytest.mark.parametrize("baseline", ["r3", "lid"])
def test_runner_refuses_the_old_baseline_paths_on_split_cifar10(monkeypatch, tmp_path, baseline):
    _patch(monkeypatch, tmp_path, "split_cifar10", "--baseline", baseline, "--audit", "10", "--seeds", "0")
    with pytest.raises(SystemExit):
        run_round4.main()


@pytest.mark.parametrize("extra", [
    ("--baseline", "r3", "--audit", "10", "--charged"),
    ("--baseline", "r3", "--audit", "10", "--codec", "b1"),
    ("--baseline", "lid", "--replay-bytes", "99"),
    ("--control", "--codec", "b1"),
    ("--control", "--replay-bytes", "99"),
    ("--control", "--charged"),
    ("--control", "--audit", "10"),
])
def test_runner_refuses_flags_that_would_be_ignored(monkeypatch, tmp_path, extra):
    _patch(monkeypatch, tmp_path, "split", *extra, "--seeds", "0")
    with pytest.raises(SystemExit) as stop:
        run_round4.main()
    assert "--" in str(stop.value.code) and not any(tmp_path.iterdir())


def test_runner_still_refuses_held_out_seeds_for_the_new_paths(monkeypatch, tmp_path):
    for benchmark in ("split", "split_cifar10"):
        replay = "99" if benchmark == "split" else "385"
        for extra in (("--control",), ("--codec", "b1", "--audit", "40", "--replay-bytes", replay, "--charged"),
                      ("--codec", "u8", "--audit", "10")):
            for seeds in (("100",), ("0", "100"), ("5",), ("119",)):
                _patch(monkeypatch, tmp_path, benchmark, *extra, "--seeds", *seeds)
                with pytest.raises(SystemExit) as stop:
                    run_round4.main()
                assert "eld-out" in str(stop.value.code)
    assert not any(tmp_path.iterdir())


# --- the numbers the addendum reports, on made-up dev folders --------------------------------
# No benchmark data and no real run: records with chosen counts, so that every reported
# number can be worked out by hand here and compared with what the scoring code gives.
DEV_T = 3  # tasks in the made-up records: 6 floors per run, 2 old tasks


def _dev_record(counts, a, test, seed, slots=7, wall=1.0, acc_float=None):
    rec = fake_record(counts, a, test, wall)
    held = {"replay": 4, "audit": 3, "outcome_log": 2, "counts": 1}
    rec["arm_extra"].update(audit_per_task=a, replay_capacity=slots,
                            bytes={**held, "total": 10, "budget": 12, "replay_pixel_bytes_held": 3, "held": held,
                                   "of_which_ids": 2, "assertion_tables_not_charged": 5},
                            disjointness={"training_rows_checked": 10, "buffer_rows_checked": 20},
                            audit_examples_total=a * len(counts))
    rec.update(seed=seed, over_budget=False, acc_float=rec["acc"] if acc_float is None else acc_float, code_sha256="c",
               git_rev="g", python="3", torch="2", machine="m",
               audit_examples_whose_image_was_trained_in_another_task=0,
               audit_examples_with_pixel_twin_in_own_training_data=0)
    return rec


def _f1(counts, a):
    return float(np.mean([clopper_pearson_lb(k, a, 0.05 / 6) for k in counts[: DEV_T - 1]]))


def _f2(counts, a):
    return float(clopper_pearson_lb(sum(counts[: DEV_T - 1]), a * (DEV_T - 1), 0.05))


def _variant_counts(seed):
    return [560 + 4 * seed, 570 - seed, 590]


def _variant_test(seed):
    return [0.97 - 0.01 * seed, 0.96, 0.99]


CIFAR_COUNTS = {  # (audit size, seed) -> counts; chosen so that the best size differs by claim
    50: lambda seed: [50, 50 - (seed % 2), 49],
    100: lambda seed: [93 + seed, 92, 99],
    200: lambda seed: [196, 197 - 20 * (seed == 4), 199],
}
CONTROL_LAST_ROW = lambda seed: [0.99, 0.98 + 0.002 * seed, 0.50]  # noqa: E731  (the last task is not an old task)


def _write_dev(root):
    def put(folder, b, seed, rec):
        d = root / folder / b
        d.mkdir(parents=True, exist_ok=True)
        (d / f"s{seed}.json").write_text(json.dumps(rec))

    for seed in S.SEEDS:
        for b in S.ALL_BENCHMARKS:
            put(f"runs/{S.VARIANT_RUN[b]}", b, seed, _dev_record(_variant_counts(seed), 600, _variant_test(seed), seed, slots=11,
                                                                 acc_float=float(np.mean(_variant_test(seed))) + 0.001))
            row = CONTROL_LAST_ROW(seed)
            put(f"control/{S.CONTROL_RUN[b]}", b, seed, {
                "R": [[None] * DEV_T] * (DEV_T - 1) + [row], "acc": float(np.mean(row)), "wall_seconds": 0.5, "seed": seed,
                "over_budget": False, "code_sha256": "c",
                "arm_extra": {"replay_capacity": 13, "bytes": {"replay": 11, "audit": 0, "total": 11, "budget": 12, "held": {"replay": 11}}}})
        for a, counts in CIFAR_COUNTS.items():
            put("runs/" + S.CIFAR_A_RUN.format(a=a), "split_cifar10", seed, _dev_record(counts(seed), a, [0.9, 0.9, 0.9], seed))
    # baseline (a) on the two MNIST benchmarks, in the form baseline_a() returns it
    easy = {"F1": [0.80, 0.81, 0.82, 0.83, 0.84], "F2": [0.85, 0.85, 0.86, 0.86, 0.87]}
    hard = {"F1": [0.870, 0.880, 0.875, 0.872, 0.878], "F2": [0.955, 0.950, 0.952, 0.951, 0.957]}

    def cell(per_seed):
        return {"F1": float(np.mean(per_seed["F1"])), "F2": float(np.mean(per_seed["F2"])), "per_seed": per_seed,
                "F1_range": [min(per_seed["F1"]), max(per_seed["F1"])], "F2_range": [min(per_seed["F2"]), max(per_seed["F2"])],
                "test_old": 0.9, "acc": 0.9, "wall": 1.0, "runs_with_floor_above_test": 0, "runs_with_f2_above_test": 0}

    return {"split": {"best": {1: 200, 2: 50}, "cells": {200: cell(easy), 50: cell(easy)}},
            "permuted": {"best": {1: 100, 2: 50}, "cells": {100: cell(hard), 50: cell(hard)}}}


def test_paired_differences_use_the_sample_standard_error():
    d = S.paired([3.0, 5.0, 10.0], [1.0, 1.0, 1.0])
    assert d["per_seed"] == [2.0, 4.0, 9.0] and d["mean"] == pytest.approx(5.0)
    assert d["se"] == pytest.approx(np.sqrt(13.0 / 3.0)), "sample variance (n - 1), divided by n"
    assert S.paired([1.0, 2.0], [2.0, 4.0])["per_seed"] == [-1.0, -2.0], "first minus second"
    assert np.isnan(S.paired([1.0], [0.0])["se"])


def test_baseline_a_on_cifar_is_the_best_of_the_three_sizes_by_mean_over_seeds_per_claim(tmp_path):
    assert S.baseline_a_cifar(str(tmp_path)) is None
    _write_dev(tmp_path)
    got = S.baseline_a_cifar(str(tmp_path))
    f1 = {a: float(np.mean([_f1(c(s), a) for s in S.SEEDS])) for a, c in CIFAR_COUNTS.items()}
    f2 = {a: float(np.mean([_f2(c(s), a) for s in S.SEEDS])) for a, c in CIFAR_COUNTS.items()}
    best1, best2 = max(f1, key=f1.get), max(f2, key=f2.get)
    assert best1 != best2 and best1 != min(f1, key=f1.get) and best2 != min(f2, key=f2.get), "the made-up counts must tell best from worst"
    assert got["best"] == {1: best1, 2: best2}
    assert got["F1"] == pytest.approx(f1[best1]) and got["F2"] == pytest.approx(f2[best2])
    for a in S.CIFAR_A_SIZES:
        assert got["cells"][a]["F1"] == pytest.approx(f1[a]) and got["cells"][a]["F2"] == pytest.approx(f2[a])
        assert got["cells"][a]["per_seed"]["F1"] == pytest.approx([_f1(CIFAR_COUNTS[a](s), a) for s in S.SEEDS])
    # one size is best on the mean without being best on every seed
    assert any(_f1(CIFAR_COUNTS[best1](s), best1) < max(_f1(CIFAR_COUNTS[a](s), a) for a in CIFAR_COUNTS if a != best1) for s in S.SEEDS)
    # an incomplete size gives no baseline at all
    os.remove(tmp_path / "runs" / S.CIFAR_A_RUN.format(a=100) / "split_cifar10" / "s3.json")
    assert S.baseline_a_cifar(str(tmp_path)) is None


def test_addendum_margins_costs_and_rules_are_what_the_records_say(tmp_path, capsys):
    A = _write_dev(tmp_path)
    add = S.addendum_facts("unused", str(tmp_path), A)["benchmarks"]
    vf1 = [_f1(_variant_counts(s), 600) for s in S.SEEDS]
    vf2 = [_f2(_variant_counts(s), 600) for s in S.SEEDS]
    cifar = S.baseline_a_cifar(str(tmp_path))
    for b in S.ALL_BENCHMARKS:
        res = add[b]
        assert res["variant"]["F1"] == pytest.approx(np.mean(vf1)) and res["variant"]["F2"] == pytest.approx(np.mean(vf2))
        assert res["variant"]["replay_slots"] == 11 and res["control"]["replay_slots"] == 13
        for claim, key, mine in ((1, "F1", vf1), (2, "F2", vf2)):
            if b in S.BENCHMARKS:
                base = A[b]["cells"][A[b]["best"][claim]]["per_seed"][key]
                assert res["a"][claim]["audit_per_task"] == A[b]["best"][claim]
            else:
                size = cifar["best"][claim]
                base = cifar["cells"][size]["per_seed"][key]
                assert res["a"][claim]["audit_per_task"] == size
            d = [100 * (x - y) for x, y in zip(mine, base)]  # variant minus baseline, in points
            m = res[f"margin{claim}"]
            assert m["per_seed"] == pytest.approx(d) and m["mean"] == pytest.approx(np.mean(d))
            assert m["se"] == pytest.approx(np.std(d, ddof=1) / np.sqrt(5))
            assert m["met"] is bool(100 * (np.mean(mine) - np.mean(base)) >= 3.0)
        # cost of certification: control minus variant, over all tasks and over old tasks only
        control_acc = [float(np.mean(CONTROL_LAST_ROW(s))) for s in S.SEEDS]
        control_old = [float(np.mean(CONTROL_LAST_ROW(s)[: DEV_T - 1])) for s in S.SEEDS]
        variant_acc = [float(np.mean(_variant_test(s))) for s in S.SEEDS]
        variant_old = [float(np.mean(_variant_test(s)[: DEV_T - 1])) for s in S.SEEDS]
        assert res["control"]["test_old"] == pytest.approx(np.mean(control_old)), "old tasks only: the last task is left out"
        assert res["control"]["acc"] == pytest.approx(np.mean(control_acc))
        for key, c, v in (("acc", control_acc, variant_acc), ("test_old", control_old, variant_old)):
            d = [100 * (x - y) for x, y in zip(c, v)]
            assert res[f"cost_{key}"]["per_seed"] == pytest.approx(d) and res[f"cost_{key}"]["mean"] == pytest.approx(np.mean(d))
            assert res[f"cost_{key}"]["se"] == pytest.approx(np.std(d, ddof=1) / np.sqrt(5))
        assert res["cost_acc"]["mean"] < 0 < res["cost_test_old"]["mean"], "the made-up control is worse over all tasks and better on old ones"
        assert res["integer_inference_cost"] == pytest.approx(0.1)
    # the made-up baselines make the rule come out both ways, so a constant answer cannot pass
    assert add["split"]["margin1"]["met"] is True and add["permuted"]["margin2"]["met"] is False
    assert add["split"]["margin1"]["mean"] > 3.0 > add["permuted"]["margin2"]["mean"]
    S.print_addendum({"baseline_b_reproduced": False, "benchmarks": add})
    text = capsys.readouterr().out
    assert "not met" in text and "Split CIFAR-10" in text and "uncertified control" in text
