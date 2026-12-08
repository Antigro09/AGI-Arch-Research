"""Learners ("arms") for Stage S1. Every arm uses the same MLP and the same compute
ledger, so budgets bind all of them (PILLAR_PLAN.md section 3, "Rules").

Compute units: 1 per example forward pass, 3 per example trained (forward + backward).
Every arm gets the same units per task. Extra passes an arm needs (teacher forwards,
Fisher estimates, gate evaluations) come out of that same budget.

Memory: every arm reports what it stores across tasks, in bytes. A stored MNIST
example costs 785 bytes (784 uint8 pixels + 1 label byte); a stored float32 costs 4.
Sample-based arms (er, cbr) are matched exactly at M examples. Regularizers (ewc,
si, lwf) cannot be shrunk to M, so their bytes are reported, not matched.

Hyperparameters marked DEV may be tuned on dev seeds only, then frozen in
PREREG_S1.md before any held-out run.
"""
from __future__ import annotations

import copy
import math

import numpy as np
import torch
import torch.nn as nn
import torch.nn.functional as F

from gate import Gate, GateConfig, int_predict, quantize
from lid import LIDMixin

EXAMPLE_BYTES = 785


def make_model(hidden: int = 400) -> nn.Sequential:
    return nn.Sequential(
        nn.Linear(784, hidden), nn.ReLU(), nn.Linear(hidden, hidden), nn.ReLU(), nn.Linear(hidden, 10)
    )


def to_input(x_uint8: np.ndarray) -> torch.Tensor:
    return torch.from_numpy(np.asarray(x_uint8)).float() / 255.0


def n_params(model: nn.Module) -> int:
    return sum(p.numel() for p in model.parameters())


class Ledger:
    def __init__(self):
        self.task_units = 0
        self.total_units = 0

    def charge(self, units: int):
        self.task_units += units
        self.total_units += units

    def new_task(self):
        self.task_units = 0


class Arm:
    name = "base"
    offline = False

    def __init__(self, cfg: dict, rng: np.random.Generator, ledger: Ledger):
        self.cfg = cfg
        self.rng = rng
        self.ledger = ledger
        self.model = make_model(cfg["hidden"])
        self.opt = torch.optim.Adam(self.model.parameters(), lr=cfg["lr"])
        self.batch = cfg["batch"]

    # --- hooks -----------------------------------------------------------------
    def begin_task(self, t: int, task) -> None:
        pass

    def end_task_reserve(self, t: int, task) -> int:
        """Units end_task will spend; the runner reserves them from the task budget."""
        return 0

    def end_task(self, t: int, task) -> None:
        pass

    def step_cost(self) -> int:
        return 3 * self.batch

    def step(self, xb: np.ndarray, yb: np.ndarray) -> None:
        self._sgd(xb, yb)
        self.ledger.charge(3 * len(yb))

    def predict(self, x_uint8: np.ndarray) -> np.ndarray:
        with torch.no_grad():
            return self.model(to_input(x_uint8)).argmax(1).numpy()

    def memory_bytes(self) -> int:
        return 0

    def extra(self) -> dict:
        return {}

    # --- helpers ---------------------------------------------------------------
    def _loss(self, x: torch.Tensor, y: torch.Tensor) -> torch.Tensor:
        return F.cross_entropy(self.model(x), y)

    def _sgd(self, xb, yb, extra_loss=None):
        self.opt.zero_grad()
        loss = self._loss(to_input(xb), torch.from_numpy(np.asarray(yb)))
        if extra_loss is not None:
            loss = loss + extra_loss()
        loss.backward()
        self.opt.step()
        return loss.item()


class FineTune(Arm):
    """Lower bound: plain sequential training."""

    name = "finetune"


class Joint(Arm):
    """Offline upper bound: all tasks shuffled together, same total compute."""

    name = "joint"
    offline = True

    def memory_bytes(self) -> int:
        return -1  # unbounded; it is an oracle, not a continual learner


class Cumulative(Arm):
    """Continual oracle: unbounded replay of everything seen. Used for the gate
    feasibility check (an oracle must be able to pass G1)."""

    name = "cumulative"

    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.xs, self.ys = [], []

    def begin_task(self, t, task):
        self.xs.append(task.x_train)
        self.ys.append(task.y_train)
        self.all_x = np.concatenate(self.xs)
        self.all_y = np.concatenate(self.ys)

    def step(self, xb, yb):
        idx = self.rng.integers(0, len(self.all_y), size=len(yb))
        self._sgd(self.all_x[idx], self.all_y[idx])
        self.ledger.charge(3 * len(yb))

    def memory_bytes(self):
        return int(sum(len(y) for y in self.ys) * EXAMPLE_BYTES)


class Replay(Arm):
    """Experience replay with a reservoir buffer of `capacity` examples.
    Each step: half new data, half replay (all new while the buffer is empty).
    Matched compute: the batch size stays `batch` in total."""

    name = "er"

    def __init__(self, cfg, rng, ledger, capacity=None):
        super().__init__(cfg, rng, ledger)
        self.capacity = cfg["memory"] if capacity is None else capacity
        self.bx = np.zeros((max(self.capacity, 0), 784), dtype=np.uint8)
        self.by = np.zeros((max(self.capacity, 0),), dtype=np.int64)
        self.filled = 0
        self.seen = 0

    def new_batch_size(self):
        return self.batch if self.filled == 0 else self.batch // 2

    def _reservoir(self, xb, yb):
        for x, y in zip(xb, yb):
            if self.filled < self.capacity:
                self.bx[self.filled], self.by[self.filled] = x, y
                self.filled += 1
            else:
                j = self.rng.integers(0, self.seen + 1)
                if j < self.capacity:
                    self.bx[j], self.by[j] = x, y
            self.seen += 1

    def step(self, xb, yb):
        if self.filled > 0:
            k = self.batch - len(yb)
            idx = self.rng.integers(0, self.filled, size=k)
            x = np.concatenate([xb, self.bx[idx]])
            y = np.concatenate([yb, self.by[idx]])
        else:
            x, y = xb, yb
        self._sgd(x, y)
        self.ledger.charge(3 * len(y))
        self._reservoir(xb, yb)

    def memory_bytes(self):
        return int(self.capacity * EXAMPLE_BYTES)


class EWC(Arm):
    """Online EWC with a diagonal empirical Fisher (true labels). DEV: lam, gamma."""

    name = "ewc"

    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.lam = self.cfg.get("ewc_lambda", 5000.0)
        self.gamma = self.cfg.get("ewc_gamma", 1.0)
        self.n_fisher = self.cfg.get("ewc_fisher_samples", 200)
        self.fisher = None
        self.anchor = None

    def _penalty(self):
        if self.fisher is None:
            return torch.zeros(())
        s = 0.0
        for p, f, a in zip(self.model.parameters(), self.fisher, self.anchor):
            s = s + (f * (p - a) ** 2).sum()
        return 0.5 * self.lam * s

    def step(self, xb, yb):
        self._sgd(xb, yb, self._penalty)
        self.ledger.charge(3 * len(yb))

    def end_task_reserve(self, t, task):
        return 3 * min(self.n_fisher, len(task.y_train))

    def end_task(self, t, task):
        idx = self.rng.choice(len(task.y_train), size=min(self.n_fisher, len(task.y_train)), replace=False)
        new = [torch.zeros_like(p) for p in self.model.parameters()]
        for i in idx:  # per-example gradients for the empirical Fisher
            self.model.zero_grad()
            self._loss(to_input(task.x_train[i : i + 1]), torch.from_numpy(task.y_train[i : i + 1])).backward()
            for n, p in zip(new, self.model.parameters()):
                n += p.grad.detach() ** 2 / len(idx)
        self.ledger.charge(3 * len(idx))
        if self.fisher is None:
            self.fisher = new
        else:
            self.fisher = [self.gamma * f + n for f, n in zip(self.fisher, new)]
        self.anchor = [p.detach().clone() for p in self.model.parameters()]

    def memory_bytes(self):
        return 2 * n_params(self.model) * 4 if self.fisher is not None else 0


class SI(Arm):
    """Synaptic Intelligence (Zenke et al. 2017). DEV: c, xi."""

    name = "si"

    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.c = self.cfg.get("si_c", 1.0)
        self.xi = self.cfg.get("si_xi", 0.1)
        self.omega = [torch.zeros_like(p) for p in self.model.parameters()]
        self.Omega = [torch.zeros_like(p) for p in self.model.parameters()]
        self.anchor = [p.detach().clone() for p in self.model.parameters()]
        self.start = None

    def begin_task(self, t, task):
        self.start = [p.detach().clone() for p in self.model.parameters()]
        self.omega = [torch.zeros_like(p) for p in self.model.parameters()]

    def _penalty(self):
        s = 0.0
        for p, O, a in zip(self.model.parameters(), self.Omega, self.anchor):
            s = s + (O * (p - a) ** 2).sum()
        return self.c * s

    def step(self, xb, yb):
        before = [p.detach().clone() for p in self.model.parameters()]
        self.opt.zero_grad()
        task_loss = self._loss(to_input(xb), torch.from_numpy(yb))
        (task_loss + self._penalty()).backward()
        grads = [p.grad.detach().clone() for p in self.model.parameters()]
        self.opt.step()
        for w, g, b, p in zip(self.omega, grads, before, self.model.parameters()):
            w -= g * (p.detach() - b)  # path integral (uses the total-loss gradient)
        self.ledger.charge(3 * len(yb))

    def end_task(self, t, task):
        for O, w, s, p in zip(self.Omega, self.omega, self.start, self.model.parameters()):
            O += w / ((p.detach() - s) ** 2 + self.xi)
        self.anchor = [p.detach().clone() for p in self.model.parameters()]

    def memory_bytes(self):
        return 4 * n_params(self.model) * 4  # Omega, anchor, omega, task start


class LwF(Arm):
    """Learning without Forgetting, class-IL form: distill the previous model's
    logits on the classes seen so far. DEV: alpha, T."""

    name = "lwf"

    def __init__(self, *a, **k):
        super().__init__(*a, **k)
        self.alpha = self.cfg.get("lwf_alpha", 1.0)
        self.T = self.cfg.get("lwf_T", 2.0)
        self.teacher = None
        self.old_classes: list[int] = []

    def begin_task(self, t, task):
        if t > 0:
            self.teacher = copy.deepcopy(self.model).eval()

    def end_task(self, t, task):
        self.old_classes = sorted(set(self.old_classes) | set(task.classes))

    def step_cost(self):
        return 4 * self.batch if self.teacher is not None else 3 * self.batch

    def step(self, xb, yb):
        x = to_input(xb)
        y = torch.from_numpy(np.asarray(yb))
        self.opt.zero_grad()
        logits = self.model(x)  # one student forward serves both loss terms
        loss = F.cross_entropy(logits, y)
        if self.teacher is not None:
            with torch.no_grad():
                t_logits = self.teacher(x)[:, self.old_classes]
            s_logits = logits[:, self.old_classes]
            loss = loss + self.alpha * (self.T**2) * F.kl_div(
                F.log_softmax(s_logits / self.T, 1), F.softmax(t_logits / self.T, 1), reduction="batchmean"
            )
        loss.backward()
        self.opt.step()
        self.ledger.charge((4 if self.teacher is not None else 3) * len(yb))

    def memory_bytes(self):
        return n_params(self.model) * 4 if self.teacher is not None else 0


class CertifiedBacktrackingReplay(Replay):
    """Candidate S1a. ER proposes; every K steps the S0 gate checks the quantized
    weights against every finished task's audit floor. On REJECT, halve the step
    toward the last accepted weights, up to `retries` times, else revert.

    Deployed model = last ACCEPTED weights, evaluated with exact integer inference.
    Memory: audit sets are paid for out of M. audit_per_task =
    floor(audit_share * M / n_tasks), replay capacity = M - audit_per_task * n_tasks.
    Gate forward passes are charged to the compute budget.
    DEV: K, retries, audit_share, eps.
    """

    name = "cbr"

    def __init__(self, cfg, rng, ledger):
        M, T = cfg["memory"], cfg["n_tasks"]
        self.audit_per_task = int(math.floor(cfg.get("audit_share", 0.5) * M / T))
        capacity = M - self.audit_per_task * T
        if self.audit_per_task < 1 or capacity < 1:
            raise ValueError(f"cbr infeasible at M={M}: audit/task={self.audit_per_task}, replay={capacity}")
        super().__init__(cfg, rng, ledger, capacity=capacity)
        self.K = cfg.get("cbr_K", 50)
        self.retries = cfg.get("cbr_retries", 3)
        self.gate = Gate(
            GateConfig(
                eps=cfg.get("eps", 0.02),
                delta=cfg.get("delta", 0.05),
                max_evaluations=cfg.get("max_evaluations", 20000),
                bound=cfg.get("bound", "hoeffding"),
            )
        )
        self.accepted = copy.deepcopy(self.model.state_dict())
        self.steps_since = 0
        self.backtracks = 0
        self.reverts = 0
        self.lb_trace: list[dict] = []

    def _q(self):
        lin = [m for m in self.model if isinstance(m, nn.Linear)]
        return quantize([(m.weight.detach().numpy(), m.bias.detach().numpy()) for m in lin])

    def _gate_cost(self):
        return self.gate.audit_examples()

    def step_cost(self):
        # worst case: a training step plus a full gate round with all retries
        return 3 * self.batch + (1 + self.retries) * self._gate_cost()

    def _blend_toward_accepted(self, frac):
        cur = self.model.state_dict()
        new = {k: self.accepted[k] + frac * (cur[k] - self.accepted[k]) for k in cur}
        self.model.load_state_dict(new)

    def _gate_round(self):
        if not self.gate.floors:  # nothing to protect yet
            self.accepted = copy.deepcopy(self.model.state_dict())
            return
        for attempt in range(self.retries + 1):
            self.ledger.charge(self._gate_cost())
            ok, lbs = self.gate.check(self._q())
            if ok:
                self.accepted = copy.deepcopy(self.model.state_dict())
                return
            if attempt < self.retries:
                self.backtracks += 1
                self._blend_toward_accepted(0.5)
        self.reverts += 1
        self.model.load_state_dict(self.accepted)

    def step(self, xb, yb):
        super().step(xb, yb)
        self.steps_since += 1
        if self.steps_since >= self.K:
            self.steps_since = 0
            self._gate_round()

    def end_task_reserve(self, t, task):
        return (1 + self.retries) * self._gate_cost() + self.audit_per_task

    def end_task(self, t, task):
        self._gate_round()  # final check so the deployed model is certified
        self.model.load_state_dict(self.accepted)
        idx = self.rng.choice(len(task.y_pool), size=self.audit_per_task, replace=False)
        self.ledger.charge(self.audit_per_task)
        floor = self.gate.add_task(t, task.x_pool[idx], task.y_pool[idx], self._q())
        self.lb_trace.append({"task": t, "floor": floor, "n_audit": int(self.audit_per_task)})

    def predict(self, x_uint8):
        lin_state = self.accepted
        model = make_model(self.cfg["hidden"])
        model.load_state_dict(lin_state)
        lin = [m for m in model if isinstance(m, nn.Linear)]
        q = quantize([(m.weight.detach().numpy(), m.bias.detach().numpy()) for m in lin])
        return int_predict(q, x_uint8)

    def memory_bytes(self):
        return int(self.cfg["memory"] * EXAMPLE_BYTES)

    def extra(self):
        g = self.gate
        return {
            "audit_per_task": self.audit_per_task,
            "replay_capacity": self.capacity,
            "floors": {str(k): v for k, v in g.floors.items()},
            "gate_queries": g.queries,
            "gate_evaluations": g.evaluations,
            "gate_accepts": g.accepts,
            "gate_rejects": g.rejects,
            "gate_exhausted": g.exhausted,
            "backtracks": self.backtracks,
            "reverts": self.reverts,
            "delta_each": g.delta_each,
            "eps": g.cfg.eps,
            "bound": g.cfg.bound,
        }


class ProvablySafeLID(LIDMixin, Arm):
    """Closest prior art (Elmecker-Plakolm et al., arXiv 2512.01899), reimplemented from
    the paper's text in lid.py because the authors' code is not public. LID_NOTES.md lists
    what is taken from the paper and what had to be chosen. memory = 0 runs the paper's
    Algorithm 1; memory > 0 runs its buffer variant (Algorithm 2)."""

    name = "lid"


ARMS = {
    c.name: c
    for c in [FineTune, Joint, Cumulative, Replay, EWC, SI, LwF, CertifiedBacktrackingReplay, ProvablySafeLID]
}
MEMORY_ARMS = {"er", "cbr"}
