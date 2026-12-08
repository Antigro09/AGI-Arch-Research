#!/usr/bin/env python3
"""Falsifier N2, attack on C3(b): evaluate the balanced pivot family (gen_balanced_family.py) cell by cell.

usage: python3 -B -I balanced_grid.py N2_PORTFOLIO_BINARY GEN_BALANCED_FAMILY_PY SCRATCH_DIR NEW_OUT_TSV N SEED THREADS CELLS

CELLS: semicolon-separated "SHAPE,price,rel,erase" items (SHAPE = R.K), or the word GRID for the exploration grid
(shapes 2.2, 2.3, 3.2, 3.3; price 2.5 to 6; reliability .99; erasure 0,.05,.15). N = 0 means every member.
Every cell is the whole generated list of N environments (no selection). The evaluator is the
unmodified cycle_n2/n2_portfolio.cpp binary in `list` mode. One output line per cell: each
planner's mean H at the declared limit, the smallest of those means (the "best single
planner's mean H"), the mean and largest H_min, and the share of environments with
H_min > 0.05; the same best-planner mean at the two dearer lists.
"""
import os
import subprocess
import sys

binary, gen, scratch, outp, n, seed, threads, cells = sys.argv[1:9]
if os.path.exists(outp):
    sys.exit("output exists")
os.makedirs(scratch, exist_ok=True)
if cells == "GRID":
    grid = [(s, p, 0.99, e) for s in ("2.2", "2.3", "3.2", "3.3") for p in (2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.5, 6.0) for e in (0.0, 0.05, 0.15)]
else:
    grid = [(c.split(",")[0],) + tuple(float(x) for x in c.split(",")[1:]) for c in cells.split(";")]
PL = ["P1", "P2", "P3a", "P3b"]
lines = ["shape\tprice\trel\terase\tn\tseed\tmean_H_P1\tmean_H_P2\tmean_H_P3a\tmean_H_P3b\tbest_planner_mean_H\tmean_H_min\tlargest_H_min\tsmallest_H_min\tshare_H_min_above_0.05\tbest_planner_mean_H_p125\tbest_planner_mean_H_p150\tmean_optimum\tcost_below_optimum"]
for T, price, rel, erase in grid:
    T = str(T)
    tag = "balanced_%s_p%g_r%g_e%g_s%s" % (T, price, rel, erase, seed)
    lst, out = os.path.join(scratch, tag + ".tsv"), os.path.join(scratch, tag + "_out.tsv")
    for p in (lst, out):
        if os.path.exists(p):
            os.remove(p)
    subprocess.run([sys.executable, "-B", "-I", gen, lst, tag, str(T), repr(price), repr(rel), repr(erase), n, seed], check=True)
    r = subprocess.run([binary, "list", out, threads, lst], capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit("binary failed: " + r.stdout + r.stderr)
    with open(out) as f:
        hdr = f.readline().rstrip("\n").split("\t")
        rows = [dict(zip(hdr, line.rstrip("\n").split("\t"))) for line in f if line.strip()]
    means = {}
    for lim in ("x1", "p125", "p150"):
        means[lim] = [sum(float(x["cost_%s_%s" % (p, lim)]) - float(x["optimum"]) for x in rows) / len(rows) for p in PL]
    hmin = [min(float(x["cost_%s_x1" % p]) for p in PL) - float(x["optimum"]) for x in rows]
    below = sum(float(x["cost_%s_x1" % p]) < float(x["optimum"]) - 1e-9 for x in rows for p in PL)
    lines.append("%s\t%g\t%g\t%g\t%d\t%s\t%s\t%.6f\t%.6f\t%.6f\t%.6f\t%.4f\t%.6f\t%.6f\t%.6f\t%d" % (
        T, price, rel, erase, len(rows), seed, "\t".join("%.6f" % m for m in means["x1"]), min(means["x1"]), sum(hmin) / len(hmin), max(hmin), min(hmin),
        sum(h > 0.05 for h in hmin) / len(hmin), min(means["p125"]), min(means["p150"]), sum(float(x["optimum"]) for x in rows) / len(rows), below))
    print(lines[-1], flush=True)
    if cells == "GRID":
        os.remove(lst)
        os.remove(out)
with open(outp, "x") as f:
    f.write("\n".join(lines) + "\n")
