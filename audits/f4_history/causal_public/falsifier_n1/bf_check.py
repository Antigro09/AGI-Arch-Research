#!/usr/bin/env python3
"""Falsifier N1: evaluated cost of the N1 control, recomputed by independent code.

usage: python3 -B -I bf_check.py BF_CTRL_BINARY P0_declared.json P0_tiebreak.json N1_run1_declared.json OUT.json

For chosen shortlist rows, bf_ctrl (bf_enum plus a from-the-text implementation of the
control) computes: the optimum, never-buy, and the exact expected cost of the declared
and the tie-break control at the depths N1 used at multipliers 1, 2 and 4. Rows without
a passive stream are compared to 1e-9; rows with one are compared with N1's Monte Carlo
mean in standard errors (bf_ctrl enumerates the stream's law exactly, as derived in
falsifier_m1 from the archived generator).
"""
import json
import random
import subprocess
import sys

binary, pd, pt, run1, outp = sys.argv[1:6]
D = json.load(open(pd))["environments"]
Tb = json.load(open(pt))["environments"]
R1 = json.load(open(run1))["environments"]


def bf(e, policy, dfit=None):
    T = e["T"]
    cyc = e["schedule"].split(",")
    sched = ",".join(cyc[t % len(cyc)] for t in range(T))
    cmd = [binary, "sched=" + sched, "R=%d" % T, "passive=%d" % e["passive"], "price=%r" % float(e["price"]), "rel=%r" % float(e["rel"]),
           "erase=%r" % float(e["erase"]), "prior=.25,.25,.25,.25", "bits=relevant", "cancel=1", "policy=" + policy]
    if dfit:
        cmd.append("dfit=" + ",".join(dfit))
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=570)
    if r.returncode != 0:
        raise SystemExit("bf_ctrl failed: %s\n%s" % (" ".join(cmd), r.stderr))
    return json.loads(r.stdout)["normalized"], " ".join(cmd[1:])


random.seed(20261207)
nop = [e["row"] for e in D if not e["passive"]]
chosen = [0, 109, 317, 1516, 1522, 1525] + sorted(random.sample(nop, 18))
passive = [36, 40, 54, 37]
out = {"no_passive": [], "passive": [], "case_C_run1": []}
worst = 0.0
for k in chosen:
    e, et = D[k], Tb[k]
    rec = {"row": k, "schedule": e["schedule"], "T": e["T"], "price": e["price"], "rel": e["rel"], "erase": e["erase"]}
    v, cmd = bf(e, "opt")
    rec["optimum"] = [v, e["optimum"]]
    rec["command_opt"] = cmd
    v, _ = bf(e, "never")
    rec["never"] = [v, e["cost_never"]]
    for m in ("x1", "x2", "x4"):
        v, _ = bf(e, "ctrl", list(e["depth_by_tick_" + m]))
        rec["declared_" + m] = [v, e["cost_" + m]]
        v, _ = bf(et, "ctrltie", list(et["depth_by_tick_" + m]))
        rec["tiebreak_" + m] = [v, et["cost_" + m]]
    rec["max_abs_diff"] = max(abs(a - b) for key, (a, b) in ((kk, vv) for kk, vv in rec.items() if isinstance(vv, list)))
    worst = max(worst, rec["max_abs_diff"])
    out["no_passive"].append(rec)
    print("row %4d T%2d %-44s opt %.12f  decl x1 %.12f x2 %.12f  tie x1 %.12f x2 %.12f  maxdiff %.2e" % (
        k, e["T"], e["schedule"], rec["optimum"][0], rec["declared_x1"][0], rec["declared_x2"][0], rec["tiebreak_x1"][0], rec["tiebreak_x2"][0], rec["max_abs_diff"]), flush=True)
out["no_passive_worst_abs_diff"] = worst
print("no-passive rows checked: %d, worst abs diff %.3e" % (len(chosen), worst), flush=True)

for k in passive:
    e, et = D[k], Tb[k]
    rec = {"row": k, "schedule": e["schedule"], "T": e["T"], "price": e["price"], "rel": e["rel"], "erase": e["erase"]}
    v, cmd = bf(e, "opt")
    rec["optimum"] = [v, e["optimum"]]
    rec["command_opt"] = cmd
    for m in ("x1", "x2", "x4"):
        v, _ = bf(e, "ctrl", list(e["depth_by_tick_" + m]))
        rec["declared_" + m] = {"exact": v, "n1_mc": e["cost_" + m], "se": e["se_" + m], "z": (e["cost_" + m] - v) / e["se_" + m], "exact_minus_optimum": v - rec["optimum"][0]}
        v2, _ = bf(et, "ctrltie", list(et["depth_by_tick_" + m]))
        rec["tiebreak_" + m] = {"exact": v2, "n1_mc": et["cost_" + m], "se": et["se_" + m], "z": (et["cost_" + m] - v2) / et["se_" + m], "exact_minus_optimum": v2 - rec["optimum"][0]}
    out["passive"].append(rec)
    print("passive row %3d %-40s opt bf %.9f list %.9f | declared exact-opt x1 %.6f x2 %.6f | z(MC-exact) x1 %+.2f x2 %+.2f x4 %+.2f | tie z x1 %+.2f x2 %+.2f x4 %+.2f" % (
        k, e["schedule"], rec["optimum"][0], e["optimum"], rec["declared_x1"]["exact_minus_optimum"], rec["declared_x2"]["exact_minus_optimum"],
        rec["declared_x1"]["z"], rec["declared_x2"]["z"], rec["declared_x4"]["z"], rec["tiebreak_x1"]["z"], rec["tiebreak_x2"]["z"], rec["tiebreak_x4"]["z"]), flush=True)

# Case C of the declared run (4,000,000 episodes per allowance)
C = [x for x in R1 if x["name"] == "C"][0]
eC = {"T": 4, "schedule": "5:0,10:0,7:0,15:0", "passive": 1, "price": 2.0, "rel": 0.95, "erase": 0.15}
for a in C["allowances"]:
    if a["allowance"] in ("never", "unlimited_wait_on_ties_reference"):
        continue
    v, cmd = bf(eC, "ctrl", [str(x) for x in a["depth_by_tick"]])
    rec = {"allowance": a["allowance"], "exact": v, "n1_mc": a["mc_mean"], "se": a["mc_se"], "z": (a["mc_mean"] - v) / a["mc_se"], "command": cmd}
    out["case_C_run1"].append(rec)
    print("case C %-10s exact %.12f  N1 MC %.12f  se %.2e  z %+.2f" % (a["allowance"], v, a["mc_mean"], a["mc_se"], rec["z"]), flush=True)
v, _ = bf(eC, "never")
print("case C never exact %.12f (N1 reference 0.499863993033)" % v)
v, _ = bf(eC, "opt")
print("case C optimum exact %.12f (N1 reference 0.425101019719)" % v)
json.dump(out, open(outp, "x"), indent=1)
