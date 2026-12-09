"""Stage S0 reference gate: exact integer inference plus a statistical floor check.

This Python file is the *reference*; the Lean checker (src/ContinualGate.lean, Stage S0,
not written yet) must reproduce `int_forward` and `bound_lb` exactly.

Quantization (fixed point, scale 2^S):
  W_int = round(W * 2^S), b_int = round(b * 255 * 2^S).
  With h_int = pixels (scale 1/255), acc = W_int @ h_int + b_int ~= 255 * 2^S * (W x + b).
  Hidden layers: h_int = floor(relu(acc) / 2^S), which keeps scale 1/255.
  Output layer: logits = acc; prediction = first index of the max (declared tie rule).
All arithmetic is int64, so it is exact and deterministic.

Certificate (per finished task j, see PILLAR_PLAN.md section 3, S0):
  * When task j finishes, its floor f_j = LB(correct_j, n_j) for the deployed model.
  * A later update is ACCEPTED only if LB(correct_j', n_j) >= f_j - eps for every
    finished task j.
  * Each LB uses confidence delta_each = delta / max_evaluations, where
    max_evaluations is declared before the run (union bound over every bound ever
    computed, because the same audit set is reused adaptively). If the declared
    number would be exceeded, the gate rejects everything from then on.
  Claim, with probability >= 1 - delta over the audit draws: every accepted model has
  population accuracy >= f_j - eps on every finished task j, and f_j is itself a
  valid lower bound on the accuracy the model had when task j finished.
"""
from __future__ import annotations

import math
from dataclasses import dataclass, field

import numpy as np

SCALE_BITS = 12


def quantize(linear_layers) -> list[tuple[np.ndarray, np.ndarray]]:
    """linear_layers: list of (weight float array (out,in), bias float array (out,))."""
    s = float(2**SCALE_BITS)
    q = []
    for w, b in linear_layers:
        q.append(
            (
                np.rint(np.asarray(w, dtype=np.float64) * s).astype(np.int64),
                np.rint(np.asarray(b, dtype=np.float64) * 255.0 * s).astype(np.int64),
            )
        )
    return q


def int_forward(q, x_uint8: np.ndarray) -> np.ndarray:
    h = np.asarray(x_uint8, dtype=np.int64)
    for i, (w, b) in enumerate(q):
        acc = h @ w.T + b
        if i < len(q) - 1:
            h = np.maximum(acc, 0) >> SCALE_BITS  # floor division, operand is >= 0
        else:
            return acc
    raise ValueError("empty network")


def int_predict(q, x_uint8: np.ndarray) -> np.ndarray:
    return np.argmax(int_forward(q, x_uint8), axis=1)


def hoeffding_lb(k: int, n: int, delta: float) -> float:
    if n == 0:
        return 0.0
    return k / n - math.sqrt(math.log(1.0 / delta) / (2.0 * n))


def _binom_upper_tail(k: int, n: int, p: float) -> float:
    """P(Bin(n, p) >= k)."""
    if k <= 0:
        return 1.0
    if p <= 0.0:
        return 0.0
    if p >= 1.0:
        return 1.0
    lp, lq = math.log(p), math.log1p(-p)
    terms = [
        math.lgamma(n + 1) - math.lgamma(i + 1) - math.lgamma(n - i + 1) + i * lp + (n - i) * lq
        for i in range(k, n + 1)
    ]
    m = max(terms)
    return min(1.0, math.exp(m) * sum(math.exp(t - m) for t in terms))


def clopper_pearson_lb(k: int, n: int, delta: float) -> float:
    """One-sided exact lower bound: largest p with P(Bin(n,p) >= k) <= delta."""
    if n == 0 or k == 0:
        return 0.0
    lo, hi = 0.0, k / n
    for _ in range(100):
        mid = (lo + hi) / 2
        if _binom_upper_tail(k, n, mid) > delta:
            hi = mid
        else:
            lo = mid
    return lo


BOUNDS = {"hoeffding": hoeffding_lb, "clopper_pearson": clopper_pearson_lb}


@dataclass
class GateConfig:
    eps: float = 0.02
    delta: float = 0.05
    max_evaluations: int = 20000  # declared before the run; union-bound denominator
    bound: str = "hoeffding"  # hoeffding is the S0 Lean target; CP is tighter


@dataclass
class Gate:
    cfg: GateConfig
    audits: dict[int, tuple[np.ndarray, np.ndarray]] = field(default_factory=dict)
    floors: dict[int, float] = field(default_factory=dict)
    evaluations: int = 0
    queries: int = 0
    accepts: int = 0
    rejects: int = 0
    exhausted: bool = False

    @property
    def delta_each(self) -> float:
        return self.cfg.delta / self.cfg.max_evaluations

    def _lb(self, q, j: int) -> float:
        x, y = self.audits[j]
        if self.evaluations >= self.cfg.max_evaluations:
            self.exhausted = True
            return -math.inf
        self.evaluations += 1
        k = int((int_predict(q, x) == y).sum())
        return BOUNDS[self.cfg.bound](k, len(y), self.delta_each)

    def audit_examples(self) -> int:
        return sum(len(y) for _, y in self.audits.values())

    def check(self, q) -> tuple[bool, dict[int, float]]:
        """Returns (accept, lower bounds). Costs one forward pass per audit example."""
        self.queries += 1
        lbs = {}
        ok = True
        for j in sorted(self.floors):
            lbs[j] = self._lb(q, j)
            if lbs[j] < self.floors[j] - self.cfg.eps:
                ok = False
        if self.exhausted:
            ok = False
        if ok:
            self.accepts += 1
        else:
            self.rejects += 1
        return ok, lbs

    def add_task(self, j: int, x_audit: np.ndarray, y_audit: np.ndarray, q) -> float:
        """Register a finished task and set its floor from the deployed model q."""
        self.audits[j] = (x_audit, y_audit)
        self.floors[j] = self._lb(q, j)
        return self.floors[j]
