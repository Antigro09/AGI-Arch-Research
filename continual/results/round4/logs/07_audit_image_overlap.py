"""How many images sit in the audit sets of two or more old tasks, and what that does to
claim 2's pooled bound.

On Permuted-MNIST every task uses the same MNIST images under its own pixel order, and each
task has its own random audit pool. The audit sets of two tasks can therefore contain the
same image. Within one task's audit set every image is distinct, so the per-task floors of
claim 1 are not affected. Claim 2 pools the outcomes of all old tasks and treats them as
independent; two outcomes of one image may be correlated.

No training is run. The audit rows are recomputed from the seeds exactly as the arm draws
them (arms_round3.audit_order), on dev seeds 0 to 4 only.

Part B is exact arithmetic: the chance that the pooled Clopper-Pearson bound is above the
true average accuracy when all old tasks have the same accuracy p (the case in which the
bound is tight) and the outcomes of one image in several audit sets have pairwise
correlation rho. "Shift" is how far the bound would have to be lowered to be back at 5%.

Run from the repo root: python -I continual/results/round4/logs/07_audit_image_overlap.py
"""
import math
import os
import sys
from collections import Counter

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
CONTINUAL = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, CONTINUAL)

import data  # noqa: E402
import run_round3  # noqa: E402
from arms_round3 import audit_order  # noqa: E402
from gate import clopper_pearson_lb  # noqa: E402

SEEDS = [0, 1, 2, 3, 4]
DELTA = 0.05


def binom_pmf(n, p):
    k = np.arange(n + 1)
    lg = np.vectorize(math.lgamma)
    return np.exp(lg(n + 1.0) - lg(k + 1.0) - lg(n - k + 1.0) + k * math.log(p) + (n - k) * math.log1p(-p))


def conv_power(base, m):
    out, b = np.array([1.0]), base.copy()
    while m:
        if m & 1:
            out = np.convolve(out, b)
        b = np.convolve(b, b)
        m >>= 1
    return out


def pooled_dist(mult, p, rho):
    """Distribution of the pooled count. An image in c audit sets gives c outcomes: with
    probability rho they are one shared draw, otherwise c independent draws."""
    dist = binom_pmf(mult.get(1, 0), p)
    for c, m in mult.items():
        if c == 1 or m == 0:
            continue
        one = (1 - rho) * binom_pmf(c, p)
        one[0] += rho * (1 - p)
        one[c] += rho * p
        dist = np.convolve(dist, conv_power(one, m))
    return dist


def main():
    root = os.path.join(CONTINUAL, "data")
    for bench in ("split", "permuted"):
        tasks = data.load_benchmark(bench, root)
        indices, n_images = run_round3.source_indices(bench, root, tasks)
        T = len(tasks)
        old = range(T - 1)
        print(f"== {bench}: {T} tasks, audit pools of {[len(po) for _, po in indices]} examples")
        print("A. images in the audit sets of two or more old tasks")
        struct = {}
        for a in (50, 100, 600):
            if a > min(len(po) for _, po in indices):
                continue
            for seed in SEEDS:
                imgs = [indices[t][1][audit_order(seed, t, len(indices[t][1]))[:a]] for t in old]
                assert all(len(set(x.tolist())) == a for x in imgs), "one task's audit images are distinct"
                mult = Counter(Counter(np.concatenate(imgs).tolist()).values())
                pairs = sum(c * (c - 1) // 2 * m for c, m in mult.items())
                struct[(a, seed)] = mult
                shared = sum(m for c, m in mult.items() if c > 1)
                print(f"  audit {a:3d} per task, seed {seed}: {len(old) * a} old-task audit examples, "
                      f"{shared} images in 2+ audit sets, {pairs} pairs of outcomes that share an image")
        if bench == "split":
            continue
        print("B. exact chance that the pooled Clopper-Pearson bound (claim 2, 5%) is above the true average")
        for a in (50, 100, 600):
            n = len(old) * a
            for seed in SEEDS:
                mult = struct[(a, seed)]
                worst = {}
                for target in (0.90, 0.93, 0.96):
                    s0 = int(round(target * n))
                    for s in range(s0, s0 + 3):
                        p = clopper_pearson_lb(s, n, DELTA) * (1 - 1e-12)  # counts >= s give a bound above p
                        for rho in (0.0, 0.5, 1.0):
                            d = pooled_dist(mult, p, rho)
                            miss = float(d[s:].sum())
                            tail = np.cumsum(d[::-1])[::-1]
                            s_ok = int(np.argmax(tail <= DELTA))  # smallest count whose tail is back at 5%
                            if rho not in worst or miss > worst[rho][0]:
                                worst[rho] = (miss, 100.0 * (s_ok - s) / n)
                print(f"  audit {a:3d} per task, seed {seed}: " + "; ".join(
                    f"rho {rho}: {100 * worst[rho][0]:.2f}% (shift {worst[rho][1]:.3f} points)" for rho in (0.0, 0.5, 1.0)))


if __name__ == "__main__":
    main()
