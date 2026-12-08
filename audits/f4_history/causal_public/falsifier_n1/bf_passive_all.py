#!/usr/bin/env python3
"""Falsifier N1: all 25 passive-stream rows of the shortlist, exact instead of sampled.

usage: python3 -B -I bf_passive_all.py BF_CTRL_BINARY P0_declared.json P0_tiebreak.json OUT.json

bf_ctrl enumerates the passive stream's law exactly (its own derivation from the archived
generator) and evaluates the control at the depths N1 used. Reported: z of N1's Monte
Carlo mean against the exact value (a law or sampler mismatch would show as a systematic
offset), and the exact control-minus-optimum gap per row.
"""
import json
import subprocess
import sys

binary, pd, pt, outp = sys.argv[1:5]
D = json.load(open(pd))["environments"]
Tb = json.load(open(pt))["environments"]


def bf(e, policy, dfit=None):
    T = e["T"]
    cyc = e["schedule"].split(",")
    cmd = [binary, "sched=" + ",".join(cyc[t % len(cyc)] for t in range(T)), "R=%d" % T, "passive=1", "price=%r" % float(e["price"]), "rel=%r" % float(e["rel"]),
           "erase=%r" % float(e["erase"]), "prior=.25,.25,.25,.25", "bits=relevant", "cancel=1", "policy=" + policy]
    if dfit:
        cmd.append("dfit=" + ",".join(dfit))
    return json.loads(subprocess.run(cmd, capture_output=True, text=True, timeout=570, check=True).stdout)["normalized"]


recs, zs = [], []
for e, et in zip(D, Tb):
    if not e["passive"]:
        continue
    opt = bf(e, "opt")
    rec = {"row": e["row"], "schedule": e["schedule"], "price": e["price"], "rel": e["rel"], "erase": e["erase"], "optimum_bf": opt, "optimum_list": e["optimum"]}
    for name, x, pol in (("declared", e, "ctrl"), ("tiebreak", et, "ctrltie")):
        for m in ("x1", "x2", "x4"):
            v = bf(x, pol, list(x["depth_by_tick_" + m]))
            z = (x["cost_" + m] - v) / x["se_" + m]
            rec["%s_%s" % (name, m)] = {"exact": v, "exact_minus_optimum": v - opt, "n1_mc": x["cost_" + m], "se": x["se_" + m], "z": z}
            if name == "declared":
                zs.append(z)
    recs.append(rec)
n = len(zs)
mean_z = sum(zs) / n
summary = {"rows": len(recs), "comparisons_declared": n, "mean_z": mean_z, "mean_z_times_sqrt_n": mean_z * n ** 0.5, "max_abs_z": max(abs(z) for z in zs), "sum_z2": sum(z * z for z in zs),
           "max_abs_optimum_diff": max(abs(r["optimum_bf"] - r["optimum_list"]) for r in recs)}
for name in ("declared", "tiebreak"):
    for m in ("x1", "x2", "x4"):
        best = max(recs, key=lambda r: r["%s_%s" % (name, m)]["exact_minus_optimum"])
        summary["max_exact_H_%s_%s" % (name, m)] = [best["%s_%s" % (name, m)]["exact_minus_optimum"], best["row"]]
json.dump({"summary": summary, "rows": recs}, open(outp, "x"), indent=1)
for k, v in summary.items():
    print(k, v)
