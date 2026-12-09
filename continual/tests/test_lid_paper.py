"""Tests for the paper-setting reproduction check (lid_paper.py, run_lid_paper.py).
Synthetic data only, no MNIST."""
import os
import subprocess
import sys

import numpy as np
import pytest
import torch

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

import lid  # noqa: E402
import lid_paper as LP  # noqa: E402
import run_lid_paper as RLP  # noqa: E402

CONV_LAYOUTS = ["nopool", "pool", "stride"]


def random_box(theta, scale, seed):
    g = torch.Generator().manual_seed(seed)
    lo = [t - scale * torch.rand(t.shape, generator=g) for t in theta]
    hi = [t + scale * torch.rand(t.shape, generator=g) for t in theta]
    return lo, hi


def images(n, seed=0):
    rng = np.random.default_rng(seed)
    return rng.integers(0, 256, size=(n, 784)).astype(np.uint8), rng.integers(0, 10, size=n).astype(np.int64)


@pytest.mark.parametrize("layout", CONV_LAYOUTS)
def test_a_box_of_zero_width_gives_the_networks_own_logits(layout):
    torch.manual_seed(0)
    net = LP.PaperNet(layout)
    theta = [p.detach() for p in net.parameters()]
    x = LP.prep_input(layout, images(7)[0])
    z_lo, z_hi = LP.net_bounds(layout, theta, theta, x)
    with torch.no_grad():
        z = net(x)
    assert torch.allclose(z_lo, z, atol=1e-5) and torch.allclose(z_hi, z, atol=1e-5)
    assert z.shape == (7, 10)


@pytest.mark.parametrize("layout", CONV_LAYOUTS)
@pytest.mark.parametrize("scale", [1e-3, 2e-2])
def test_the_bounds_hold_for_weights_sampled_in_the_box_and_at_its_corners(layout, scale):
    torch.manual_seed(1)
    net = LP.PaperNet(layout)
    theta = [p.detach().clone() for p in net.parameters()]
    lo, hi = random_box(theta, scale, seed=3)
    x = LP.prep_input(layout, images(12, seed=4)[0])
    z_lo, z_hi = LP.net_bounds(layout, lo, hi, x)
    assert (z_lo <= z_hi).all()
    g = torch.Generator().manual_seed(5)
    for trial in range(60):
        with torch.no_grad():
            for p, l, h in zip(net.parameters(), lo, hi):
                u = torch.rand(p.shape, generator=g)
                if trial % 3 == 1:
                    u = (u > 0.5).float()  # a corner of the box
                elif trial % 3 == 2:
                    u = (u > 0.9).float()  # a lopsided corner
                p.copy_(l + (h - l) * u)
            z = net(x)
        assert (z >= z_lo - 1e-4).all() and (z <= z_hi + 1e-4).all()


@pytest.mark.parametrize("layout", CONV_LAYOUTS)
def test_an_example_certified_over_the_box_is_right_for_every_sampled_model(layout):
    torch.manual_seed(2)
    net = LP.PaperNet(layout)
    theta = [p.detach().clone() for p in net.parameters()]
    x_u8, _ = images(40, seed=6)
    x = LP.prep_input(layout, x_u8)
    with torch.no_grad():
        y = net(x).argmax(1)  # labels the nominal model gets right, so some examples can be certified
    lo, hi = random_box(theta, 2e-6, seed=7)  # an untrained network has small margins, so the box is small
    ok = LP.certified(layout, lo, hi, x, y)
    assert ok.any()
    g = torch.Generator().manual_seed(8)
    for _ in range(30):
        with torch.no_grad():
            for p, l, h in zip(net.parameters(), lo, hi):
                p.copy_(l + (h - l) * torch.rand(p.shape, generator=g))
            pred = net(x).argmax(1)
        assert (pred[ok] == y[ok]).all()


def test_on_a_dense_network_the_bounds_equal_those_of_lid_py():
    torch.manual_seed(3)
    layout = LP.mlp_layout([784, 16, 16, 10])
    net = LP.PaperNet(layout)
    theta = [p.detach().clone() for p in net.parameters()]
    lo, hi = random_box(theta, 1e-2, seed=9)
    x = LP.prep_input(layout, images(9, seed=10)[0])
    a_lo, a_hi = LP.net_bounds(layout, lo, hi, x)
    b_lo, b_hi = lid.ibp_logits(lo, hi, x)
    assert torch.equal(a_lo, b_lo) and torch.equal(a_hi, b_hi)


@pytest.mark.parametrize("max_iters", [60, 400])
def test_on_a_dense_network_the_box_search_equals_lid_py_step_for_step(max_iters):
    """The same data, the same random draws: compute_box must return lid.compute_lid's box."""
    torch.manual_seed(4)
    layout = LP.mlp_layout([784, 16, 10])
    net = LP.PaperNet(layout)
    rng = np.random.default_rng(0)
    x = rng.integers(0, 40, size=(300, 784)).astype(np.uint8)
    y = rng.integers(0, 2, size=300).astype(np.int64)
    for i, c in enumerate(y):
        x[i, 20 * c : 20 * c + 20] = 220
    opt = torch.optim.Adam(net.parameters(), lr=5e-3)
    xt, yt = LP.prep_input(layout, x), torch.from_numpy(y)
    for _ in range(150):
        opt.zero_grad()
        torch.nn.functional.cross_entropy(net(xt), yt).backward()
        opt.step()
    theta = [p.detach().clone() for p in net.parameters()]
    kw = dict(iters=40, period=10, batch=100, max_iters=max_iters)
    lo_a, hi_a, info_a = lid.compute_lid(theta, [(x, y)], 0.65, np.random.default_rng(11), **kw)
    lo_b, hi_b, info_b = LP.compute_box(layout, theta, [(xt, yt)], 0.65, np.random.default_rng(11), **kw)
    assert lo_a is not None and lo_b is not None
    assert all(torch.equal(a, b) for a, b in zip(lo_a + hi_a, lo_b + hi_b))
    assert info_a["iterations"] == info_b["iterations"] and info_a["checks"] == info_b["checks"]
    assert info_a["first_active_iteration"] == info_b["first_active_iteration"]


def test_the_last_saved_box_can_differ_from_the_largest_valid_one():
    torch.manual_seed(5)
    layout = LP.mlp_layout([784, 8, 10])
    net = LP.PaperNet(layout)
    theta = [p.detach().clone() for p in net.parameters()]
    x_u8, _ = images(50, seed=12)
    x = LP.prep_input(layout, x_u8)
    with torch.no_grad():
        y = net(x).argmax(1)
    kw = dict(iters=40, period=10, batch=50, max_iters=40)
    lo, hi, info = LP.compute_box(layout, theta, [(x, y)], 0.0, np.random.default_rng(1), select="last", **kw)
    assert lo is not None and info["checks"][-1][0] == 40
    assert info["mean_width"] == info["checks"][-1][2]
    assert all((l <= t).all() and (t <= h).all() for l, t, h in zip(lo, theta, hi))


def test_pairs_are_one_even_and_one_odd_digit_and_use_every_digit():
    for seed in range(20):
        pairs = LP.make_pairs(np.random.default_rng(seed))
        assert len(pairs) == 5 and sorted(d for p in pairs for d in p) == list(range(10))
        assert all(a % 2 == 0 and b % 2 == 1 for a, b in pairs)
    assert len({tuple(LP.make_pairs(np.random.default_rng(s))) for s in range(20)}) > 1


def toy_mnist(n_per_digit=60, seed=0):
    """Ten easy classes on 28x28 images: digit d lights up rows 2d+4 to 2d+5."""
    rng = np.random.default_rng(seed)

    def draw(n):
        y = np.repeat(np.arange(10), n).astype(np.int64)
        x = rng.integers(0, 30, size=(len(y), 28, 28)).astype(np.uint8)
        for i, d in enumerate(y):
            x[i, 2 * d + 4 : 2 * d + 6, 4:24] = rng.integers(200, 256, size=(2, 20))
        return x.reshape(len(y), 784), y

    xtr, ytr = draw(n_per_digit)
    xte, yte = draw(20)
    return xtr, ytr, xte, yte


SMOKE = dict(layout="pool", epochs=6, lr=3e-3, batch=32, min_acc=0.6, iters=40, period=10, lid_batch=60, max_iters=40)


@pytest.mark.parametrize("buffer", [0, 50])
def test_a_small_run_end_to_end_keeps_its_certificates_below_its_accuracy(buffer):
    res = LP.run_setting(toy_mnist(), dict(SMOKE, buffer=buffer, k=10, max_calls=2, target_acc=0.65), seed=0)
    assert len(res["acc_curve"]) == 5 and len(res["cert_curve"]) == 5
    assert res["R"][0][0] > 0.9  # the first task is learned
    assert res["C"][0][0] > 0.0  # and something of it is certified
    for acc_row, cert_row in zip(res["R"], res["C"]):
        # the current model is inside the box, so a certified example is one it gets right
        assert all(c <= a + 1e-9 for a, c in zip(acc_row, cert_row))
    assert len(res["buffer_calls_per_task"]) == 5 and res["buffer_calls_per_task"][0] == 0
    if buffer == 0:
        assert res["buffer_calls_per_task"] == [0] * 5


def test_a_run_is_repeatable():
    a = LP.run_setting(toy_mnist(), dict(SMOKE, n_tasks=2), seed=3)
    b = LP.run_setting(toy_mnist(), dict(SMOKE, n_tasks=2), seed=3)
    assert a["R"] == b["R"] and a["C"] == b["C"] and a["pairs"] == b["pairs"]


def test_without_a_buffer_the_first_tasks_certificate_never_falls():
    """Algorithm 1 only intersects boxes, so a later box certifies at least what the first did."""
    res = LP.run_setting(toy_mnist(), SMOKE, seed=1)
    first = [row[0] for row in res["C"]]
    assert all(b >= a - 1e-9 for a, b in zip(first, first[1:]))


def test_the_score_is_the_largest_difference_over_the_ten_numbers():
    p = RLP.PAPER[0]
    same = {"acc": list(p["acc"]), "cert": list(p["cert"])}
    assert RLP.score(same, 0) == 0.0
    off = {"acc": list(p["acc"]), "cert": [p["cert"][0], p["cert"][1] - 0.07] + list(p["cert"][2:])}
    assert RLP.score(off, 0) == pytest.approx(0.07)


def test_the_runner_refuses_seeds_of_100_and_above(tmp_path):
    script = os.path.join(os.path.dirname(__file__), "..", "run_lid_paper.py")
    for seeds in (["100"], ["3", "119"], []):
        r = subprocess.run([sys.executable, "-I", script, "--out", str(tmp_path), "--seeds", *seeds] if seeds
                           else [sys.executable, "-I", script, "--out", str(tmp_path)], capture_output=True, text=True)
        assert r.returncode != 0 and "0 to 99" in (r.stderr + r.stdout)
    assert not any(tmp_path.rglob("*.json"))


def test_config_names_tell_configurations_apart():
    base = dict(layout="pool", min_acc=0.65, iter_rule="literal", select="largest_valid", opt="adam", debias=0.01, l2=0.01, buffer=0)
    names = {RLP.config_name(dict(base, **ch)) for ch in
             [{}, {"layout": "nopool"}, {"min_acc": 0.85}, {"iter_rule": "until_active"}, {"select": "last"},
              {"opt": "sgd"}, {"debias": 0.0}, {"l2": 0.0}, {"head": "seen"}, {"size_scale": 10.0},
              {"on_miss": "search"}, {"cert_report": "own"}]}
    assert len(names) == 12


def test_restricting_the_outputs_keeps_the_listed_columns_and_renumbers_labels():
    z = torch.arange(30.0).view(3, 10)
    y = torch.tensor([4, 7, 4])
    lo, hi, y2 = LP.restrict(z, z + 1, y, [1, 4, 7])
    assert lo.tolist() == z[:, [1, 4, 7]].tolist() and hi.tolist() == (z + 1)[:, [1, 4, 7]].tolist()
    assert y2.tolist() == [1, 2, 1]
    assert LP.restrict(z, z, y, None)[2] is y
    with pytest.raises(ValueError):
        LP.restrict(z, z, torch.tensor([0, 4, 7]), [1, 4, 7])


def test_with_the_seen_classes_head_a_run_still_keeps_certificates_below_accuracy():
    res = LP.run_setting(toy_mnist(), dict(SMOKE, head="seen"), seed=0)
    assert res["R"][0][0] > 0.9 and res["C"][0][0] > 0.0
    for acc_row, cert_row in zip(res["R"], res["C"]):
        assert all(c <= a + 1e-9 for a, c in zip(acc_row, cert_row))
    # with two outputs only, the first task is at least as easy as with ten
    ten = LP.run_setting(toy_mnist(), dict(SMOKE, n_tasks=1), seed=0)
    two = LP.run_setting(toy_mnist(), dict(SMOKE, n_tasks=1, head="seen"), seed=0)
    assert two["R"][0][0] >= ten["R"][0][0] - 0.05


def test_the_size_scale_sets_how_fast_a_free_box_grows():
    """While no constraint holds the box back, every bound moves eta_p * size_scale / p per iteration."""
    torch.manual_seed(6)
    layout = LP.mlp_layout([784, 8, 10])
    net = LP.PaperNet(layout)
    theta = [p.detach().clone() for p in net.parameters()]
    x_u8, _ = images(50, seed=13)
    x = LP.prep_input(layout, x_u8)
    with torch.no_grad():
        y = net(x).argmax(1)
    n = sum(t.numel() for t in theta)
    kw = dict(iters=20, period=10, batch=50, max_iters=20, select="last")
    widths = {}
    for scale in (1.0, 10.0):
        lo, hi, info = LP.compute_box(layout, theta, [(x, y)], 0.0, np.random.default_rng(2), size_scale=scale, **kw)
        assert info["first_active_iteration"] is None  # a minimum of 0 is never missed
        widths[scale] = info["mean_width"]
        assert widths[scale] == pytest.approx(2 * 0.33 * scale * 20 / n, rel=1e-3)
    assert widths[10.0] == pytest.approx(10 * widths[1.0], rel=1e-3)


def test_the_verdict_needs_all_ten_numbers_within_the_tolerance(tmp_path, capsys):
    import json

    def write(buffer, shift, n=3):
        d = tmp_path / "cfg" / f"b{buffer}"
        d.mkdir(parents=True, exist_ok=True)
        for seed in range(5, 5 + n):
            rec = {"name": "cfg", "buffer": buffer, "seed": seed, "wall_seconds": 1.0,
                   "acc_curve": list(RLP.PAPER[buffer]["acc"]),
                   "cert_curve": [v + shift for v in RLP.PAPER[buffer]["cert"]]}
            (d / f"s{seed}.json").write_text(json.dumps(rec))

    write(0, 0.04)
    write(1000, 0.04)
    assert RLP.verdict(str(tmp_path)) == {0: True, 1000: True}
    assert "Baseline (b): reproduced" in capsys.readouterr().out
    write(1000, -0.06)
    assert RLP.verdict(str(tmp_path)) == {0: True, 1000: False}
    assert "Baseline (b): NOT reproduced" in capsys.readouterr().out


def test_a_missed_constraint_is_skipped_or_searched_anyway():
    torch.manual_seed(7)
    layout = LP.mlp_layout([784, 8, 10])
    net = LP.PaperNet(layout)
    theta = [p.detach().clone() for p in net.parameters()]
    x_u8, y_np = images(80, seed=14)  # random labels: the untrained network misses any real minimum
    x, y = LP.prep_input(layout, x_u8), torch.from_numpy(y_np)
    kw = dict(iters=40, period=10, batch=80, max_iters=40, select="last")
    lo, hi, info = LP.compute_box(layout, theta, [(x, y)], 0.8, np.random.default_rng(3), **kw)
    assert lo is None and info["active_constraints"] == []
    lo, hi, info = LP.compute_box(layout, theta, [(x, y)], 0.8, np.random.default_rng(3), on_miss="search", **kw)
    assert lo is not None and info["active_constraints"] == [0] and info["first_active_iteration"] == 1
    assert all((l <= t).all() and (t <= h).all() for l, t, h in zip(lo, theta, hi))
    # the box found this way certifies no more than the network itself gets right
    with torch.no_grad():
        right = net(x).argmax(1) == y
    assert not (LP.certified(layout, lo, hi, x, y) & ~right).any()


@pytest.mark.parametrize("buffer", [0, 50])
def test_a_certificate_over_a_tasks_own_box_is_never_above_the_one_over_the_current_box(buffer):
    """The current box lies inside every task's own box, so the own-box count is the smaller
    one. Training, boxes and accuracy must not depend on how the certificate is reported."""
    base = dict(SMOKE, on_miss="search", select="last", buffer=buffer, k=10, max_calls=2, target_acc=0.65)
    cur = LP.run_setting(toy_mnist(), dict(base, cert_report="current"), seed=2)
    own = LP.run_setting(toy_mnist(), dict(base, cert_report="own"), seed=2)
    assert cur["R"] == own["R"] and cur["pairs"] == own["pairs"]
    assert cur["C"][0] == own["C"][0]  # after the first task the two boxes are the same
    for row_c, row_o, row_a in zip(cur["C"], own["C"], own["R"]):
        assert all(o <= c + 1e-9 for c, o in zip(row_c, row_o))
        assert all(o <= a + 1e-9 for a, o in zip(row_a, row_o))
    if buffer == 0:  # without a buffer a task's own box never changes
        for i in range(5):
            assert len({own["C"][t][i] for t in range(i, 5)}) == 1
