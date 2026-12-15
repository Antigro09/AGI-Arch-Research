"""Phase 2 harness tests: no download, synthetic data only."""
from __future__ import annotations

import io
import json
import os
import sys
import zipfile

import numpy as np
import pytest
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "phase2"))
sys.path.insert(0, os.path.join(HERE, "..", "phase1"))

import claims  # noqa: E402
import data_tiny  # noqa: E402
import encoders  # noqa: E402
import score_phase2  # noqa: E402
import track_b2  # noqa: E402
from representations import Quantizer  # noqa: E402


def jpeg_bytes(arr_hwc: np.ndarray, mode="RGB") -> bytes:
    from PIL import Image

    b = io.BytesIO()
    Image.fromarray(arr_hwc, mode=mode).save(b, format="PNG")  # lossless, so pixels can be compared
    return b.getvalue()


# --- data -----------------------------------------------------------------------------
def test_decode_layout_greyscale_and_size():
    rng = np.random.default_rng(0)
    a = rng.integers(0, 256, (64, 64, 3), dtype=np.uint8)
    x = data_tiny.decode_jpeg(jpeg_bytes(a))
    assert x.shape == (12288,) and (x.reshape(3, 64, 64) == a.transpose(2, 0, 1)).all()
    g = rng.integers(0, 256, (64, 64), dtype=np.uint8)
    xg = data_tiny.decode_jpeg(jpeg_bytes(g, "L")).reshape(3, 64, 64)
    assert (xg[0] == g).all() and (xg[1] == g).all() and (xg[2] == g).all()
    with pytest.raises(ValueError):
        data_tiny.decode_jpeg(jpeg_bytes(rng.integers(0, 256, (32, 32, 3), dtype=np.uint8)))


def test_parse_archive_small(monkeypatch):
    monkeypatch.setattr(data_tiny, "N_CLASSES", 3)
    monkeypatch.setattr(data_tiny, "TRAIN_PER_CLASS", 4)
    monkeypatch.setattr(data_tiny, "TEST_PER_CLASS", 2)
    wnids = ["n09", "n01", "n05"]  # sorted: n01 -> 0, n05 -> 1, n09 -> 2
    buf = io.BytesIO()
    r = "tiny-imagenet-200/"
    with zipfile.ZipFile(buf, "w") as z:
        z.writestr(r + "wnids.txt", "\n".join(wnids))
        for w in wnids:
            for k in range(4):
                z.writestr(f"{r}train/{w}/images/{w}_{k}.JPEG", jpeg_bytes(np.full((64, 64, 3), int(w[1:]) * 10 + k, np.uint8)))
        ann = []
        for i, w in enumerate(wnids * 2):
            z.writestr(f"{r}val/images/val_{i}.JPEG", jpeg_bytes(np.full((64, 64, 3), 200 + i, np.uint8)))
            ann.append(f"val_{i}.JPEG\t{w}\t0\t0\t63\t63")
        z.writestr(r + "val/val_annotations.txt", "\n".join(ann))
    with zipfile.ZipFile(buf) as z:
        xtr, ytr, xte, yte, ws = data_tiny.parse_archive(z)
    assert ws == ["n01", "n05", "n09"]
    assert list(ytr) == [0] * 4 + [1] * 4 + [2] * 4
    assert xtr[0, 0] == 10 and xtr[5, 0] == 51 and xtr[11, 0] == 93
    assert sorted(np.bincount(yte)) == [2, 2, 2]
    i = int(np.flatnonzero(xte[:, 0] == 200)[0])  # val_0 is n09
    assert yte[i] == 2


def fake_tiny_labels():
    return np.repeat(np.arange(200), 500)


def test_roles_disjoint_and_sized():
    y = fake_tiny_labels()
    r = data_tiny.role_indices(y)
    for k, n in (("audit", 50), ("val", 45), ("train", 405)):
        assert (np.bincount(y[r[k]], minlength=200) == n).all()
    assert data_tiny.role_indices(y)["audit"].tolist() == r["audit"].tolist()  # deterministic


def test_tiny_pool_differs_from_cifar_seed():
    import data_c100

    assert data_tiny.PHASE2_SEED != data_c100.PHASE1_SEED


def test_confirmatory_refused_without_lock(tmp_path, monkeypatch):
    monkeypatch.setattr(data_tiny, "PREREG_PATH", str(tmp_path / "PREREG_PHASE2.md"))
    with pytest.raises(PermissionError):
        track_b2.split_roles("tiny", fake_tiny_labels(), "confirmatory")
    (tmp_path / "PREREG_PHASE2.md").write_text("STATUS: LOCKED\n")
    monkeypatch.setattr(data_tiny, "ARCHIVE_SHA256", None)
    with pytest.raises(PermissionError):  # the archive hash must be pinned first
        track_b2.split_roles("tiny", fake_tiny_labels(), "confirmatory")
    monkeypatch.setattr(data_tiny, "ARCHIVE_SHA256", "x")
    tr, ho = track_b2.split_roles("tiny", fake_tiny_labels(), "confirmatory")
    assert len(tr) == 90_000 and len(ho) == 10_000 and not set(tr) & set(ho)


def test_dev_roles_never_touch_audit_pool():
    y = fake_tiny_labels()
    tr, ho = track_b2.split_roles("tiny", y, "dev")
    pool = set(data_tiny.role_indices(y)["audit"])
    assert not pool & set(tr) and not pool & set(ho)


def test_lock_state(tmp_path, monkeypatch):
    assert data_tiny.prereg_locked()  # locked by Anthony, 2026-12-15
    assert all(v is not None for c in claims.CLAIMS.values() for k in ("lever", "floor") for v in c[k].values())
    monkeypatch.setattr(data_tiny, "PREREG_PATH", str(tmp_path / "missing.md"))
    assert not data_tiny.prereg_locked()


# --- augmentation and encoders --------------------------------------------------------
def test_crop_flip_64():
    x = torch.rand(2, 3, 64, 64)
    oy, ox = torch.tensor([4, 0]), torch.tensor([4, 8])
    out = encoders.crop_flip(x, oy, ox, torch.tensor([False, True]))
    assert torch.equal(out[0], x[0])  # offset 4 = no shift
    xp = torch.nn.functional.pad(x, (4, 4, 4, 4))
    assert torch.equal(out[1], xp[1, :, 0:64, 8:72].flip(2))


def test_places_checkpoint_loads_and_encodes(tmp_path):
    import torchvision

    net = torchvision.models.resnet18(num_classes=365)
    ck = {"epoch": 1, "arch": "resnet18", "state_dict": {"module." + k: v for k, v in net.state_dict().items()}}
    p = tmp_path / "w.pth.tar"
    torch.save(ck, p)
    sd = encoders.load_places_state(str(p))
    f, n = encoders.resnet18_224(torch.device("cpu"), 64, sd)
    z = f(torch.randint(0, 256, (2, 12288), dtype=torch.uint8))
    assert z.shape == (2, 512) and n == 11_176_512  # ResNet-18 without its classifier


def test_task1_encoder_runs_on_64px():
    x = np.random.default_rng(0).integers(0, 256, (40, 12288), dtype=np.uint8)
    y = np.arange(40) % 20
    f, n = encoders.task1_encoder("tiny", x, y, 200, 0, torch.device("cpu"), n_epochs=1)
    z = encoders.extract(f, x[:5], 64, torch.device("cpu"), flip=True)
    assert z.shape == (5, 512) and n > 11_000_000


# --- byte plan ------------------------------------------------------------------------
def test_plan_bytes_matches_phase1_audit_sizes():
    q = Quantizer("int4", 512)
    q.fitted = True
    a, cap, *_ = track_b2.plan_bytes("er_ace", q, claims.B_SMALL, 0.25, "code", 1000, 10, 200)
    assert a == 149
    a, *_ = track_b2.plan_bytes("er_ace", q, claims.B_SMALL, 0.25, "fp32", 1000, 10, 200)
    assert a == 18
    a, *_ = track_b2.plan_bytes("er_ace", q, claims.B_LARGE, 0.25, "code", 1000, 10, 200)
    assert a == 597  # Tiny's pool is 1,000 per task, so the CIFAR cap of 500 does not bind
    a, *_ = track_b2.plan_bytes("er_ace", q, claims.B_LARGE, 0.25, "fp32", 1000, 10, 200)
    assert a == 74
    _, cap_d, _, item, _ = track_b2.plan_bytes("derpp", q, claims.B_SMALL, 0.0, "code", 1000, 10, 200)
    assert item == 256 + 1 + 800  # 200 float32 logits


# --- end to end on fake features --------------------------------------------------------
def write_fake_cache(root, dataset="tiny", encoder="places365", d=128, seed=0):
    rng = np.random.default_rng(seed)
    ytr, yte = np.repeat(np.arange(200), 500), np.repeat(np.arange(200), 50)
    mu = rng.normal(size=(200, d)).astype(np.float32) * 2
    f = lambda y: (mu[y] + rng.normal(size=(len(y), d))).astype(np.float32)  # noqa: E731
    p = encoders.cache_path(str(root), dataset, encoder, 0)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    np.savez(p, train=f(ytr), train_flip=f(ytr), test=f(yte), y_train=ytr, y_test=yte,
             encoder_params=np.array(11_176_512), weights_sha256=np.array("abc"))


def test_track_b2_dev_and_confirmatory(tmp_path, monkeypatch):
    write_fake_cache(tmp_path)
    base = ["--dataset", "tiny", "--encoder", "places365", "--budget-bytes", str(claims.B_SMALL), "--seed", "300",
            "--data-root", str(tmp_path), "--out", str(tmp_path / "out"), "--n-epochs", "1"]
    monkeypatch.setattr(data_tiny, "PREREG_PATH", str(tmp_path / "P.md"))
    with pytest.raises(SystemExit):  # held-out seed without a lock file
        track_b2.main(base + ["--method", "ncm"])
    (tmp_path / "P.md").write_text("STATUS: LOCKED\n")
    monkeypatch.setattr(data_tiny, "ARCHIVE_SHA256", "x")
    conf = base + ["--role", "confirmatory", "--audit-share", "0.25"]
    code = track_b2.main(conf + ["--method", "er_ace"])
    fp = track_b2.main(conf + ["--method", "er_ace", "--audit-store", "fp32"])
    nc = track_b2.main(conf + ["--method", "ncm"])
    assert code["audit_per_task"] > fp["audit_per_task"] > 0
    # the audit takes the same share of bytes either way; only rounding of whole items moves a
    # few bytes to the buffer, so the two learners are nearly the same system
    assert abs(code["buffer_items"] - fp["buffer_items"]) <= 0.02 * code["buffer_items"]
    assert abs(code["faa_test"] - fp["faa_test"]) < 2.0
    for r in (code, fp, nc):
        assert r["ledger"]["charged_bytes"] <= claims.B_SMALL
        assert len(r["acc_test"]) == 10 and r["n_classes"] == 200
    assert code["floors"]["F1"] >= fp["floors"]["F1"]
    assert nc["faa_test"] > 20  # separable fake features: class means work
    assert json.load(open(tmp_path / "out" / "trackB_confirmatory" / track_b2.result_name(
        type("A", (), dict(dataset="tiny", encoder="places365", method="ncm", quant="int4", budget_bytes=claims.B_SMALL,
                           audit_share=0.25, audit_store="code", seed=300, tag=""))())))["phase"] == 2


def fake_run(ds, enc, method, B, share, store, seed, faa, f1, T=10, viol=False):
    acc = [[0.5] * T for _ in range(T)]
    fl = [[0.4] * T for _ in range(T)]
    if viol:
        fl[T - 1][0] = 0.9
    return {"phase": 2, "role": "confirmatory", "dataset": ds, "encoder": enc, "enc_seed": seed if enc == "task1" else 0,
            "method": method, "quant": "int4", "budget_bytes": B, "audit_share": share, "audit_store": store, "seed": seed,
            "faa_test": faa, "acc_test": acc, "T": T, "floors": {"F1": f1, "floors": fl}}


def test_scorer_rules_and_refuses_unset_thresholds():
    unset = {"X": {"dataset": "tiny", "encoder": "places365", "kind": "pretrained", "replay": True,
                   "lever": {claims.B_SMALL: None, claims.B_LARGE: 5.0}, "floor": {claims.B_SMALL: 30.0, claims.B_LARGE: 40.0}}}
    with pytest.raises(SystemExit):
        score_phase2.score({}, unset, out=lambda *_: None)
    seeds = [300, 301]
    cl = {"X": {"dataset": "tiny", "encoder": "places365", "kind": "pretrained", "replay": True,
                "lever": {claims.B_SMALL: 10.0, claims.B_LARGE: 5.0}, "floor": {claims.B_SMALL: 30.0, claims.B_LARGE: 40.0}}}
    runs = {}
    for s in seeds:
        for B in claims.BUDGETS:
            for m, sh, st, faa, f1 in (("er_ace", 0.25, "code", 50.0, 45.0), ("er_ace", 0.25, "fp32", 50.0, 35.0),
                                      ("er_ace", 0.0, "code", 52.0, 0.0), ("ncm", 0.25, "code", 47.0, 0.0)):
                r = fake_run("tiny", "places365", m, B, sh, st, s, faa, f1)
                runs[("tiny", "places365", m, "int4", B, sh, st, s)] = r
    lines = []
    res = score_phase2.score(runs, cl, seeds, out=lines.append)
    # small: lever exactly 10.0 meets; large: lever 10 >= 5; floor 45 >= 30 but 45 >= 40; price 2.0 meets
    assert res[("X", claims.B_SMALL)] and res[("X", claims.B_LARGE)]
    cl["X"]["floor"][claims.B_LARGE] = 45.01
    assert not score_phase2.score(runs, cl, seeds, out=lambda *_: None)[("X", claims.B_LARGE)]


def test_threshold_rule():
    dev = {"kind": "pretrained",
           claims.B_SMALL: {"F1_B3": [40.0, 41.0, 39.0], "F1_B4": [18.0, 19.0, 17.0], "replay": [8.0, 7.0, 9.0]},
           claims.B_LARGE: {"F1_B3": [50.0, 52.0, 48.0], "F1_B4": [41.0, 43.0, 39.0], "replay": [4.0, 4.5, 5.0]}}
    p = claims.propose_thresholds(dev)
    assert p["floor"][claims.B_SMALL] == 36.0  # 40 - max(4, 3 * 1)
    assert p["floor"][claims.B_LARGE] == 44.0  # 50 - max(4, 3 * 2)
    assert p["lever"][claims.B_SMALL] == 10.0  # min(10, floor(11))
    assert p["lever"][claims.B_LARGE] == 4.0  # min(5, floor(4.5))
    assert p["replay_kept"] is False  # large-budget dev replay margin 4.5 < 5
