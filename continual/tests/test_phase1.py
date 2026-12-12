"""Phase 1 harness tests: no download, seconds on a laptop."""
from __future__ import annotations

import os
import sys

import numpy as np
import pytest
import torch
import torch.nn.functional as F

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "phase1"))

import augment  # noqa: E402
import data_c100  # noqa: E402
import run  # noqa: E402
from budget import Ledger, standard_budget  # noqa: E402
from methods import Learner, ReservoirBuffer, ace_mask  # noqa: E402
from representations import FeatureRep, ImageRep, Quantizer  # noqa: E402


def fake_labels():
    rng = np.random.default_rng(0)
    return rng.permutation(np.repeat(np.arange(100), 500))


# --- data -----------------------------------------------------------------------------
def test_parse_records():
    rng = np.random.default_rng(1)
    n = 7
    rec = np.zeros((n, data_c100.RECORD_BYTES), dtype=np.uint8)
    rec[:, 0] = rng.integers(0, 20, n)
    rec[:, 1] = rng.integers(0, 100, n)
    rec[:, 2:] = rng.integers(0, 256, (n, 3072))
    x, y = data_c100.parse_records(rec.reshape(-1), "t")
    assert (x == rec[:, 2:]).all() and (y == rec[:, 1]).all()
    with pytest.raises(ValueError):
        data_c100.parse_records(rec.reshape(-1)[:-1], "t")
    bad = rec.copy()
    bad[0, 1] = 100
    with pytest.raises(ValueError):
        data_c100.parse_records(bad.reshape(-1), "t")


def test_roles_disjoint_and_sized():
    y = fake_labels()
    r = data_c100.role_indices(y)
    assert len(r["audit"]) == 100 * data_c100.AUDIT_PER_CLASS
    assert len(r["val"]) == 100 * data_c100.VAL_PER_CLASS
    assert len(r["train"]) == 50_000 - len(r["audit"]) - len(r["val"])
    for c in (0, 57, 99):
        assert (y[r["audit"]] == c).sum() == data_c100.AUDIT_PER_CLASS
    # fixed by the declared seed: same labels, same roles
    r2 = data_c100.role_indices(y)
    assert all((r[k] == r2[k]).all() for k in r)


def test_dev_roles_never_touch_audit_pool():
    y = fake_labels()
    x = np.arange(50_000, dtype=np.int64)[:, None].repeat(1, 1)  # pixel = image index
    xte, yte = np.zeros((10_000, 1), dtype=np.int64), np.repeat(np.arange(100), 100)
    audit = set(data_c100.role_indices(y)["audit"])
    for role in ("dev", "dev_test"):
        tasks = data_c100.build_tasks(x, y, xte, yte, role)
        seen = set(np.concatenate([t.x_train[:, 0] for t in tasks]))
        if role == "dev":
            seen |= set(np.concatenate([t.x_eval[:, 0] for t in tasks]))
        assert not seen & audit
        assert all(t.x_audit is None for t in tasks)


def test_confirmatory_refused_without_lock(tmp_path, monkeypatch):
    monkeypatch.setattr(data_c100, "PREREG_PATH", str(tmp_path / "PREREG_PHASE1.md"))
    y = fake_labels()
    x = np.zeros((50_000, 1), dtype=np.uint8)
    with pytest.raises(PermissionError):
        data_c100.build_tasks(x, y, x[:10_000], y[:10_000], "confirmatory")
    (tmp_path / "PREREG_PHASE1.md").write_text("STATUS: DRAFT\n")
    assert not data_c100.prereg_locked(str(tmp_path / "PREREG_PHASE1.md"))


def test_task_classes():
    assert data_c100.task_classes(0) == tuple(range(10))
    assert data_c100.task_classes(9) == tuple(range(90, 100))


# --- augmentation ---------------------------------------------------------------------
def test_crop_flip_matches_torchvision():
    tvf = pytest.importorskip("torchvision.transforms.functional")
    g = torch.Generator().manual_seed(0)
    x = torch.rand(6, 3, 32, 32, generator=g)
    oy = torch.tensor([0, 8, 3, 4, 7, 1])
    ox = torch.tensor([8, 0, 5, 4, 2, 6])
    flip = torch.tensor([False, True, True, False, True, False])
    out = augment.crop_flip(x, oy, ox, flip)
    for i in range(6):
        ref = tvf.crop(tvf.pad(x[i], [4, 4, 4, 4], fill=0), int(oy[i]), int(ox[i]), 32, 32)
        if flip[i]:
            ref = tvf.hflip(ref)
        assert torch.equal(out[i], ref)


def test_uint8_layout_is_cifar_planes():
    x = torch.zeros(1, 3072, dtype=torch.uint8)
    x[0, 1024] = 255  # first green pixel
    f = augment.to_float(x)
    assert f[0, 1, 0, 0] == 1 and f.sum() == 1


# --- buffer ---------------------------------------------------------------------------
def test_reservoir_matches_sequential_semantics():
    buf = ReservoirBuffer(5, seed=3, device="cpu")
    ref_rng = np.random.default_rng([3, 7])
    ref = [None] * 5
    seen = 0
    for b in range(10):
        x = torch.arange(b * 4, b * 4 + 4).view(4, 1)
        buf.add(x, x.view(-1))
        for v in x.view(-1).tolist():
            if seen < 5:
                ref[seen] = v
            else:
                r = int(ref_rng.integers(0, seen + 1))
                if r < 5:
                    ref[r] = v
            seen += 1
    assert buf.x.view(-1).tolist() == ref and len(buf) == 5


def test_reservoir_is_uniform():
    counts = np.zeros(200)
    for s in range(300):
        buf = ReservoirBuffer(20, seed=s, device="cpu")
        for b in range(0, 200, 10):
            x = torch.arange(b, b + 10).view(10, 1)
            buf.add(x, x.view(-1))
        counts[buf.y.numpy()] += 1
    # each item kept with probability 0.1: 30 expected per item over 300 runs
    early, late = counts[:100].mean(), counts[100:].mean()
    assert abs(early - 30) < 3 and abs(late - 30) < 3


def test_sample_without_replacement():
    buf = ReservoirBuffer(10, seed=0, device="cpu")
    x = torch.arange(10).view(10, 1)
    buf.add(x, x.view(-1))
    bx, _, _ = buf.sample(32)
    assert len(bx) == 10 and len(set(bx.view(-1).tolist())) == 10


# --- methods --------------------------------------------------------------------------
def test_ace_mask_matches_mammoth_2022():
    present = torch.tensor([12, 15])
    m = ace_mask(present, seen_max=19, num_classes=100, batch=2, device="cpu")[0]
    ref = torch.zeros(100, dtype=torch.bool)
    ref[[12, 15]] = True
    ref[19:] = True
    assert torch.equal(m, ref)
    m = ace_mask(present, seen_max=99, num_classes=100, batch=1, device="cpu")[0]
    ref = torch.zeros(100, dtype=torch.bool)
    ref[[12, 15]] = True
    assert torch.equal(m, ref)


class _IdRep:
    def stream(self, x):
        return x.float()

    def replay(self, s):
        return s.float()

    def store(self, x):
        return x


def test_derpp_loss_composition():
    torch.manual_seed(0)
    net = torch.nn.Linear(4, 6)
    buf = ReservoirBuffer(8, seed=0, device="cpu")
    bx = torch.randn(8, 4)
    by = torch.randint(0, 6, (8,))
    bl = torch.randn(8, 6)
    buf.add(bx, by, bl)
    cfg = {"minibatch_size": 8, "alpha": 0.3, "beta": 0.7}
    learner = Learner("derpp", net, _IdRep(), cfg, buf, 6)
    x, y = torch.randn(3, 4), torch.tensor([0, 1, 2])
    # with minibatch == buffer size both replay draws are the whole buffer (in some order)
    expect = F.cross_entropy(net(x), y) + 0.3 * F.mse_loss(net(bx), bl) + 0.7 * F.cross_entropy(net(bx), by)
    opt = torch.optim.SGD(net.parameters(), lr=0.0)
    got = learner.observe(opt, x, y)
    assert abs(got - float(expect)) < 1e-5


def test_er_ace_no_mask_on_first_task():
    torch.manual_seed(0)
    net = torch.nn.Linear(4, 20)
    learner = Learner("er_ace", net, _IdRep(), {"minibatch_size": 4}, ReservoirBuffer(4, 0, "cpu"), 20)
    x, y = torch.randn(3, 4), torch.tensor([0, 1, 1])
    expect = F.cross_entropy(net(x), y)
    got = learner.observe(torch.optim.SGD(net.parameters(), lr=0.0), x, y)
    assert abs(got - float(expect)) < 1e-6


# --- budget and representations -------------------------------------------------------
def test_ledger_charges_logits_and_overheads():
    led = Ledger()
    led.add_items("img", 500, 3072)
    led.add_items("lab", 500, 1)
    led.add_items("logits", 500, 400)
    led.add_fixed("q", 4096)
    led.report("model", 44_000_000)
    assert led.charged() == 500 * 3473 + 4096
    assert standard_budget(500) == 500 * 3073


@pytest.mark.parametrize("kind,bpi", [("fp32", 2048), ("fp16", 1024), ("int8", 512), ("int4", 256), ("bit1", 64)])
def test_quantizer_bytes_and_roundtrip(kind, bpi):
    q = Quantizer(kind, 512)
    z = torch.randn(1000, 512).relu()
    if not q.fitted:
        q.fit(z)
        with pytest.raises(RuntimeError):
            q.fit(z)
    assert q.bytes_per_item() == bpi
    err = (q.decode(q.encode(z)) - z).abs().mean().item()
    assert err < {"fp32": 1e-7, "fp16": 1e-3, "int8": 0.02, "int4": 0.2, "bit1": 1.0}[kind]


def test_feature_rep_matched_inference():
    enc = torch.nn.Sequential(torch.nn.Flatten(), torch.nn.Linear(3072, 16))
    q = Quantizer("int8", 16)
    rep = FeatureRep(enc, q, seed=0, device="cpu")
    x = torch.randint(0, 256, (10, 3072), dtype=torch.uint8)
    q.fit(rep._feat(augment.plain(x)))
    # the deployed system's input on x equals the decoded stored code of x
    assert torch.equal(rep.eval(x), rep.replay(rep.store(x)))


# --- runner ---------------------------------------------------------------------------
@pytest.mark.parametrize("method,buffer", [("sgd", 0), ("derpp", 40), ("er_ace", 40), ("er", 40)])
def test_run_smoke_cpu(tmp_path, method, buffer):
    r = run.main(["--method", method, "--buffer", str(buffer), "--seed", "0", "--synthetic", "--device", "cpu",
                  "--max-steps-per-task", "2", "--out", str(tmp_path)])
    assert r["smoke"] and r["steps"] == 20
    acc = np.array(r["acc_cil"])
    assert np.isnan(acc[0, 1:]).all() and not np.isnan(acc[9]).any()
    if method == "derpp":
        assert r["ledger"]["items"]["buffer_logits_fp32"]["bytes_each"] == 400


@pytest.mark.skipif(not torch.backends.mps.is_available(), reason="no MPS")
def test_run_smoke_mps(tmp_path):
    r = run.main(["--method", "derpp", "--buffer", "40", "--seed", "0", "--synthetic", "--device", "mps",
                  "--max-steps-per-task", "2", "--out", str(tmp_path)])
    assert r["device"] == "mps"


def test_heldout_seed_refused(tmp_path, monkeypatch):
    monkeypatch.setattr(data_c100, "PREREG_PATH", str(tmp_path / "nope.md"))
    with pytest.raises(SystemExit):
        run.main(["--method", "sgd", "--seed", "100", "--synthetic", "--device", "cpu", "--out", str(tmp_path)])


# --- audited arms (track A) -----------------------------------------------------------
def test_budget_sets_capacity_and_ledger_fits(tmp_path):
    B = 2000 * 3073
    r = run.main(["--method", "derpp", "--budget-bytes", str(B), "--audit-per-task", "50", "--seed", "0",
                  "--synthetic", "--device", "cpu", "--max-steps-per-task", "1", "--out", str(tmp_path),
                  "--save-correct"])
    assert r["buffer_examples"] == (B - 10 * 50 * 3073 - 8) // 3473
    assert r["ledger"]["charged_bytes"] <= B
    assert r["ledger"]["items"]["audit_images"]["count"] == 500
    r2 = run.main(["--method", "er_ace", "--budget-bytes", str(B), "--audit-per-task", "50", "--seed", "0",
                   "--synthetic", "--device", "cpu", "--max-steps-per-task", "1", "--out", str(tmp_path)])
    assert r2["buffer_examples"] == (B - 10 * 50 * 3073 - 8) // 3073 > r["buffer_examples"]
    z = np.load(str(tmp_path / "smoke" / f"derpp_m{r['buffer_examples']}_B{B}_a50_s0_correct.npz"))
    assert z["after9_task0"].shape == (50,) and "after0_task1" not in z


def test_floors_scoring():
    import floors
    from gate import clopper_pearson_lb

    T, n, a = 3, 200, 80
    rng = np.random.default_rng(0)
    correct = {f"after{k}_task{j}": rng.random(n) < 0.7 for k in range(T) for j in range(k + 1)}
    s = floors.score(correct, seed=5, a=a, T=T)
    ia = floors.audit_index(5, 1, n, a)
    assert len(set(ia)) == a
    c = correct["after2_task1"]
    assert abs(s["floors"][2][1] - clopper_pearson_lb(int(c[ia].sum()), a, 0.05 / 6)) < 1e-12
    assert s["floors"][2][1] < c[ia].mean()
    assert abs(s["F1"] - 100 * np.mean(s["floors"][2][:2])) < 1e-9
    # audit sets differ by task and by seed, and do not depend on the outcomes
    assert set(floors.audit_index(5, 0, n, a)) != set(ia) != set(floors.audit_index(6, 1, n, a))


def test_floor_coverage_simulation():
    """All floors of a run below the true accuracy at least 95% of the time (here: far more,
    since Bonferroni over 55 is conservative)."""
    from gate import clopper_pearson_lb

    rng = np.random.default_rng(1)
    p, n, N, bad = 0.45, 100, 55, 0
    for _ in range(400):
        k = rng.binomial(n, p, size=N)
        if any(clopper_pearson_lb(int(x), n, 0.05 / N) > p for x in k):
            bad += 1
    assert bad / 400 <= 0.05


# --- confirmatory path (synthetic data only; the real audit pool is not read here) ------
def test_run_confirmatory_synthetic_floors(tmp_path):
    B = 400 * 3073
    r = run.main(["--method", "er_ace", "--budget-bytes", str(B), "--audit-per-task", "20", "--seed", "0",
                  "--synthetic", "--role", "confirmatory", "--device", "cpu", "--max-steps-per-task", "1",
                  "--out", str(tmp_path)])
    fl = r["floors"]
    assert fl["a"] == 20 and len(fl["floors"]) == 10
    assert r["ledger"]["items"]["audit_images"]["count"] == 200 and r["ledger"]["charged_bytes"] <= B
    z = np.load(str(tmp_path / "smoke" / f"er_ace_m{r['buffer_examples']}_B{B}_a20_s0_correct.npz"))
    assert z["after9_task3"].shape == (50,)  # outcomes on the (fake) audit pool, not the eval set
    r0 = run.main(["--method", "er_ace", "--budget-bytes", str(B), "--seed", "0", "--synthetic",
                   "--role", "confirmatory", "--device", "cpu", "--max-steps-per-task", "1", "--out", str(tmp_path)])
    assert r0["floors"] is None and r0["buffer_examples"] > r["buffer_examples"]
    with pytest.raises(SystemExit):
        run.main(["--method", "er_ace", "--budget-bytes", str(B), "--audit-per-task", "20", "--seed", "0",
                  "--synthetic", "--role", "confirmatory", "--device", "cpu", "--save-correct", "--out", str(tmp_path)])


def _fake_cache(root, d=16):
    import features

    rng = np.random.default_rng(0)
    ytr = np.repeat(np.arange(100), 500)[rng.permutation(50000)]
    yte = np.repeat(np.arange(100), 20)
    mu = rng.normal(size=(100, d)).astype(np.float32)
    f = lambda y: (mu[y] + 0.5 * rng.normal(size=(len(y), d))).astype(np.float32)  # noqa: E731
    p = features.cache_path(str(root), "imagenet", 0)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    np.savez(p, train=f(ytr), train_flip=f(ytr), test=f(yte), y_train=ytr, y_test=yte)
    return ytr


def test_track_b_confirmatory_on_fake_features(tmp_path, monkeypatch):
    import track_b

    ytr = _fake_cache(tmp_path)
    args = ["--encoder", "imagenet", "--quant", "int4", "--budget-bytes", "200000", "--seed", "100",
            "--role", "confirmatory", "--data-root", str(tmp_path), "--out", str(tmp_path), "--n-epochs", "1"]
    monkeypatch.setattr(data_c100, "PREREG_PATH", str(tmp_path / "nope.md"))
    with pytest.raises(SystemExit):
        track_b.main(args + ["--method", "ncm", "--audit-share", "0.25"])
    lock = tmp_path / "PREREG_PHASE1.md"
    lock.write_text("# x\n\nSTATUS: LOCKED\n")
    monkeypatch.setattr(data_c100, "PREREG_PATH", str(lock))
    tr, ho = track_b.split_roles(ytr, "confirmatory")
    r = data_c100.role_indices(ytr)
    assert set(ho) == set(r["audit"]) and not set(tr) & set(ho) and len(tr) == 45000
    res = track_b.main(args + ["--method", "ncm", "--audit-share", "0.25"])
    assert res["heldout_per_task"] == 500 and res["faa_test"] is not None
    assert res["floors"]["a"] == res["audit_per_task"] > 0
    assert res["ledger"]["charged_bytes"] <= 200000
    code = track_b.main(args + ["--method", "er_ace", "--audit-share", "0.25"])
    fp = track_b.main(args + ["--method", "er_ace", "--audit-share", "0.25", "--audit-store", "fp32"])
    assert code["audit_per_task"] > fp["audit_per_task"] > 0  # the lever: more audit items per byte
    assert code["audit_per_task"] == 500 and code["buffer_items"] > fp["buffer_items"]  # cap frees bytes for replay


def _b(enc, method, B, share, store, seed, faa, f1, floor=0.3, acc=0.5):
    fl = None if share == 0 else {"F1": f1, "floors": [[floor] * 10] * 10}
    return {"role": "confirmatory", "encoder": enc, "enc_seed": seed if enc == "task1" else 0, "method": method,
            "quant": "int4", "budget_bytes": B, "audit_share": share, "audit_store": store, "seed": seed,
            "faa_test": faa, "acc_test": [[acc] * 10] * 10, "floors": fl}


def _a(B, a, seed, faa, f1, floor=0.2, acc=0.4):
    return {"role": "confirmatory", "smoke": False, "method": "er_ace", "budget_bytes": B, "audit_per_task": a,
            "seed": seed, "faa_cil": faa, "acc_cil": [[acc] * 10] * 10,
            "floors": None if a == 0 else {"F1": f1, "floors": [[floor] * 10] * 10}}


def test_score_confirmatory_rules():
    import score_confirmatory as sc

    def build(b3_f1=40.0, bad_runs=0, a_f1_small=18.0, drop=()):
        b, a = {}, {}
        for s in sc.SEEDS:
            for enc in ("imagenet", "task1"):
                for B in (sc.B_SMALL, sc.B_LARGE):
                    rows = [_b(enc, "er_ace", B, 0.25, "code", s, 60.0, b3_f1, floor=0.9 if s - 100 < bad_runs else 0.3),
                            _b(enc, "er_ace", B, 0.25, "fp32", s, 60.0, 30.0),
                            _b(enc, "er_ace", B, 0.0, "code", s, 62.0, None),
                            _b(enc, "ncm", B, 0.25, "code", s, 57.0, 20.0)]
                    for r in rows:
                        k = (r["encoder"], r["method"], "int4", B, r["audit_share"], r["audit_store"], s)
                        if k[:6] + (None,) not in drop and (k[0], k[1], k[4], k[5], s) not in drop:
                            b[k] = r
            for B, (n, _, _) in sc.CLAIM_A.items():
                a[("er_ace", B, n, s)] = _a(B, n, s, 45.0, a_f1_small if B == sc.B_LARGE else 30.0)
                a[("er_ace", B, 0, s)] = _a(B, 0, s, 50.0 if B == sc.B_LARGE else 49.0, None)
        return b, a

    quiet = lambda *x: None  # noqa: E731
    # every value exactly at its threshold: lever 10.0, price 2.0, replay 3.0, A-price 5.0/4.0, F1 18/30
    r = sc.score(*build(), out=quiet)
    assert all(r.values()) and len(r) == 6
    # one hair under the lever threshold at the small budget fails claim B there, and only there
    r = sc.score(*build(b3_f1=39.99), out=quiet)
    assert r[("B", sc.B_SMALL)] is False and r[("B", sc.B_LARGE)] is True and r[("A", sc.B_LARGE)] is True
    # validity: 3 violating runs pass, 4 fail
    assert all(sc.score(*build(bad_runs=3), out=quiet).values())
    r = sc.score(*build(bad_runs=4), out=quiet)
    assert r[("B", sc.B_SMALL)] is False and r[("B-control", sc.B_LARGE)] is False and r[("A", sc.B_XL)] is True
    r = sc.score(*build(a_f1_small=17.99), out=quiet)
    assert r[("A", sc.B_LARGE)] is False and r[("A", sc.B_XL)] is True
    # a missing seed makes the cell incomplete, never a pass
    b, a = build()
    del b[("imagenet", "er_ace", "int4", sc.B_SMALL, 0.25, "code", 107)]
    del a[("er_ace", sc.B_XL, 0, 119)]
    r = sc.score(b, a, out=quiet)
    assert r[("B", sc.B_SMALL)] is None and r[("A", sc.B_XL)] is None and r[("B", sc.B_LARGE)] is True
