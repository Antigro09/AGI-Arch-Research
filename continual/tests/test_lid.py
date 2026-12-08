"""Tests for the prior-art baseline (lid.py and the `lid` arm). Small synthetic data, no MNIST."""
import os
import sys
from dataclasses import dataclass

import numpy as np
import pytest
import torch

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

import arms  # noqa: E402
import lid  # noqa: E402
import run_dev  # noqa: E402


@dataclass
class Task:
    name: str
    classes: tuple
    x_train: np.ndarray
    y_train: np.ndarray
    x_pool: np.ndarray
    y_pool: np.ndarray
    x_test: np.ndarray
    y_test: np.ndarray


def make_task(t, classes, n_train=600, n_pool=200, n_test=100, seed=0):
    """Two easy classes: class c lights up pixels 20c .. 20c+19. Pool rows carry a marker in
    pixel 783 so a test can tell whether one was ever trained on."""
    rng = np.random.default_rng(1000 * seed + t)

    def draw(n, marker):
        y = rng.choice(classes, size=n).astype(np.int64)
        x = rng.integers(0, 40, size=(n, 784)).astype(np.uint8)
        for i, c in enumerate(y):
            x[i, 20 * c : 20 * c + 20] = rng.integers(180, 256, size=20)
        x[:, 783] = 255 if marker else 0
        return x, y

    xtr, ytr = draw(n_train, False)
    xp, yp = draw(n_pool, True)
    xte, yte = draw(n_test, False)
    return Task(f"toy{t}", tuple(classes), xtr, ytr, xp, yp, xte, yte)


def toy_tasks(n=3):
    return [make_task(t, (2 * t, 2 * t + 1)) for t in range(n)]


CFG = dict(run_dev.DEFAULT_CFG, hidden=32, epochs=20, lr=5e-3, lid_iters=40, lid_period=10, lid_max_iters=400, lid_batch=100)


def small_model(seed=0):
    torch.manual_seed(seed)
    return arms.make_model(16)


def random_box(theta, scale, seed):
    g = torch.Generator().manual_seed(seed)
    lo = [t - scale * torch.rand(t.shape, generator=g) for t in theta]
    hi = [t + scale * torch.rand(t.shape, generator=g) for t in theta]
    return lo, hi


def logits_with(theta, x):
    h = x
    for k in range(len(theta) // 2):
        h = h @ theta[2 * k].T + theta[2 * k + 1]
        if k < len(theta) // 2 - 1:
            h = torch.relu(h)
    return h


def sample_in_box(lo, hi, g, corner):
    out = []
    for l, h in zip(lo, hi):
        u = torch.rand(l.shape, generator=g)
        if corner:
            u = (u > 0.5).float()
        out.append(l + u * (h - l))
    return out


def test_example_bytes_match_the_harness():
    assert lid.EXAMPLE_BYTES == arms.EXAMPLE_BYTES


def test_zero_width_box_reproduces_the_model():
    m = small_model()
    theta = [p.detach().clone() for p in m.parameters()]
    x = torch.rand(20, 784)
    z_lo, z_hi = lid.ibp_logits(theta, theta, x)
    assert torch.allclose(z_lo, m(x), atol=1e-5) and torch.allclose(z_hi, m(x), atol=1e-5)


@pytest.mark.parametrize("scale", [1e-4, 1e-2, 0.2])
def test_interval_bounds_contain_every_sampled_model(scale):
    m = small_model(1)
    theta = [p.detach().clone() for p in m.parameters()]
    lo, hi = random_box(theta, scale, seed=7)
    x = torch.rand(30, 784)
    z_lo, z_hi = lid.ibp_logits(lo, hi, x)
    g = torch.Generator().manual_seed(11)
    for i in range(200):
        z = logits_with(sample_in_box(lo, hi, g, corner=i % 2 == 0), x)
        assert bool((z >= z_lo - 1e-3).all()) and bool((z <= z_hi + 1e-3).all())


def test_certified_examples_are_correct_for_every_sampled_model():
    m, task = trained_toy()
    theta = [p.detach().clone() for p in m.parameters()]
    x, y = lid.to_input(task.x_pool), torch.from_numpy(task.y_pool)
    lo, hi = random_box(theta, 2e-3, seed=3)
    ok = lid.certified(lo, hi, x, y)
    assert 0 < int(ok.sum()) <= len(y)
    g = torch.Generator().manual_seed(5)
    for i in range(100):
        pred = logits_with(sample_in_box(lo, hi, g, corner=i % 2 == 0), x).argmax(1)
        assert bool((pred[ok] == y[ok]).all())


def test_soft_accuracy_falls_as_the_box_grows():
    m = small_model(3)
    theta = [p.detach().clone() for p in m.parameters()]
    x = torch.rand(100, 784)
    y = m(x).argmax(1)
    vals = [float(lid.soft_accuracy(*random_box(theta, s, seed=1), x, y)) for s in [0.0, 1e-3, 1e-2, 1e-1]]
    assert all(a >= b - 1e-6 for a, b in zip(vals, vals[1:])) and vals[0] > vals[-1]


def trained_toy(seed=0):
    task = make_task(0, (0, 1), seed=seed)
    torch.manual_seed(seed)
    m = arms.make_model(32)
    opt = torch.optim.Adam(m.parameters(), lr=5e-3)
    x, y = lid.to_input(task.x_train), torch.from_numpy(task.y_train)
    for _ in range(200):
        opt.zero_grad()
        torch.nn.functional.cross_entropy(m(x), y).backward()
        opt.step()
    return m, task


def test_compute_lid_returns_a_feasible_box_around_theta():
    m, task = trained_toy()
    theta = [p.detach().clone() for p in m.parameters()]
    rng = np.random.default_rng(0)
    lo, hi, info = lid.compute_lid(theta, [(task.x_train, task.y_train)], 0.8, rng, iters=40, period=10, batch=100, max_iters=3000)
    assert lo is not None and info["mean_width"] > 0
    assert all(bool((l <= t).all()) and bool((t <= h).all()) for l, t, h in zip(lo, theta, hi))
    x, y = lid.to_input(task.x_train[:200]), torch.from_numpy(task.y_train[:200])
    assert float(lid.soft_accuracy(lo, hi, x, y)) >= 0.75  # the kept box met 0.8 on its evaluation batch
    assert info["units"] > 0 and info["iterations"] <= 3000


def test_the_search_reaches_the_constraint_and_the_literal_setting_does_not():
    m, task = trained_toy()
    theta = [p.detach().clone() for p in m.parameters()]
    con = [(task.x_train, task.y_train)]
    _, _, long = lid.compute_lid(theta, con, 0.8, np.random.default_rng(0), iters=40, period=10, batch=100, max_iters=3000)
    _, _, literal = lid.compute_lid(theta, con, 0.8, np.random.default_rng(0), iters=40, period=10, batch=100, max_iters=40)
    assert long["first_active_iteration"] is not None and long["iterations"] == long["first_active_iteration"] + 40
    assert literal["iterations"] == 40 and literal["mean_width"] < long["mean_width"]


def test_compute_lid_refuses_a_constraint_the_model_does_not_meet():
    m, task = trained_toy()
    theta = [p.detach().clone() for p in m.parameters()]
    wrong = (task.x_train, 1 - task.y_train)  # labels flipped: soft accuracy near 0
    lo, hi, info = lid.compute_lid(theta, [wrong], 0.8, np.random.default_rng(0), iters=10, period=5, batch=100, max_iters=50)
    assert lo is None and hi is None and info["active_constraints"] == []


def run(memory, tasks=None, **kw):
    tasks = toy_tasks() if tasks is None else tasks
    holder = {}

    class Spy(arms.ProvablySafeLID):
        def __init__(self, *a, **k):
            super().__init__(*a, **k)
            self.trained_marker = 0
            self.boxes_seen = []
            holder["arm"] = self

        def _sgd(self, xb, yb, extra_loss=None):
            self.trained_marker += int((np.asarray(xb)[:, 783] == 255).sum())
            return super()._sgd(xb, yb, extra_loss)

        def step(self, xb, yb):
            super().step(xb, yb)
            if self.box is not None:
                inside = all(bool(((p >= l) & (p <= h)).all()) for p, l, h in zip(self.model.parameters(), *self.box))
                self.boxes_seen.append(inside)

    arms.ARMS["lid_spy"] = Spy
    try:
        cfg, out = run_dev.run_one(tasks, "lid_spy", memory, 0, dict(CFG, **kw))
    finally:
        arms.ARMS.pop("lid_spy")
    return out, holder["arm"]


def test_algorithm_1_runs_and_stays_inside_its_box():
    out, arm = run(0)
    ex = out["arm_extra"]
    assert ex["algorithm"] == 1 and ex["floors_declared"] == 3
    assert arm.boxes_seen and all(arm.boxes_seen) and ex["final_weights_inside_box"]
    assert [c["after_task"] for c in ex["certificates"]] == [0, 1, 2]
    first = ex["certificates"][0]["tasks"]["0"]
    assert first["n"] == 200 and 0 < first["certified"] <= 200  # the whole toy pool, task 0 was learned
    assert out["memory_bytes"] == ex["box_bytes"] == 2 * arms.n_params(arm.model) * 4


def test_no_pool_example_is_ever_trained_on():
    for memory in (0, 300):
        _, arm = run(memory)
        assert arm.trained_marker == 0


def test_box_only_shrinks_without_a_buffer():
    tasks = toy_tasks()
    boxes = []

    class Rec(arms.ProvablySafeLID):
        def end_task(self, t, task):
            super().end_task(t, task)
            boxes.append(([l.clone() for l in self.box[0]], [h.clone() for h in self.box[1]]) if self.box else None)

    arms.ARMS["lid_rec"] = Rec
    try:
        run_dev.run_one(tasks, "lid_rec", 0, 0, CFG)
    finally:
        arms.ARMS.pop("lid_rec")
    assert boxes[0] is not None
    for a, b in zip(boxes, boxes[1:]):
        assert all(bool((l2 >= l1).all()) and bool((h2 <= h1).all()) for l1, h1, l2, h2 in zip(a[0], a[1], b[0], b[1]))


def test_certificate_holds_for_the_final_model_without_a_buffer():
    """Every example counted as certified for task 0 must be classified correctly by the
    final weights, because they are still inside task 0's box."""
    tasks = toy_tasks()
    kept = {}

    class Rec(arms.ProvablySafeLID):
        def end_task(self, t, task):
            super().end_task(t, task)
            if t == 0:
                x, y = lid.to_input(task.x_pool), torch.from_numpy(task.y_pool)
                kept["ok"] = lid.certified(self.box[0], self.box[1], x, y).numpy()

        def extra(self):
            kept["pred"] = self.predict(tasks[0].x_pool)
            return super().extra()

    arms.ARMS["lid_rec"] = Rec
    try:
        run_dev.run_one(tasks, "lid_rec", 0, 0, CFG)
    finally:
        arms.ARMS.pop("lid_rec")
    assert kept["ok"].sum() > 0
    assert (kept["pred"][kept["ok"]] == tasks[0].y_pool[kept["ok"]]).all()


def test_algorithm_2_stores_held_out_rows_and_counts_every_task():
    out, arm = run(300)  # 100 per task: 50 to fit boxes, 50 for certificates
    ex = out["arm_extra"]
    assert ex["algorithm"] == 2 and ex["buffer_per_task"] == 100 and ex["fit_per_task"] == 50
    assert ex["floors_declared"] == 6
    assert [sorted(c["tasks"]) for c in ex["certificates"]] == [["0"], ["0", "1"], ["0", "1", "2"]]
    assert all(v["n"] == 50 for c in ex["certificates"] for v in c["tasks"].values())
    assert all((arm.buf[i][0][:, 783] == 255).all() and (arm.buf[i][2][:, 783] == 255).all() for i in arm.buf)
    assert ex["buffer_bytes"] == 300 * arms.EXAMPLE_BYTES
    assert out["memory_bytes"] == ex["buffer_bytes"] + ex["box_bytes"]
    assert len(ex["buffer_calls_per_task"]) == 3 and ex["buffer_calls_per_task"][0] == 0


def test_algorithm_2_makes_buffer_calls_when_the_new_task_is_not_learned():
    out, _ = run(300, lid_target_acc=1.01, lid_max_calls=2)  # a target no model can reach
    assert out["arm_extra"]["buffer_calls_per_task"][1:] == [2, 2]


def test_box_search_is_charged_to_the_ledger():
    out, _ = run(0)
    assert out["arm_extra"]["lid_units"] > 0
    assert out["units_used_per_task"][0] > out["budget_units_per_task"][0]  # charged on top, reported


def test_other_arms_are_unchanged_by_the_lid_import():
    assert set(arms.ARMS) == {"finetune", "joint", "cumulative", "er", "ewc", "si", "lwf", "cbr", "lid"}
    assert arms.MEMORY_ARMS == {"er", "cbr"}
