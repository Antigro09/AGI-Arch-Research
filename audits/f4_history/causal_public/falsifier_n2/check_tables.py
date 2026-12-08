#!/usr/bin/env python3
"""Falsifier N2, C5: recompute the RESULTS.md tables from the stored per-environment rows.

usage: python3 -B -I check_tables.py CYCLE_N2_DIR CYCLE_N1_DIR FALSIFIER_N1_DIR

Reads CYCLE_N2_DIR/run1/<set>.tsv (or .tsv.gz) and the list files (for price, reliability,
erasure and schedule). Independent of cycle_n2/analyze.py.
"""
import gzip
import os
import sys

n2, n1, f1 = sys.argv[1:4]
SETS = ["S0", "S1_x2", "S1_x4", "A8", "B9", "B10", "R", "C9", "C10", "R2"]
PL = ["P1", "P2", "P3a", "P3b"]


def op(path):
    if os.path.exists(path):
        return open(path, "rt")
    return gzip.open(path + ".gz", "rt")


def rd(path):
    with op(path) as f:
        hdr = f.readline().rstrip("\n").split("\t")
        return [dict(zip(hdr, line.rstrip("\n").split("\t"))) for line in f if line.strip()]


def listfile(s):
    if s == "S0":
        return os.path.join(n1, "shortlist.tsv")
    if s == "S1_x2":
        return os.path.join(f1, "counterexample_x2.tsv")
    if s == "S1_x4":
        return os.path.join(f1, "counterexample_x4.tsv")
    return os.path.join(n2, "families", s + "_s1.tsv")


def never(T, sched):
    items = sched.split(",")
    tot = 0.0
    for t in range(T):
        m, c = items[t % len(items)].split(":")
        k = bin(int(m)).count("1")
        tot += 5.0 if c == "0" else 10.0 * min(0.5 ** k, 1 - 0.5 ** k)
    return tot / (10.0 * T)


total = 0
tot_above = {"x1": 0, "p125": 0, "p150": 0}
glob_max = {"x1": 0.0, "p125": 0.0, "p150": 0.0}
best_mean_max = {"x1": (0.0, ""), "p125": (0.0, ""), "p150": (0.0, "")}
open28 = []
print("set       n  above  largest_Hmin  planner means P1 P2 P3a P3b        best_mean  above per planner     P3a/P3b max work share  P3a window<T at tick 0  P3b pruned at tick 0")
for s in SETS:
    rows = rd(os.path.join(n2, "run1", s + ".tsv"))
    par = [r for r in rd(listfile(s)) if r["passive"] == "0"]
    assert len(par) == len(rows), (s, len(par), len(rows))
    total += len(rows)
    for lim in ("x1", "p125", "p150"):
        H = [[float(r["cost_%s_%s" % (p, lim)]) - float(r["optimum"]) for p in PL] for r in rows]
        hmin = [min(h) for h in H]
        above = sum(h > 0.05 for h in hmin)
        means = [sum(h[j] for h in H) / len(H) for j in range(4)]
        tot_above[lim] += above
        glob_max[lim] = max(glob_max[lim], max(hmin))
        if min(means) > best_mean_max[lim][0]:
            best_mean_max[lim] = (min(means), s)
        if lim == "x1":
            per = [sum(h[j] > 0.05 for h in H) for j in range(4)]
            wa = max(int(r["work_P3a_x1"]) for r in rows) / 295000.0
            wb = max(int(r["work_P3b_x1"]) for r in rows) / 295000.0
            trunc = sum(int(r["window_P3a_first"]) < int(r["T"]) for r in rows)
            pruned = sum(int(r["targets_P3b_first"]) < int(r["distinct_targets"]) for r in rows)
            below = sum(float(r["cost_%s_%s" % (p, l)]) < float(r["optimum"]) - 1e-9 for r in rows for p in PL for l in ("x1", "p125", "p150"))
            print("%-6s %6d %5d  %.4f  %s  %.4f  %s  %.4f %.4f  %d  %d  below_opt %d" % (s, len(rows), above, max(hmin), " ".join("%.4f" % m for m in means), min(means), "/".join(str(x) for x in per), wa, wb, trunc, pruned, below))
            for r, h, hm, p in zip(rows, H, hmin, par):
                assert p["scan"] == r["scan"]
                if hm > 0.05:
                    nv = never(int(p["T"]), p["schedule"])
                    open28.append((s, r["scan"], p["T"], p["price"], p["rel"], p["erase"], r["distinct_targets"], hm, max(h) - min(h), max(abs(float(r["cost_%s_x1" % q]) - nv) for q in PL), r["optimum"], p["schedule"]))
print("all sets: environments %d; H_min>0.05: x1 %d, +25%% %d, +50%% %d" % (total, tot_above["x1"], tot_above["p125"], tot_above["p150"]))
print("largest H_min: x1 %.4f, +25%% %.4f, +50%% %.4f" % (glob_max["x1"], glob_max["p125"], glob_max["p150"]))
print("largest best-planner mean over a set: x1 %.4f (%s), +25%% %.4f (%s), +50%% %.4f (%s)" % (best_mean_max["x1"] + best_mean_max["p125"] + best_mean_max["p150"]))
print("costs checked against the optimum: %d" % (total * 12))
print("open at x1: %d" % len(open28))
prices, rels, nds, opts = {}, {}, {}, {}
for o in open28:
    prices[o[3]] = prices.get(o[3], 0) + 1
    rels[o[4]] = rels.get(o[4], 0) + 1
    nds[o[6]] = nds.get(o[6], 0) + 1
    opts[o[10]] = opts.get(o[10], 0) + 1
print("  prices", prices, "reliabilities", rels, "distinct targets", nds)
print("  H_min range %.6f .. %.6f; largest spread between the four planners %.3e; largest |cost - never-buy cost| %.3e" % (min(o[7] for o in open28), max(o[7] for o in open28), max(o[8] for o in open28), max(o[9] for o in open28)))
print("  distinct optimum values among them: %d  %s" % (len(opts), sorted(opts.items(), key=lambda kv: -kv[1])))
nonconj = sum(1 for o in open28 for it in o[11].split(",") if it.endswith(":0"))
print("  parity ticks among their %d ticks: %d" % (sum(int(o[2]) for o in open28), nonconj))
