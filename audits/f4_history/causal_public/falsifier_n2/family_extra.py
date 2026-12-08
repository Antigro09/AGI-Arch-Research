#!/usr/bin/env python3
"""Falsifier N2: the whole 2.3 / price 4.5 family at larger allowances, against the independent
program, and (every 97th member) against the uncapped simple rules of falsifier_m1/n0_probe.cpp.

usage: python3 -B -I family_extra.py LARGER_ALLOWANCE_TSV DECLARED_OUT_TSV INDEP_TSV LIST_TSV N0_PROBE_T9_BINARY SCRATCH_ENV_FILE
LARGER_ALLOWANCE_TSV: output of a copy of n2_portfolio.cpp whose only change is the LIMITS line,
  {LIMIT1/0.97, LIMIT1/0.90, LIMIT1/0.80} (columns still named x1, p125, p150).
"""
import csv, json, subprocess, sys
chp, stp, indp, lstp, probe, envp = sys.argv[1:7]
rd = lambda p: list(csv.DictReader(open(p), delimiter="\t"))
ch, st, ind, lst = rd(chp), rd(stp), rd(indp), rd(lstp)
assert len(ch) == len(st) == len(ind) == len(lst)
PL = ("P1", "P2", "P3a", "P3b")
means = [sum(float(r["cost_%s_x1" % p]) - float(r["optimum"]) for r in st) / len(st) for p in PL]
print("members %d; declared limit: planner means %s; tick-0 depth of P1 %s; distinct targets %s" % (len(st), " ".join("%.9f" % m for m in means), sorted({r["depth_P1_first"] for r in st}), sorted({r["distinct_targets"] for r in st})))
for lim, name in (("x1", "allowance +3.1%"), ("p125", "allowance +11.1%"), ("p150", "allowance +25%")):
    means = [sum(float(r["cost_%s_%s" % (p, lim)]) - float(r["optimum"]) for r in ch) / len(ch) for p in PL]
    hm = [min(float(r["cost_%s_%s" % (p, lim)]) for p in PL) - float(r["optimum"]) for r in ch]
    print("%s: planner means %s best %.6f share H_min>0.05 %.4f largest %.6f" % (name, " ".join("%.6f" % m for m in means), min(means), sum(h > 0.05 for h in hm) / len(hm), max(hm)))
print("independent program on all members: largest |optimum difference| %.3e, P3a %.3e, P3b %.3e" % (
    max(abs(float(a["optimum"]) - float(b["optimum"])) for a, b in zip(st, ind)), max(abs(float(a["cost_P3a_x1"]) - float(b["v0_P3a_x1"])) for a, b in zip(st, ind)), max(abs(float(a["cost_P3b_x1"]) - float(b["v0_P3b_x1"])) for a, b in zip(st, ind))))
sub = lst[::97]
with open(envp, "w") as f:
    for r in sub:
        f.write("%s %r %r %r 0 0.25 0.25 0.25 0.25 %s\n" % (r["scan"], float(r["price"]), float(r["rel"]), float(r["erase"]), r["schedule"]))
P = [json.loads(l) for l in subprocess.run([probe, "8", envp], capture_output=True, text=True).stdout.splitlines()]
by = {r["scan"]: r for r in st}
hr = [p["headroom"] for p in P]
both = [min(p["headroom"], min(float(by[p["env"]]["cost_%s_x1" % q]) for q in PL) - float(by[p["env"]]["optimum"])) for p in P]
print("uncapped simple rules on every 97th member (%d): mean (best simple rule - optimum) %.6f, share above 0.05 %.4f; share with simple-rule gap and H_min both above 0.05 %.4f; largest |probe optimum - optimum| %.3e" % (
    len(P), sum(hr) / len(hr), sum(h > 0.05 for h in hr) / len(hr), sum(b > 0.05 for b in both) / len(both), max(abs(p["optimum"] - float(by[p["env"]]["optimum"])) for p in P)))
