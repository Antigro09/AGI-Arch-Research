"""Gate unit tests (no training, no MNIST download). Run: python -m pytest continual/tests"""
import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
from gate import (  # noqa: E402
    Gate,
    GateConfig,
    clopper_pearson_lb,
    hoeffding_lb,
    int_forward,
    int_predict,
    quantize,
)


def random_net(rng, hidden=64):
    shapes = [(hidden, 784), (hidden, hidden), (10, hidden)]
    return [(rng.normal(0, 1 / np.sqrt(s[1]), s), rng.normal(0, 0.1, s[0])) for s in shapes]


def float_forward(layers, x_uint8):
    h = x_uint8.astype(np.float64) / 255.0
    for i, (w, b) in enumerate(layers):
        h = h @ w.T + b
        if i < len(layers) - 1:
            h = np.maximum(h, 0)
    return h


def test_integer_inference_tracks_float():
    rng = np.random.default_rng(0)
    layers = random_net(rng)
    x = rng.integers(0, 256, size=(500, 784), dtype=np.uint8)
    q = quantize(layers)
    approx = int_forward(q, x) / (255.0 * 2**12)
    exact = float_forward(layers, x)
    assert np.max(np.abs(approx - exact)) < 0.05
    assert (int_predict(q, x) == exact.argmax(1)).mean() > 0.97


def test_integer_inference_is_deterministic():
    rng = np.random.default_rng(1)
    q = quantize(random_net(rng))
    x = rng.integers(0, 256, size=(100, 784), dtype=np.uint8)
    assert np.array_equal(int_forward(q, x), int_forward(q, x))


def test_bounds_are_below_point_estimate():
    for k, n in [(0, 10), (5, 10), (10, 10), (190, 200), (980, 1000)]:
        for d in [0.05, 1e-6]:
            assert hoeffding_lb(k, n, d) <= k / n
            assert 0.0 <= clopper_pearson_lb(k, n, d) <= k / n


def test_clopper_pearson_known_value():
    # all-correct case has the closed form delta**(1/n)
    assert abs(clopper_pearson_lb(100, 100, 0.05) - 0.05 ** (1 / 100)) < 1e-6


def _labelled_by(q, x):
    return int_predict(q, x)


def test_planted_harmful_update_is_rejected_and_noop_accepted():
    rng = np.random.default_rng(2)
    layers = random_net(rng)
    q = quantize(layers)
    x = rng.integers(0, 256, size=(400, 784), dtype=np.uint8)
    y = _labelled_by(q, x)  # the current model is 100% correct on this audit set
    gate = Gate(GateConfig(eps=0.02, delta=0.05, max_evaluations=100))
    gate.add_task(0, x, y, q)
    ok, _ = gate.check(q)
    assert ok, "a no-op update must be accepted"
    broken = [(w.copy(), b.copy()) for w, b in layers]
    broken[-1] = (np.zeros_like(broken[-1][0]), np.eye(10)[0] * 5.0)  # always predicts class 0
    ok, _ = gate.check(quantize(broken))
    assert not ok, "an update that destroys the task must be rejected"


def test_gate_rejects_everything_once_budget_is_exhausted():
    rng = np.random.default_rng(3)
    q = quantize(random_net(rng))
    x = rng.integers(0, 256, size=(50, 784), dtype=np.uint8)
    gate = Gate(GateConfig(max_evaluations=2))
    gate.add_task(0, x, _labelled_by(q, x), q)  # evaluation 1
    assert gate.check(q)[0]  # evaluation 2
    assert not gate.check(q)[0]  # budget exhausted: reject
