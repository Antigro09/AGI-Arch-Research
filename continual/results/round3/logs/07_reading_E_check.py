"""Post hoc arithmetic, not a run: is reading E's pooled floor a valid floor for the average?

Reading E pools the audit examples of the old tasks (n per task, m tasks) and applies the
unchanged clopper_pearson_lb to the pooled count. The declaration said this is conservative
when the tasks have different accuracies and cited that from memory. This script checks it
by exact enumeration: for many accuracy vectors p_1..p_m it computes the exact distribution
of the pooled count (a sum of m independent binomials) and the exact probability that the
pooled floor exceeds the true average accuracy. That probability must be at most delta.

Usage (from the repo root): python -I continual/results/round3/logs/07_reading_E_check.py continual
"""
import math
import sys

import numpy as np

sys.path.insert(0, sys.argv[1])
from gate import clopper_pearson_lb  # unchanged round-1 code

DELTA = 0.05
rng = np.random.default_rng(0)


def binom_pmf(n, p):
    if p >= 1.0:
        out = np.zeros(n + 1)
        out[n] = 1.0
        return out
    k = np.arange(n + 1)
    logc = np.array([math.lgamma(n + 1) - math.lgamma(i + 1) - math.lgamma(n - i + 1) for i in k])
    return np.exp(logc + k * math.log(p) + (n - k) * math.log1p(-p))


def failure_probability(ps, n, lb):
    pmf = np.array([1.0])
    for p in ps:
        pmf = np.convolve(pmf, binom_pmf(n, p))
    mean_acc = float(np.mean(ps))
    return float(sum(w for k, w in enumerate(pmf) if lb(k) > mean_acc))


print("| old tasks m | audit per task n | accuracy vectors tried | largest exact P(pooled floor > true average) | same accuracy on every task, largest |")
print("|---|---|---|---|---|")
worst_all = 0.0
for m, sizes in ((4, (10, 25, 50, 100, 200)), (9, (10, 25, 50, 100))):
    for n in sizes:
        N = n * m
        cache = {}

        def lb(k, N=N, cache=cache):
            if k not in cache:
                cache[k] = clopper_pearson_lb(k, N, DELTA)
            return cache[k]

        vectors = [list(rng.uniform(0.5, 1.0, size=m)) for _ in range(150)]
        vectors += [list(rng.uniform(0.85, 1.0, size=m)) for _ in range(150)]
        vectors += [[1.0] * (m - 1) + [q] for q in (0.5, 0.7, 0.9, 0.99)]  # one weak task
        vectors += [[1.0] * (m // 2) + [q] * (m - m // 2) for q in (0.6, 0.8, 0.95)]  # half and half
        worst = max(failure_probability(v, n, lb) for v in vectors)
        equal = max(failure_probability([q] * m, n, lb) for q in np.linspace(0.5, 0.995, 100))
        worst_all = max(worst_all, worst, equal)
        print(f"| {m} | {n} | {len(vectors)} | {worst:.4f} | {equal:.4f} |")
print()
print(f"largest failure probability found: {worst_all:.4f} (must be at most delta = {DELTA})")
print("PASS" if worst_all <= DELTA else "FAIL")
