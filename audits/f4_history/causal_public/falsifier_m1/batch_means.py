#!/usr/bin/env python3
"""Falsifier M1, attack 5: are the 200,000 control episodes of case_p4 (consecutive
mt19937_64 seeds) behaving like independent draws? Batch-means variance ratio at
several batch sizes, lag-1..5 autocorrelation of episode costs, for control and for
the simulated bound policy.
usage: batch_means.py EPISODES_TSV
"""
import csv, math, sys
c, p = [], []
with open(sys.argv[1]) as fh:
    r = csv.reader(fh, delimiter="\t"); next(r)
    for x in r:
        c.append((int(x[1]) + int(x[2])) / 80.0); p.append((int(x[3]) + int(x[4])) / 80.0)
def report(name, v):
    n = len(v); m = sum(v) / n; var = sum((a - m) ** 2 for a in v) / (n - 1)
    print("%s n %d mean %.6f iid se %.6f" % (name, n, m, math.sqrt(var / n)))
    for b in (10, 100, 1000, 5000):
        k = n // b; bm = [sum(v[i * b:(i + 1) * b]) / b for i in range(k)]
        mb = sum(bm) / k; vb = sum((a - mb) ** 2 for a in bm) / (k - 1)
        ratio = vb / (var / b); z = (ratio - 1) / math.sqrt(2.0 / (k - 1))
        print("   batch %5d: %5d batches, variance ratio %.4f (z %.2f), batch-means se %.6f" % (b, k, ratio, z, math.sqrt(vb / k)))
    for lag in range(1, 6):
        ac = sum((v[i] - m) * (v[i + lag] - m) for i in range(n - lag)) / ((n - lag) * var)
        print("   lag %d autocorrelation %.5f (z %.2f)" % (lag, ac, ac * math.sqrt(n - lag)))
report("control", c); report("bound policy", p); report("control minus policy", [a - b for a, b in zip(c, p)])
