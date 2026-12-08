#!/usr/bin/env python3
"""Falsifier N2: compare the independent re-implementation (p3_indep) with the stored N2 rows.

usage: python3 -B -I compare_indep.py INDEP_TSV STORED_RUN1_TSV [LABEL]

Rows are matched by row number (scan names repeat in the N1 list); the scan name must also agree. Stored values carry twelve significant digits, so a
relative difference up to 2e-11 is counted as agreement. Prints, for every variant column
group of the independent file, how many rows agree with cost_P3a/P3b at the three limits,
the largest difference, and the same for the optimum, the largest work and the first-tick
window / kept targets.
"""
import gzip
import sys


def rd(path):
    op = gzip.open if path.endswith(".gz") else open
    with op(path, "rt") as f:
        hdr = f.readline().rstrip("\n").split("\t")
        return hdr, [dict(zip(hdr, line.rstrip("\n").split("\t"))) for line in f if line.strip()]


ih, irows = rd(sys.argv[1])
sh, srows = rd(sys.argv[2])
label = sys.argv[3] if len(sys.argv) > 3 else ""
stored_by_row = {int(r["row"]): r for r in srows}
for r in irows:
    assert stored_by_row[int(r["row"])]["scan"] == r["scan"], (r["row"], r["scan"])
    r["_s"] = stored_by_row[int(r["row"])]
variants = sorted({h[1] for h in ih if h.startswith("v") and "_P3" in h})


def close(a, b):
    return abs(a - b) <= 2e-11 * max(1.0, abs(b))


n = len(irows)
print("%s rows compared %d of %d stored" % (label, n, len(srows)))
bad_examples = []
for v in variants:
    for pn in ("P3a", "P3b"):
        for ln in ("x1", "p125", "p150"):
            agree, worst, wname = 0, 0.0, ""
            for r in irows:
                s = r["_s"]
                a, b = float(r["v%s_%s_%s" % (v, pn, ln)]), float(s["cost_%s_%s" % (pn, ln)])
                if close(a, b):
                    agree += 1
                else:
                    if len(bad_examples) < 6 and v == variants[0]:
                        bad_examples.append((v, pn, ln, r["scan"], a, b))
                if abs(a - b) > worst:
                    worst, wname = abs(a - b), r["scan"]
            print("  variant %s %s %-4s agree %d / %d   largest |difference| %.3e %s" % (v, pn, ln, agree, n, worst, wname if worst > 2e-11 else ""))
for ex in bad_examples:
    print("  example mismatch: variant %s %s %s %s independent %.12g stored %.12g" % ex)
if any(float(r["optimum"]) >= 0 for r in irows):
    agree = sum(close(float(r["optimum"]), float(r["_s"]["optimum"])) for r in irows)
    worst = max(abs(float(r["optimum"]) - float(r["_s"]["optimum"])) for r in irows)
    print("  optimum (own dynamic program) agree %d / %d   largest |difference| %.3e" % (agree, n, worst))
for mine, theirs in (("work_P3a", "work_P3a_x1"), ("work_P3b", "work_P3b_x1"), ("window_first", "window_P3a_first"), ("targets_first", "targets_P3b_first")):
    agree = sum(int(r[mine]) == int(r["_s"][theirs]) for r in irows)
    print("  %-14s equal in %d / %d" % (mine, agree, n))
