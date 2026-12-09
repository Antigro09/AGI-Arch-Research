"""Lower confidence bounds for round 4 (results/round4/DECLARATION.md, sections 3 and 5).

Two kinds of statement, never mixed:

  claim 1  one floor per task. All N = T(T+1)/2 floors of a run hold at once with
           probability at least 95%, so each floor is computed at delta_each = 0.05 / N.
  claim 2  one bound, at delta = 0.05, on the unweighted mean over old tasks of the
           final system's true accuracy.

Every function takes the audit outcomes (1 = correct, 0 = wrong) in the order in which the
audit examples are stored, which is fixed before the run. No bound here looks at the
outcomes to choose its own parameters, except in the predictable way the betting bound
allows (each bet uses only earlier outcomes).

Theorems the bounds rest on are named in the docstrings. tests/test_round4.py checks the
coverage of each by exact enumeration or simulation.
"""
from __future__ import annotations

import math

import numpy as np

from gate import clopper_pearson_lb

DELTA = 0.05


def n_floors(T: int) -> int:
    return T * (T + 1) // 2


def delta_each(T: int) -> float:
    """Claim 1's even split of the 5% over the N floors of a run (fixed in the declaration)."""
    return DELTA / n_floors(T)


# --- bounds for one mean from n independent values in [0, 1] ---------------------------
def cp(x, delta: float) -> float:
    """Clopper-Pearson, exact for independent 0/1 outcomes with one success rate."""
    x = np.asarray(x)
    return clopper_pearson_lb(int(x.sum()), len(x), delta)


def hoeffding(x, delta: float) -> float:
    """Hoeffding (1963), Theorem 2: mean - sqrt(ln(1/delta) / (2n)). Independent values in
    [0, 1]; the bound is on the average of their means."""
    x = np.asarray(x, dtype=float)
    return max(0.0, float(x.mean() - math.sqrt(math.log(1 / delta) / (2 * len(x)))))


def _kl(p: float, q: float) -> float:
    eps = 1e-15
    q = min(max(q, eps), 1 - eps)
    out = 0.0
    if p > 0:
        out += p * math.log(p / q)
    if p < 1:
        out += (1 - p) * math.log((1 - p) / (1 - q))
    return out


def kl(x, delta: float) -> float:
    """Chernoff-Hoeffding (Hoeffding 1963, Theorem 1): for independent values in [0, 1] whose
    means average to mu, P(mean >= mu + t) <= exp(-n KL(mu + t || mu)). The bound is the
    smallest q <= mean with n KL(mean || q) <= ln(1/delta). The values need not share one
    mean, so this also covers pooled audit examples of tasks with different accuracies."""
    x = np.asarray(x, dtype=float)
    n, m = len(x), float(x.mean())
    target = math.log(1 / delta) / n
    lo, hi = 0.0, m
    if _kl(m, 0.0) <= target:
        return 0.0
    for _ in range(60):  # KL(m || q) falls as q rises towards m
        mid = (lo + hi) / 2
        if _kl(m, mid) > target:
            lo = mid
        else:
            hi = mid
    return lo  # the side on which KL is still above the target: never above the true bound


def empirical_bernstein(x, delta: float) -> float:
    """Maurer and Pontil (2009), Theorem 4, applied to 1 - x: for independent, identically
    distributed values in [0, 1], with probability at least 1 - delta,
    mu >= mean - sqrt(2 V ln(2/delta) / n) - 7 ln(2/delta) / (3 (n - 1)),
    V the unbiased sample variance."""
    x = np.asarray(x, dtype=float)
    n = len(x)
    if n < 2:
        return 0.0
    v = float(x.var(ddof=1))
    l2 = math.log(2 / delta)
    return max(0.0, float(x.mean() - math.sqrt(2 * v * l2 / n) - 7 * l2 / (3 * (n - 1))))


def betting(x, delta: float, c: float = 0.5) -> float:
    """Betting bound in the style of Waudby-Smith and Ramdas (2024), one-sided.

    For a candidate mean m, K_t(m) = prod_{i<=t} (1 + lam_i(m) (x_i - m)) with
    lam_i(m) = min(b_i, c / m) >= 0, where b_i depends only on x_1..x_{i-1}. If the true mean
    is at most m, K is a non-negative supermartingale starting at 1, so by Ville's inequality
    it reaches 1/delta with probability at most delta. m is rejected if max_t K_t(m) >=
    1/delta. Every factor is non-increasing in m, so the rejected values form an interval
    [0, m*) and the bound is found by bisection; the returned value is a rejected one.
    Valid for independent values in [0, 1] with a common mean, read in a fixed order."""
    x = np.asarray(x, dtype=float)
    n = len(x)
    if n == 0:
        return 0.0
    # predictable plug-in bets: the variance estimate before x_i uses x_1..x_{i-1} only
    idx = np.arange(n)
    mu_incl = (0.5 + np.cumsum(x)) / (idx + 2.0)  # running mean including x_i
    sq = (x - mu_incl) ** 2
    var_prev = (0.25 + np.concatenate([[0.0], np.cumsum(sq)[:-1]])) / (idx + 1.0)
    b = np.sqrt(2 * math.log(1 / delta) / (n * var_prev))
    thresh = math.log(1 / delta)

    def rejected(m: float) -> bool:
        lam = np.minimum(b, c / m)
        return float(np.max(np.cumsum(np.log1p(lam * (x - m))))) >= thresh

    lo, hi = 1e-9, 1.0  # m = 1 is never rejected: every factor is at most 1 there
    if not rejected(lo):
        return 0.0
    for _ in range(50):
        mid = (lo + hi) / 2
        if rejected(mid):
            lo = mid
        else:
            hi = mid
    return lo


BOUNDS = {"cp": cp, "hoeffding": hoeffding, "kl": kl, "bernstein": empirical_bernstein, "betting": betting}


# --- claim 1: one floor per task ----------------------------------------------------------
def task_floor(outcomes, T: int, bound: str = "cp") -> float:
    """Floor of one task at one point of the run, at the shared level of claim 1."""
    return BOUNDS[bound](outcomes, delta_each(T))


def hierarchical_floors(outcomes_by_task, T: int) -> list[float]:
    """Attempt 1's "hierarchical" per-task floors: split each floor's delta in two, bound the
    average over the J given tasks from below (Chernoff-Hoeffding on the pooled examples)
    and every other task from above (Clopper-Pearson), and use
        p_j >= J * L_avg - sum_{i != j} U_i.
    Each floor uses delta_each(T) in total (half for the average, half shared by the J - 1
    upper bounds), so the family of N floors still holds at once at 95%. The floor of a
    task is the larger of this and nothing else: it is reported as it is."""
    J = len(outcomes_by_task)
    if len({len(o) for o in outcomes_by_task}) != 1:
        raise ValueError("the pooled mean is the task average only for equal audit sizes")
    d = delta_each(T)
    pooled = np.concatenate([np.asarray(o, dtype=float) for o in outcomes_by_task])
    l_avg = kl(pooled, d / 2)
    ups = []
    for o in outcomes_by_task:
        o = np.asarray(o)
        # upper bound on p_i = 1 - lower bound on the error rate
        ups.append(1.0 - clopper_pearson_lb(int(len(o) - o.sum()), len(o), (d / 2) / max(J - 1, 1)))
    return [max(0.0, J * l_avg - (sum(ups) - ups[j])) for j in range(J)]


# --- claim 2: one bound on the average over old tasks -------------------------------------
def avg_pooled_cp(outcomes_by_task, delta: float = DELTA) -> float:
    """Round 3's reading E: Clopper-Pearson on the pooled outcomes of the old tasks, with a
    guard. Needs the same number of audit examples per task, so that the pooled rate is the
    unweighted task average p_bar. S is the pooled number of correct outcomes, n their number.

    The per-task accuracies differ, so S is not binomial. Hoeffding (1956, Annals of
    Mathematical Statistics 27, Theorem 5 with b = 0): for an integer c >= n*p_bar,
    P(S <= c) is smallest when all success rates are equal, so
    P(S >= c + 1) <= P(Bin(n, p_bar) >= c + 1).

    The bound fails when it is above p_bar. Let s be the smallest count at which it is.
      p_bar > 1/n: P(Bin(n, p_bar) >= s) <= delta by the definition of Clopper-Pearson, and
        P(Bin(n, p_bar) >= ceil(n*p_bar)) > delta (checked in the tests for every n used), so
        s - 1 >= n*p_bar and the theorem gives P(S >= s) <= delta.
      p_bar <= 1/n: a bound below 1/n is replaced by 0, which cannot fail. A bound of at
        least 1/n needs a count s with P(Bin(n, 1/n) >= s) <= delta; that s is at least 2, so
        s - 1 >= 1 >= n*p_bar and the theorem gives
        P(S >= s) <= P(Bin(n, p_bar) >= s) <= P(Bin(n, 1/n) >= s) <= delta.
    tests/test_round4.py checks the coverage by exact enumeration with unequal rates."""
    sizes = {len(o) for o in outcomes_by_task}
    if len(sizes) != 1:
        raise ValueError("pooled Clopper-Pearson needs equal audit sizes per task")
    k = int(sum(int(np.asarray(o).sum()) for o in outcomes_by_task))
    n = sizes.pop() * len(outcomes_by_task)
    lb = clopper_pearson_lb(k, n, delta)
    return lb if lb >= 1.0 / n else 0.0


def avg_kl(outcomes_by_task, delta: float = DELTA) -> float:
    """Chernoff-Hoeffding on the pooled outcomes (equal audit sizes, so the pooled mean is
    the unweighted mean over tasks). No assumption that the tasks share an accuracy."""
    if len({len(o) for o in outcomes_by_task}) != 1:
        raise ValueError("the pooled mean is the task average only for equal audit sizes")
    return kl(np.concatenate([np.asarray(o, dtype=float) for o in outcomes_by_task]), delta)


def _per_index_average(outcomes_by_task) -> np.ndarray:
    """Y_i = average over tasks of the i-th audit outcome of each task. The Y_i are
    independent and identically distributed in [0, 1] with mean equal to the task average."""
    if len({len(o) for o in outcomes_by_task}) != 1:
        raise ValueError("per-index averages need equal audit sizes per task")
    return np.mean(np.stack([np.asarray(o, dtype=float) for o in outcomes_by_task]), axis=0)


def avg_bernstein(outcomes_by_task, delta: float = DELTA) -> float:
    return empirical_bernstein(_per_index_average(outcomes_by_task), delta)


def avg_betting(outcomes_by_task, delta: float = DELTA) -> float:
    return betting(_per_index_average(outcomes_by_task), delta)


AVG_BOUNDS = {"pooled_cp": avg_pooled_cp, "kl": avg_kl, "bernstein": avg_bernstein, "betting": avg_betting}


# --- the prior-art baseline's floors (declaration, section 6) -----------------------------
def count_floor(k: int, n: int, delta: float) -> float:
    """The better of the paper's Hoeffding bound and Clopper-Pearson on the same count."""
    if n == 0:
        return 0.0
    return max(clopper_pearson_lb(k, n, delta), max(0.0, k / n - math.sqrt(math.log(1 / delta) / (2 * n))))


def count_avg_floor(ks, ns, delta: float = DELTA) -> float:
    """One bound on the unweighted mean over tasks from certified counts. Hoeffding for the
    average of independent per-task means; with equal sample sizes also pooled
    Clopper-Pearson; the better of the two."""
    J = len(ks)
    if J == 0 or min(ns) == 0:
        return 0.0
    mean = sum(k / n for k, n in zip(ks, ns)) / J
    best = max(0.0, mean - math.sqrt(math.log(1 / delta) / 2 * sum(1.0 / (J * J * n) for n in ns)))
    if len(set(ns)) == 1:
        n = ns[0] * J
        lb = clopper_pearson_lb(int(sum(ks)), n, delta)
        best = max(best, lb if lb >= 1.0 / n else 0.0)
    return best
