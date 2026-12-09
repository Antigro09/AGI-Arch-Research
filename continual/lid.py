"""Locally invariant domains (LID): the method of "Provably Safe Model Updates"
(Elmecker-Plakolm, Fasterling, Sosnin, Tsay, Wicker; arXiv 2512.01899), reimplemented from
the paper's text for the MLP of arms.py. The authors' code is not public. LID_NOTES.md
lists what is taken from the paper and what had to be chosen here.

The idea: after a task, find a box in parameter space around the current weights such that
every weight vector in the box keeps the task's (soft) accuracy above a minimum, using
interval bound propagation over the box. Later training is projected onto the box, so the
guarantee holds for every later model without looking at old data again.

This module does not import arms.py (arms.py imports it). `LIDMixin` is combined with
`arms.Arm` there to form the `lid` arm.
"""
from __future__ import annotations

import numpy as np
import torch

EXAMPLE_BYTES = 785  # must equal arms.EXAMPLE_BYTES (checked in tests/test_lid.py)
IBP_FORWARD_UNITS = 4  # the paper: bound propagation costs at most about 4 forward passes
IBP_TRAIN_UNITS = 12  # the same factor on the harness's 3 units for forward + backward


def to_input(x_uint8) -> torch.Tensor:
    return torch.from_numpy(np.asarray(x_uint8)).float() / 255.0


def ibp_logits(lo, hi, x):
    """Bounds on the logits that hold for every parameter vector in the box [lo, hi].
    lo, hi: lists [W1, b1, W2, b2, ...] in the order of model.parameters(). x: (n, d) inputs.
    Products of two intervals use the paper's centre/radius rule (Rump):
    radius = |A_mu| B_r + A_r |B_mu| + A_r B_r."""
    h_mu, h_r = x, None
    n_layers = len(lo) // 2
    for k in range(n_layers):
        w_mu, w_r = (hi[2 * k] + lo[2 * k]) / 2, (hi[2 * k] - lo[2 * k]) / 2
        b_mu, b_r = (hi[2 * k + 1] + lo[2 * k + 1]) / 2, (hi[2 * k + 1] - lo[2 * k + 1]) / 2
        z_mu = h_mu @ w_mu.T + b_mu
        z_r = h_mu.abs() @ w_r.T + b_r
        if h_r is not None:
            z_r = z_r + h_r @ (w_mu.abs() + w_r).T
        z_lo, z_hi = z_mu - z_r, z_mu + z_r
        if k < n_layers - 1:  # ReLU is monotone, so it maps bounds to bounds
            a_lo, a_hi = torch.relu(z_lo), torch.relu(z_hi)
            h_mu, h_r = (a_hi + a_lo) / 2, (a_hi - a_lo) / 2
    return z_lo, z_hi


def worst_case_logits(z_lo, z_hi, y):
    """The paper's Eq. 8: lower bound for the true class, upper bound for every other class."""
    onehot = torch.nn.functional.one_hot(y, z_lo.shape[1]).bool()
    return torch.where(onehot, z_lo, z_hi)


def soft_accuracy(lo, hi, x, y) -> torch.Tensor:
    """Mean softmax probability of the true class under worst-case logits. A lower bound on
    the soft accuracy of every model in the box. This is the constraint the box is fitted to."""
    zw = worst_case_logits(*ibp_logits(lo, hi, x), y)
    return torch.softmax(zw, dim=1).gather(1, y[:, None]).mean()


def certified(lo, hi, x, y) -> torch.Tensor:
    """Per example: True if every model in the box classifies it correctly (the true class's
    lower bound is above every other class's upper bound). The certificate counts these."""
    z_lo, z_hi = ibp_logits(lo, hi, x)
    onehot = torch.nn.functional.one_hot(y, z_lo.shape[1]).bool()
    true_lo = z_lo.gather(1, y[:, None]).squeeze(1)
    other_hi = z_hi.masked_fill(onehot, float("-inf")).max(dim=1).values
    return true_lo > other_hi


def mean_width(lo, hi) -> float:
    return float(sum((h - l).sum() for l, h in zip(lo, hi)) / sum(l.numel() for l in lo))


def compute_lid(theta, constraints, min_acc, rng, iters=200, period=20, eta_p=0.33, eta_d=0.01, batch=400, max_iters=5000):
    """Primal-dual search for a large box around `theta` (the paper's Eqs. 4 to 6).

    constraints: list of (x_uint8, y) arrays, one per task to protect. The box must keep the
    worst-case soft accuracy of each at `min_acc` or more.
    Returns (lo, hi, info). lo and hi are None if no constraint can be met even by `theta`
    itself, or if no saved box satisfies the constraints.

    maximise   mean width of the box  +  sum_j lam_j * (soft_j(box) - min_acc)
    Each iteration: lam_j <- max(0, lam_j + eta_d * (min_acc - soft_j)), then one gradient
    ascent step of size eta_p on the bounds with the new lam, then the bounds are clipped so
    that theta stays inside. Every `period` iterations the box is checked on a fixed
    evaluation batch, and the largest box that satisfies every constraint there is kept.

    The paper runs `iters` = 200 iterations. With the mean-width objective the box grows by
    eta_p / (number of parameters) per iteration, so in a network of this size 200
    iterations end long before any constraint is reached (LID_NOTES.md). The search
    therefore runs until a constraint first becomes active, then for `iters` more
    iterations, and never for more than `max_iters`. Set max_iters = iters for the literal
    200-iteration search.
    """
    p = sum(t.numel() for t in theta)
    xs = [to_input(x) for x, _ in constraints]
    ys = [torch.from_numpy(np.asarray(y)).long() for _, y in constraints]
    ev = [rng.choice(len(y), size=min(batch, len(y)), replace=False) for y in ys]
    units = 0
    with torch.no_grad():
        nominal = [float(soft_accuracy(theta, theta, xs[j][ev[j]], ys[j][ev[j]])) for j in range(len(ys))]
    units += sum(len(e) for e in ev)  # zero-width box: one ordinary forward pass per example
    active = [j for j in range(len(ys)) if nominal[j] >= min_acc]
    info = {"nominal_soft_acc": nominal, "active_constraints": active, "min_acc": min_acc, "checks": []}
    if not active:
        info.update(units=units, reason="no constraint is met by the current weights")
        return None, None, info

    lo = [t.clone().requires_grad_(True) for t in theta]
    hi = [t.clone().requires_grad_(True) for t in theta]
    lam = {j: 0.0 for j in active}
    best, best_size, first_active, it = None, -1.0, None, 0
    while it < max_iters and (first_active is None or it < first_active + iters):
        it += 1
        softs = {}
        for j in active:
            idx = rng.integers(0, len(ys[j]), size=min(batch, len(ys[j])))
            softs[j] = soft_accuracy(lo, hi, xs[j][idx], ys[j][idx])
            units += IBP_TRAIN_UNITS * len(idx)
        for j in active:  # Eq. 5, dual step first
            lam[j] = max(0.0, lam[j] + eta_d * (min_acc - softs[j].item()))
        if first_active is None and any(v > 0 for v in lam.values()):
            first_active = it
        lagr = sum(lam[j] * softs[j] for j in active)
        grads = torch.autograd.grad(lagr, lo + hi)
        with torch.no_grad():  # Eq. 6, primal step with the new multipliers
            for i, t in enumerate(theta):
                lo[i] += eta_p * (-1.0 / p + grads[i])
                hi[i] += eta_p * (1.0 / p + grads[len(theta) + i])
                torch.minimum(lo[i], t, out=lo[i])  # the nominal weights stay inside the box
                torch.maximum(hi[i], t, out=hi[i])
            if it % period == 0:
                worst = min(soft_accuracy(lo, hi, xs[j][ev[j]], ys[j][ev[j]]).item() for j in active)
                units += IBP_FORWARD_UNITS * sum(len(ev[j]) for j in active)
                size = mean_width(lo, hi)
                if len(info["checks"]) < 400:
                    info["checks"].append([it, round(worst, 4), size])
                if worst >= min_acc and size > best_size:
                    best, best_size = ([l.detach().clone() for l in lo], [h.detach().clone() for h in hi]), size
    info.update(
        units=units,
        iterations=it,
        first_active_iteration=first_active,
        final_lam=[lam[j] for j in active],
        mean_width=best_size if best else None,
    )
    if best is None:
        info["reason"] = "no saved box satisfies the constraints"
        return None, None, info
    info["mean_radius_per_layer"] = [float((h - l).mean() / 2) for l, h in zip(*best)]
    return best[0], best[1], info


class LIDMixin:
    """The `lid` arm, to be combined with arms.Arm (which supplies model, opt, ledger, rng,
    cfg, _sgd). cfg["memory"] == 0 runs the paper's Algorithm 1. cfg["memory"] > 0 runs its
    buffer variant (Algorithm 2) with a buffer of that many held-out examples.

    Optional cfg keys, with the paper's values as defaults where the paper states one:
    lid_min_acc (0.65), lid_iters (200), lid_period (20), lid_eta_p (0.33), lid_eta_d (0.01),
    lid_batch (400), lid_max_iters (5000; see compute_lid), lid_k (200), lid_target_acc (0.65), lid_max_calls (7),
    lid_cert_n (certificate examples per task without a buffer; default: the whole pool).
    """

    def __init__(self, cfg, rng, ledger):
        super().__init__(cfg, rng, ledger)
        g = cfg.get
        self.min_acc = float(g("lid_min_acc", 0.65))
        self.lid_kw = dict(
            iters=int(g("lid_iters", 200)),
            period=int(g("lid_period", 20)),
            eta_p=float(g("lid_eta_p", 0.33)),
            eta_d=float(g("lid_eta_d", 0.01)),
            batch=int(g("lid_batch", 400)),
            max_iters=int(g("lid_max_iters", 5000)),
        )
        self.target_acc = float(g("lid_target_acc", 0.65))
        self.max_calls = int(g("lid_max_calls", 7))
        self.cert_n = g("lid_cert_n", None)
        T = cfg["n_tasks"]
        self.buffer_per_task = int(g("memory", 0)) // T
        self.fit_k = min(int(g("lid_k", 200)), self.buffer_per_task // 2)
        self.box = None  # (lo, hi): the intersection of every box computed so far
        self.buf = {}  # task -> (fit_x, fit_y, cert_x, cert_y), held-out pool rows only
        self.certificates = []  # one record per finished task
        self.lid_log = []
        self.calls = []
        self.lid_units = 0
        self.floors_declared = T * (T + 1) // 2 if self.buffer_per_task else T

    # --- projected training (the paper's PGD) ---------------------------------------
    def _project(self):
        if self.box is None:
            return
        with torch.no_grad():
            for prm, l, h in zip(self.model.parameters(), *self.box):
                prm.copy_(torch.minimum(torch.maximum(prm, l), h))

    def step(self, xb, yb):
        self._sgd(xb, yb)
        self._project()
        self.ledger.charge(3 * len(yb))

    def _train_pass(self, task):
        """One more pass over the current task inside the current box, with the same budget
        as the harness gives a task (Algorithm 2 reruns PGD after each buffer call)."""
        budget, used, n = self.cfg["epochs"] * len(task.y_train) * 3, 0, len(task.y_train)
        order, pos = self.rng.permutation(n), 0
        while used + 3 * self.batch <= budget:
            if pos + self.batch > n:
                order, pos = self.rng.permutation(n), 0
            idx = order[pos : pos + self.batch]
            pos += self.batch
            self.step(task.x_train[idx], task.y_train[idx])
            used += 3 * len(idx)

    def _curr_acc(self, task) -> float:
        idx = self.rng.choice(len(task.y_train), size=min(400, len(task.y_train)), replace=False)
        self.ledger.charge(len(idx))
        with torch.no_grad():
            pred = self.model(to_input(task.x_train[idx])).argmax(1).numpy()
        return float((pred == task.y_train[idx]).mean())

    # --- boxes ---------------------------------------------------------------------
    def _lid(self, constraints, why):
        theta = [prm.detach().clone() for prm in self.model.parameters()]
        lo, hi, info = compute_lid(theta, constraints, self.min_acc, self.rng, **self.lid_kw)
        self.ledger.charge(info["units"])
        self.lid_units += info["units"]
        info["why"] = why
        self.lid_log.append(info)
        return lo, hi

    def _intersect(self, lo, hi):
        if self.box is None:
            self.box = (lo, hi)
        else:
            self.box = (
                [torch.maximum(a, b) for a, b in zip(self.box[0], lo)],
                [torch.minimum(a, b) for a, b in zip(self.box[1], hi)],
            )

    def _count_certified(self, x, y) -> int:
        """Held-out examples that every model in the current box classifies correctly.
        Without a box nothing constrains later training, so nothing is certified."""
        if self.box is None:
            return 0
        self.ledger.charge(IBP_FORWARD_UNITS * len(y))
        self.lid_units += IBP_FORWARD_UNITS * len(y)
        with torch.no_grad():
            ok = certified(self.box[0], self.box[1], to_input(x), torch.from_numpy(np.asarray(y)).long())
        return int(ok.sum())

    # --- end of a task -------------------------------------------------------------
    def end_task(self, t, task):
        calls = 0
        if self.buffer_per_task and t > 0:  # Algorithm 2: free up room if the new task is not learned
            while calls < self.max_calls and self._curr_acc(task) < self.target_acc:
                calls += 1
                lo, hi = self._lid([(self.buf[i][0], self.buf[i][1]) for i in range(t)], f"buffer call {calls} in task {t}")
                if lo is None:
                    break
                self.box = (lo, hi)  # the recomputed box replaces the old one
                self._train_pass(task)
        self.calls.append(calls)

        # Algorithm 1, lines 7 and 8: box for the task just learned, intersected with the old one.
        lo, hi = self._lid([(task.x_train, task.y_train)], f"end of task {t}")
        if lo is not None:
            self._intersect(lo, hi)
            self._project()

        # Certificate on held-out pool rows that were neither trained on nor used for a box.
        n_pool = len(task.y_pool)
        if self.buffer_per_task:
            rows = self.rng.choice(n_pool, size=self.buffer_per_task, replace=False)
            fit, cert = rows[: self.fit_k], rows[self.fit_k :]
            self.buf[t] = (task.x_pool[fit], task.y_pool[fit], task.x_pool[cert], task.y_pool[cert])
            rec = {"after_task": t, "tasks": {}}
            for i in range(t + 1):
                rec["tasks"][str(i)] = {"certified": self._count_certified(self.buf[i][2], self.buf[i][3]), "n": len(self.buf[i][3])}
        else:
            n = n_pool if self.cert_n is None else min(int(self.cert_n), n_pool)
            rows = self.rng.choice(n_pool, size=n, replace=False)
            k = self._count_certified(task.x_pool[rows], task.y_pool[rows])
            rec = {"after_task": t, "tasks": {str(t): {"certified": k, "n": n}}}
        self.certificates.append(rec)

    def memory_bytes(self):
        box = 2 * sum(prm.numel() for prm in self.model.parameters()) * 4 if self.box is not None else 0
        return int(len(self.buf) * self.buffer_per_task * EXAMPLE_BYTES + box)

    def extra(self):
        inside = True
        if self.box is not None:
            inside = all(
                bool(((prm >= l) & (prm <= h)).all()) for prm, l, h in zip(self.model.parameters(), *self.box)
            )
        return {
            "algorithm": 2 if self.buffer_per_task else 1,
            "min_acc": self.min_acc,
            "buffer_per_task": self.buffer_per_task,
            "fit_per_task": self.fit_k if self.buffer_per_task else 0,
            "certificates": self.certificates,
            "floors_declared": self.floors_declared,
            "buffer_calls_per_task": self.calls,
            "lid_units": int(self.lid_units),
            "box_bytes": 2 * sum(prm.numel() for prm in self.model.parameters()) * 4 if self.box is not None else 0,
            "buffer_bytes": int(len(self.buf) * self.buffer_per_task * EXAMPLE_BYTES),
            "final_weights_inside_box": inside,
            "box_mean_radius_per_layer": [float((h - l).mean() / 2) for l, h in zip(*self.box)] if self.box else None,
            "lid_log": self.lid_log,
        }
