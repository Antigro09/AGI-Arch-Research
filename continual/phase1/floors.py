"""Per-task Clopper-Pearson floors from saved outcomes (dev scoring of the audited arms).

The audit is write-only: no training decision reads an audit outcome. So the floors of a
run are a function of (a) the per-example outcomes of the deployed system on held-out
images and (b) which of those images are the audit set, fixed by the seed before the run.

Dev role: the held-out images are the dev validation split (45 per class, 450 per task),
never trained on. The audit set of task j is the first `a` entries of
default_rng([seed, 11, j]).permutation(n_j); the other images are the reference set, on
which accuracy is measured and compared with the floor (validity). The audit pool itself
is not touched in dev.

Floor (k, j), for j <= k: Clopper-Pearson lower bound at 0.05 / N, N = T(T+1)/2, on the
outcomes of the system after task k on task j's audit set.
F1 = mean over old tasks j < T-1 of the final floors (k = T-1), as in Phase 0.
"""
from __future__ import annotations

import os
import sys

import numpy as np

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from gate import clopper_pearson_lb  # noqa: E402

DELTA = 0.05


def audit_index(seed: int, j: int, n: int, a: int) -> np.ndarray:
    if a > n:
        raise ValueError(f"audit size {a} exceeds the {n} held-out images of task {j}")
    return np.random.default_rng([seed, 11, j]).permutation(n)[:a]


def score(correct: dict, seed: int, a: int, T: int) -> dict:
    """correct["after{k}_task{j}"] = bool array over task j's held-out images."""
    N = T * (T + 1) // 2
    floors = np.full((T, T), np.nan)
    ref = np.full((T, T), np.nan)
    aud = np.full((T, T), np.nan)
    for k in range(T):
        for j in range(k + 1):
            c = np.asarray(correct[f"after{k}_task{j}"]).astype(bool)
            ia = audit_index(seed, j, len(c), a)
            mask = np.zeros(len(c), dtype=bool)
            mask[ia] = True
            floors[k, j] = clopper_pearson_lb(int(c[mask].sum()), a, DELTA / N)
            aud[k, j] = c[mask].mean()
            ref[k, j] = c[~mask].mean() if (~mask).any() else np.nan
    final = floors[T - 1]
    return {
        "a": a, "n_floors": N,
        "floors": floors.tolist(), "audit_acc": aud.tolist(), "reference_acc": ref.tolist(),
        "F1": float(100 * np.mean(final[: T - 1])),
        "mean_final_floor_all_tasks": float(100 * np.mean(final)),
        "min_final_floor": float(100 * np.min(final)),
        "final_violations_vs_reference": int(np.sum(final[: T - 1] > ref[T - 1, : T - 1])),
        "any_violation_vs_reference": int(np.nansum(floors > ref)),
    }
