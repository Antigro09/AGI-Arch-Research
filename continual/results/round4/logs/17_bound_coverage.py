"""Brute-force Monte Carlo coverage test of the two bounds the frozen variant reports.

Asked for by the owner before locking (LOG.md, note N16). Written and committed before it was
run. It trains nothing and reads no dataset and no result file. It simulates audit outcomes
from accuracies that are known, puts them through the bound code of the harness
(bounds_round4.task_floor and bounds_round4.avg_pooled_cp, the functions the scoring calls),
and counts how often a bound ends above the truth.

What "coverage" means here
- Claim 1: a run has N = T(T+1)/2 floors (after task t, one for each task 0 to t), each a
  Clopper-Pearson bound at 5%/N on 600 audit outcomes. A run is covered if EVERY one of its N
  floors is at or below the true accuracy it bounds. Declared: at least 95% of runs.
- Claim 2: one pooled Clopper-Pearson bound at 5% on the outcomes of the old tasks (all but
  the last). A run is covered if the bound is at or below the true average old-task accuracy.
  Declared: at least 95% of runs.

Scenarios, fixed here before the run
- Shapes of the harness: T = 5 with 600 audit examples per task (Split-MNIST, Split CIFAR-10)
  and T = 10 with 600 (Permuted-MNIST).
- Named accuracy patterns (below) and RANDOM_PATTERNS random ones per shape.
- Claim 1 with two kinds of dependence between the floors of one task over time, because the
  same 600 examples are counted again after every later task: "independent" (fresh draws each
  time) and "same examples" (each example has one difficulty u; it is correct at a time when
  u is below the accuracy at that time, the strongest positive dependence).

Pass rule, fixed here before the run
- A scenario passes if its miss rate is not significantly above 5%: observed miss rate minus
  3.09 standard errors (one-sided 99.9%) is at most 0.05. The observed rate is printed too.
  The bounds are conservative, so the observed rate itself is expected to be at or under 5%.
- The bound code passes if every scenario passes.
- For patterns in which all tasks have one accuracy, the miss rate of the pooled bound is also
  computed exactly from the binomial distribution, as a check on the simulation itself.

Second part, not a pass/fail test: how often a correct bound is above MEASURED test accuracy.
Test accuracy is itself a sample. With audit and test examples drawn from one distribution
and the true accuracies of a pattern, the script counts how often the claim-2 bound is above
the test-set average, and how often any final old-task floor is above its test accuracy.
From that it gives the chance of the validity check's count (more than 3 such runs of 20).

Run from the repo root:  python -I continual/results/round4/logs/17_bound_coverage.py
Output: logs/17_bound_coverage.txt (printed) and logs/17_bound_coverage.json.
"""
import argparse
import json
import math
import os
import sys
from multiprocessing import Pool

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.dirname(HERE)
CONTINUAL = os.path.dirname(os.path.dirname(ROOT4))
sys.path.insert(0, CONTINUAL)

import bounds_round4 as B  # noqa: E402

N_AUDIT = 600
RNG_SEED = 20261209  # of this simulation only; unrelated to any benchmark seed
SIMS_CLAIM2 = 400_000
SIMS_CLAIM1 = 200_000
SIMS_RANDOM = 50_000
RANDOM_PATTERNS = 40
Z999 = 3.09
SHAPES = {"T = 5 (Split-MNIST, Split CIFAR-10)": 5, "T = 10 (Permuted-MNIST)": 10}
TEST_PER_TASK = {5: 2000, 10: 10000}

# Claim 2: true accuracy of each old task (J = T - 1 of them).
CLAIM2 = {
    5: {
        "all 0.02": [0.02] * 4,
        "all 0.14": [0.14] * 4,
        "all 0.50": [0.50] * 4,
        "all 0.90": [0.90] * 4,
        "all 0.97": [0.97] * 4,
        "CIFAR-like, as dev seed 4 (0.01, 0.07, 0.21, 0.21)": [0.01, 0.07, 0.21, 0.21],
        "two tasks forgotten (0, 0, 0.28, 0.26)": [0.0, 0.0, 0.28, 0.26],
        "one task carries the mean (0, 0, 0, 0.56)": [0.0, 0.0, 0.0, 0.56],
        "MNIST-like (0.85, 0.90, 0.93, 0.97)": [0.85, 0.90, 0.93, 0.97],
        "three perfect, one at 0.60": [1.0, 1.0, 1.0, 0.60],
        "mean below 1/n (0, 0, 0, 0.001)": [0.0, 0.0, 0.0, 0.001],
    },
    10: {
        "all 0.95": [0.95] * 9,
        "all 0.50": [0.50] * 9,
        "MNIST-like, 0.90 rising to 0.97": list(np.linspace(0.90, 0.97, 9)),
        "eight perfect, one at 0.50": [1.0] * 8 + [0.50],
        "eight forgotten, one at 0.90": [0.0] * 8 + [0.90],
    },
}


def traj(T, new, decay):
    """Accuracy of task j after task t: `new` when just learned, then down by the list `decay`."""
    return [[max(0.0, min(1.0, new - sum(decay[: t - j]))) for j in range(t + 1)] for t in range(T)]


# Claim 1: true accuracy of task j after task t, for every floor of a run.
def claim1_patterns(T):
    return {
        "all floors at 0.90": [[0.90] * (t + 1) for t in range(T)],
        "all floors at 0.50": [[0.50] * (t + 1) for t in range(T)],
        "MNIST-like: 0.99 when learned, 0.02 lower after each later task": traj(T, 0.99, [0.02] * T),
        "CIFAR-like: 0.72 when learned, then 0.25, 0.10, 0.03, 0.01": traj(T, 0.72, [0.47, 0.15, 0.07, 0.02] + [0.0] * T),
        "forgotten at once: 0.95 when learned, 0 afterwards": traj(T, 0.95, [0.95] + [0.0] * T),
    }


def _floor_row(args):
    k, T = args
    x = np.zeros(N_AUDIT, dtype=np.uint8)
    x[:k] = 1
    return B.task_floor(x, T, "cp")


def _pooled_row(args):
    k, J = args
    x = np.zeros(N_AUDIT * J, dtype=np.uint8)
    x[:k] = 1
    return B.avg_pooled_cp(list(x.reshape(J, N_AUDIT)))


def floor_table(pool, T):
    """The harness's claim-1 floor for every possible count of 600. The floor depends on the
    outcomes only through their count, so a table is the same function, not a shortcut."""
    return np.array(pool.map(_floor_row, [(k, T) for k in range(N_AUDIT + 1)], chunksize=16))


class PooledBound:
    """The harness's claim-2 bound by pooled count, computed on demand and remembered."""

    def __init__(self, pool, J):
        self.pool, self.J, self.known = pool, J, {}

    def __call__(self, counts):
        need = sorted(set(int(k) for k in np.unique(counts)) - set(self.known))
        if need:
            for k, v in zip(need, self.pool.map(_pooled_row, [(k, self.J) for k in need], chunksize=4)):
                self.known[k] = v
        table = np.zeros(max(self.known) + 1)
        for k, v in self.known.items():
            table[k] = v
        return table[counts]


def verdict(misses, sims):
    rate = misses / sims
    se = math.sqrt(max(rate * (1 - rate), 1e-12) / sims)
    return {"sims": int(sims), "misses": int(misses), "miss_rate": rate, "se": se,
            "lower_999": rate - Z999 * se, "passes": bool(rate - Z999 * se <= 0.05), "at_or_under_5_percent": bool(rate <= 0.05)}


def binom_pmf(n, p):
    k = np.arange(n + 1)
    if p <= 0.0:
        return (k == 0).astype(float)
    if p >= 1.0:
        return (k == n).astype(float)
    lg = np.array([math.lgamma(n + 1) - math.lgamma(i + 1) - math.lgamma(n - i + 1) for i in k])
    return np.exp(lg + k * math.log(p) + (n - k) * math.log1p(-p))


def claim2_scenario(rng, bound, ps, sims, test_n=None):
    ps = np.asarray(ps, dtype=float)
    k = sum(rng.binomial(N_AUDIT, p, size=sims) for p in ps)
    lb = bound(k)
    out = verdict(int((lb > ps.mean() + 1e-15).sum()), sims)
    out["mean_accuracy"] = float(ps.mean())
    out["mean_bound"] = float(lb.mean())
    if test_n:
        test = sum(rng.binomial(test_n, p, size=sims) / test_n for p in ps) / len(ps)
        out["bound_above_measured_test"] = float((lb > test).mean())
    return out


def claim1_scenario(rng, table, pattern, sims, dependence, test_n=None, chunk=2000):
    T = len(pattern)
    misses = single = 0
    above_test = 0
    floors_total = sum(len(row) for row in pattern)
    done = 0
    while done < sims:
        m = min(chunk, sims - done)
        any_miss = np.zeros(m, dtype=bool)
        final_above = np.zeros(m, dtype=bool)
        u = rng.random((m, T, N_AUDIT), dtype=np.float32) if dependence == "same examples" else None
        for t in range(T):
            for j in range(t + 1):
                p = pattern[t][j]
                k = (u[:, j, :] < p).sum(axis=1) if u is not None else rng.binomial(N_AUDIT, p, size=m)
                miss = table[k] > p + 1e-15
                single += int(miss.sum())
                any_miss |= miss
                if test_n and t == T - 1 and j < T - 1:
                    final_above |= table[k] > rng.binomial(test_n, p, size=m) / test_n
        misses += int(any_miss.sum())
        above_test += int(final_above.sum())
        done += m
    out = verdict(misses, sims)
    out["floors_per_run"] = floors_total
    out["single_floor_miss_rate"] = single / (sims * floors_total)
    out["single_floor_level"] = B.delta_each(T)
    if test_n:
        out["a_final_floor_above_measured_test"] = above_test / sims
    return out


def more_than(k, n, p):
    """P(Bin(n, p) > k)."""
    return float(binom_pmf(n, p)[k + 1:].sum())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--smoke", action="store_true", help="a few thousand runs on another random seed, to try the code; writes nothing")
    args = ap.parse_args()
    scale = 0.01 if args.smoke else 1.0
    rng = np.random.default_rng(RNG_SEED + (1 if args.smoke else 0))
    res = {"n_audit": N_AUDIT, "rng_seed": RNG_SEED, "pass_rule": "miss rate minus 3.09 standard errors at most 0.05", "claim1": {}, "claim2": {}, "smoke": args.smoke}
    lines = []
    w = lines.append

    with Pool(min(12, os.cpu_count() or 1)) as pool:
        w("# Monte Carlo coverage of the bounds (logs/17_bound_coverage.py)\n")
        w(f"600 audit examples per task. A miss is a bound above the true value. Declared: at most 5% of runs.")
        w(f"Pass rule, fixed before the run: miss rate minus 3.09 standard errors at most 0.05.\n")

        # ---- claim 2 -------------------------------------------------------------------
        w("## Claim 2: the pooled bound on the average old-task accuracy\n")
        for label, T in SHAPES.items():
            J = T - 1
            bound = PooledBound(pool, J)
            w(f"### {label}: {J} old tasks, {N_AUDIT * J} pooled outcomes\n")
            w("| True accuracy of the old tasks | True average | Runs | Misses | Miss rate | Exact miss rate | Passes | Bound above MEASURED test accuracy |")
            w("|---|---|---|---|---|---|---|---|")
            rows = {}
            for name, ps in CLAIM2[T].items():
                r = claim2_scenario(rng, bound, ps, int(SIMS_CLAIM2 * scale), TEST_PER_TASK[T])
                if len(set(ps)) == 1:  # one accuracy: the pooled count is binomial, so the miss rate is exact
                    n, q = N_AUDIT * J, ps[0]
                    ks = np.arange(max(0, int(n * q) - 5), min(n, int(n * q + 10 * math.sqrt(n * q * (1 - q)) + 10)) + 1)
                    first = ks[bound(ks) > q + 1e-15]  # the bound rises with the count: the smallest count that misses
                    r["exact_miss_rate"] = float(binom_pmf(n, q)[first[0]:].sum()) if len(first) else 0.0
                rows[name] = r
                w(f"| {name} | {r['mean_accuracy']:.4f} | {r['sims']:,} | {r['misses']:,} | {r['miss_rate']:.4f} | "
                  f"{('%.4f' % r['exact_miss_rate']) if 'exact_miss_rate' in r else ''} | {'yes' if r['passes'] else 'NO'} | {r['bound_above_measured_test']:.4f} |")
            worst = None
            rand = []
            for i in range(RANDOM_PATTERNS):
                kind = i % 4
                ps = (rng.random(J) if kind == 0 else rng.beta(8, 1, J) if kind == 1 else rng.beta(1, 8, J)
                      if kind == 2 else rng.choice([0.0, 1.0, rng.random()], size=J))
                r = claim2_scenario(rng, bound, ps, int(SIMS_RANDOM * scale))
                r["accuracies"] = [float(x) for x in ps]
                rand.append(r)
                if worst is None or r["miss_rate"] > worst["miss_rate"]:
                    worst = r
            w(f"| {RANDOM_PATTERNS} random patterns, the worst one | {worst['mean_accuracy']:.4f} | {worst['sims']:,} each | {worst['misses']:,} | {worst['miss_rate']:.4f} | | "
              f"{'yes' if all(r['passes'] for r in rand) else 'NO'} ({sum(r['passes'] for r in rand)} of {len(rand)} pass) | |")
            w("")
            res["claim2"][label] = {"named": rows, "random": rand}

        # ---- claim 1 -------------------------------------------------------------------
        w("## Claim 1: all floors of a run at once\n")
        for label, T in SHAPES.items():
            table = floor_table(pool, T)
            N = B.n_floors(T)
            w(f"### {label}: {N} floors per run, each at {B.delta_each(T):.6f}\n")
            w("| True accuracies | Dependence over time | Runs | Runs with any floor above the truth | Miss rate | Passes | Miss rate of one floor (its level) | A final old-task floor above MEASURED test accuracy |")
            w("|---|---|---|---|---|---|---|---|")
            rows = {}
            pats = claim1_patterns(T)
            for name, pat in pats.items():
                for dep in ("independent", "same examples"):
                    r = claim1_scenario(rng, table, pat, int(SIMS_CLAIM1 * scale), dep, TEST_PER_TASK[T])
                    rows[f"{name} / {dep}"] = r
                    w(f"| {name} | {dep} | {r['sims']:,} | {r['misses']:,} | {r['miss_rate']:.4f} | {'yes' if r['passes'] else 'NO'} | "
                      f"{r['single_floor_miss_rate']:.6f} ({r['single_floor_level']:.6f}) | {r['a_final_floor_above_measured_test']:.4f} |")
            rand = []
            for i in range(RANDOM_PATTERNS):
                pat = [[float(rng.random()) for _ in range(t + 1)] for t in range(T)]
                r = claim1_scenario(rng, table, pat, int(SIMS_RANDOM * scale), "independent" if i % 2 == 0 else "same examples")
                rand.append(r)
            worst = max(rand, key=lambda r: r["miss_rate"])
            w(f"| {RANDOM_PATTERNS} random patterns, the worst one | both | {worst['sims']:,} each | {worst['misses']:,} | {worst['miss_rate']:.4f} | "
              f"{'yes' if all(r['passes'] for r in rand) else 'NO'} ({sum(r['passes'] for r in rand)} of {len(rand)} pass) | {worst['single_floor_miss_rate']:.6f} ({worst['single_floor_level']:.6f}) | |")
            w("")
            res["claim1"][label] = {"named": rows, "random": rand}

    every = [r for part in ("claim1", "claim2") for shape in res[part].values() for r in list(shape["named"].values()) + shape["random"]]
    res["scenarios"] = len(every)
    res["scenarios_passing"] = int(sum(r["passes"] for r in every))
    res["scenarios_at_or_under_5_percent"] = int(sum(r["at_or_under_5_percent"] for r in every))
    res["worst_miss_rate"] = {c: max(r["miss_rate"] for shape in res[c].values() for r in list(shape["named"].values()) + shape["random"]) for c in ("claim1", "claim2")}
    res["passes"] = res["scenarios_passing"] == res["scenarios"]
    w("## Verdict\n")
    w(f"- Scenarios: {res['scenarios']}. Passing the rule: {res['scenarios_passing']}. With an observed miss rate at or under 5%: {res['scenarios_at_or_under_5_percent']}.")
    w(f"- Largest observed miss rate: claim 1 {res['worst_miss_rate']['claim1']:.4f}, claim 2 {res['worst_miss_rate']['claim2']:.4f}.")
    w(f"- **The bound code {'PASSES' if res['passes'] else 'FAILS'} the coverage test.**\n")

    # ---- how often a correct bound is above measured test accuracy ------------------------
    w("## A correct bound above measured test accuracy: how often by chance\n")
    w("Audit and test examples are drawn from one distribution here, and the bound is valid. Test accuracy")
    w("is measured on a finite test set, so it can fall below a bound that is below the truth.\n")
    cifar = res["claim2"]["T = 5 (Split-MNIST, Split CIFAR-10)"]["named"]["CIFAR-like, as dev seed 4 (0.01, 0.07, 0.21, 0.21)"]
    p2 = cifar["bound_above_measured_test"]
    c1 = res["claim1"]["T = 5 (Split-MNIST, Split CIFAR-10)"]["named"]
    p1 = max(v["a_final_floor_above_measured_test"] for k, v in c1.items() if k.startswith("CIFAR-like"))
    res["chance"] = {"claim2_cifar_like_per_run": p2, "claim2_at_least_one_of_5": 1 - (1 - p2) ** 5, "claim2_more_than_3_of_20": more_than(3, 20, p2),
                     "claim1_cifar_like_per_run": p1, "claim1_at_least_one_of_5": 1 - (1 - p1) ** 5, "claim1_more_than_3_of_20": more_than(3, 20, p1)}
    c = res["chance"]
    w(f"- Claim 2, CIFAR-like accuracies as in dev seed 4, test set of {TEST_PER_TASK[5]:,} per task: the bound is above measured test accuracy in")
    w(f"  {100 * p2:.1f}% of runs. At least one such run among 5: {100 * c['claim2_at_least_one_of_5']:.0f}%. More than 3 among 20 (the validity check): {100 * c['claim2_more_than_3_of_20']:.1f}%.")
    w(f"- Claim 1, CIFAR-like accuracies: a final old-task floor is above its measured test accuracy in {100 * p1:.2f}% of runs.")
    w(f"  At least one such run among 5: {100 * c['claim1_at_least_one_of_5']:.1f}%. More than 3 among 20: {100 * c['claim1_more_than_3_of_20']:.4f}%.")
    w("- These chances assume independent runs. The dev and held-out seeds share one audit pool and one test set per")
    w("  benchmark, so their runs are not independent in this respect.")
    text = "\n".join(lines) + "\n"
    print(text)
    if not args.smoke:
        with open(os.path.join(HERE, "17_bound_coverage.json"), "w") as fh:
            json.dump(res, fh, indent=1)
    return 0 if res["passes"] else 1


if __name__ == "__main__":
    sys.exit(main())
