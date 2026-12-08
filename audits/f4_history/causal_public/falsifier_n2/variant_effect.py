#!/usr/bin/env python3
"""Falsifier N2, C1: effect of the second-slot reading of the protocol on the headline counts.

usage: python3 -B -I variant_effect.py INDEP_DIR CYCLE_N2_RUN1_DIR

INDEP_DIR holds <set>_full.tsv written by p3_indep with variants 012 (all rows, optimum on).
For every set: agreement of each variant with the stored P3a/P3b costs at the three limits,
agreement of the independent optimum, work and first-tick window / targets, and the headline
numbers (H_min above 0.05, largest H_min, each P3's mean H) when P3a/P3b costs are taken from
the given variant while P1, P2 and the optimum are the stored ones.
  variant 0: what n2_portfolio.cpp does (after an erased check every bit, including the one
             just tried, can be bought in the second slot and planned for the next tick)
  variant 1: the protocol sentence read literally ("does not consider reading the same bit
             twice within one tick"; the bit just tried is excluded from the rest of the plan)
  variant 2: the bit just tried is excluded in the second slot only
"""
import gzip
import os
import sys

indep, run1 = sys.argv[1:3]
SETS = ["S0", "S1_x2", "S1_x4", "A8", "B9", "B10", "R", "C9", "C10", "R2"]


def rd(path):
    f = open(path, "rt") if os.path.exists(path) else gzip.open(path + ".gz", "rt")
    with f:
        hdr = f.readline().rstrip("\n").split("\t")
        return [dict(zip(hdr, line.rstrip("\n").split("\t"))) for line in f if line.strip()]


def close(a, b):
    return abs(a - b) <= 2e-11 * max(1.0, abs(b))


tot = {v: {"x1": 0, "p125": 0, "p150": 0} for v in "012"}
gmax = {v: 0.0 for v in "012"}
allrows = 0
for s in SETS:
    path = os.path.join(indep, s + "_full.tsv")
    if not os.path.exists(path):
        print("%s: no independent file" % s)
        continue
    mine, st = rd(path), rd(os.path.join(run1, s + ".tsv"))
    assert len(mine) == len(st) and all(a["scan"] == b["scan"] for a, b in zip(mine, st)), s
    n = len(mine)
    allrows += n
    o_ok = sum(close(float(a["optimum"]), float(b["optimum"])) for a, b in zip(mine, st))
    w_ok = sum(a["work_P3a"] == b["work_P3a_x1"] and a["work_P3b"] == b["work_P3b_x1"] and a["window_first"] == b["window_P3a_first"] and a["targets_first"] == b["targets_P3b_first"] for a, b in zip(mine, st))
    print("%-6s n %6d  optimum agrees %d  work/window/targets agree %d" % (s, n, o_ok, w_ok))
    for v in "012":
        agree = {(p, l): sum(close(float(a["v%s_%s_%s" % (v, p, l)]), float(b["cost_%s_%s" % (p, l)])) for a, b in zip(mine, st)) for p in ("P3a", "P3b") for l in ("x1", "p125", "p150")}
        line = "   variant %s: rows agreeing with stored cost (P3a x1/+25/+50, P3b x1/+25/+50) %s" % (v, " ".join(str(agree[(p, l)]) for p in ("P3a", "P3b") for l in ("x1", "p125", "p150")))
        for l in ("x1", "p125", "p150"):
            hm = []
            for a, b in zip(mine, st):
                o = float(b["optimum"])
                hm.append(min(float(b["cost_P1_" + l]), float(b["cost_P2_" + l]), float(a["v%s_P3a_%s" % (v, l)]), float(a["v%s_P3b_%s" % (v, l)])) - o)
            tot[v][l] += sum(h > 0.05 for h in hm)
            if l == "x1":
                gmax[v] = max(gmax[v], max(hm))
                ma = sum(float(a["v%s_P3a_x1" % v]) - float(b["optimum"]) for a, b in zip(mine, st)) / n
                mb = sum(float(a["v%s_P3b_x1" % v]) - float(b["optimum"]) for a, b in zip(mine, st)) / n
                worse = sum(float(a["v%s_P3b_x1" % v]) > float(b["cost_P3b_x1"]) + 1e-9 for a, b in zip(mine, st))
                better = sum(float(a["v%s_P3b_x1" % v]) < float(b["cost_P3b_x1"]) - 1e-9 for a, b in zip(mine, st))
                line += "; H_min>0.05 %d, largest %.4f, mean H P3a %.4f P3b %.4f; P3b cost higher than stored in %d rows, lower in %d" % (sum(h > 0.05 for h in hm), max(hm), ma, mb, worse, better)
        print(line)
print("rows %d" % allrows)
for v in "012":
    print("variant %s: H_min > 0.05 in all sets: x1 %d, +25%% %d, +50%% %d; largest H_min at x1 %.4f" % (v, tot[v]["x1"], tot[v]["p125"], tot[v]["p150"], gmax[v]))
