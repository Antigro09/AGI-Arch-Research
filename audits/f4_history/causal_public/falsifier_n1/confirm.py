#!/usr/bin/env python3
"""Falsifier N1: confirm selected environments three ways and write a list file that the
UNMODIFIED N1 program accepts.

usage: python3 -B -I confirm.py ENVS_FILE N1_CAPPED_ORIGINAL N1_REPRICE BF_CTRL PROBE_DIR SCRATCH OUT_TSV OUT_JSON

ENVS_FILE: one environment per line: label T price rel erase schedule   (no passive stream)
For each: (1) n0_probe gives optimum, never, the four simple rules; (2) the list file
OUT_TSV is written in the shortlist format with those references; (3) the original
n1_capped runs it in list and list_tiebreak mode (multipliers 1 and 2, its own checks);
(4) the derived program adds multiplier 4 and the depths; (5) bf_ctrl recomputes the
optimum, never, myopic2, the set rule and both controls at those depths independently.
"""
import json
import os
import subprocess
import sys

envs_file, n1orig, n1rep, bfbin, probedir, scratch, out_tsv, out_json = sys.argv[1:9]
envs = []
for line in open(envs_file):
    if line.strip() and not line.startswith("#"):
        label, T, price, rel, erase, sched = line.split()
        envs.append({"label": label, "T": int(T), "price": float(price), "rel": float(rel), "erase": float(erase), "schedule": sched})
os.makedirs(scratch, exist_ok=True)
for e in envs:
    p = os.path.join(scratch, "confirm_%s.env" % e["label"])
    open(p, "w").write("%s %r %r %r 0 0.25 0.25 0.25 0.25 %s\n" % (e["label"], e["price"], e["rel"], e["erase"], e["schedule"]))
    o = subprocess.run([os.path.join(probedir, "n0_probe_T%d" % e["T"]), "1", p], capture_output=True, text=True, check=True).stdout
    e["probe"] = json.loads(o)
with open(out_tsv, "x") as f:
    f.write("scan\tT\tattempts\tprice\trel\terase\tpassive\tp0\tp1\tp2\tp3\tschedule\toptimum\tnever\tbest_rule\theadroom\n")
    for e in envs:
        p = e["probe"]
        f.write("%s\t%d\t4\t%r\t%r\t%r\t0\t0.25\t0.25\t0.25\t0.25\t%s\t%.12g\t%.12g\t%.12g\t%.12g\n" % (
            "falsifier_n1_" + e["label"], e["T"], e["price"], e["rel"], e["erase"], e["schedule"], p["optimum"], p["never"], p["best_cap_feasible_rule"], p["headroom"]))


def run(binary, mode, name):
    out = os.path.join(scratch, name)
    if os.path.exists(out):
        os.remove(out)
    r = subprocess.run([binary, mode, out, "8", out_tsv], capture_output=True, text=True)
    return json.load(open(out)), r.stdout.strip(), r.returncode


res = {}
for mode in ("list", "list_tiebreak"):
    d, so, rc = run(n1orig, mode, "confirm_orig_%s.json" % mode)
    res["original_" + mode] = {"stdout": so, "exit": rc, "summary": d["summary"], "environments": d["environments"]}
    d2, _, _ = run(n1rep, mode, "confirm_rep_%s.json" % mode)
    res["derived_" + mode] = d2["environments"]
    print("ORIGINAL n1_capped %s: %s (exit %d)" % (mode, so, rc))


def bf(e, policy, dfit=None):
    cmd = [bfbin, "sched=" + e["schedule"], "R=%d" % e["T"], "passive=0", "price=%r" % e["price"], "rel=%r" % e["rel"], "erase=%r" % e["erase"],
           "prior=.25,.25,.25,.25", "bits=relevant", "cancel=1", "policy=" + policy]
    if dfit:
        cmd.append("dfit=" + ",".join(dfit))
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=570, check=True)
    return json.loads(r.stdout)["normalized"], " ".join(["bf_ctrl"] + cmd[1:])


worst = 0.0
for i, e in enumerate(envs):
    od, ot = res["original_list"]["environments"][i], res["original_list_tiebreak"]["environments"][i]
    dd, dt = res["derived_list"][i], res["derived_list_tiebreak"][i]
    p = e["probe"]
    b = {}
    b["optimum"], e["bf_command_opt"] = bf(e, "opt")
    b["never"], _ = bf(e, "never")
    b["myopic2"], _ = bf(e, "myopic")
    b["set_rule"], _ = bf(e, "set")
    for m in ("x1", "x2", "x4"):
        b["declared_" + m], c = bf(e, "ctrl", list(dd["depth_by_tick_" + m]))
        if m == "x2":
            e["bf_command_declared_x2"] = c
        b["tiebreak_" + m], _ = bf(e, "ctrltie", list(dt["depth_by_tick_" + m]))
    e["bf"] = b
    pairs = [(b["optimum"], p["optimum"]), (b["never"], p["never"]), (b["myopic2"], p["myopic2"]), (b["set_rule"], p["set_rule"]),
             (b["declared_x1"], od["cost_x1"]), (b["declared_x2"], od["cost_x2"]), (b["tiebreak_x1"], ot["cost_x1"]), (b["tiebreak_x2"], ot["cost_x2"]),
             (b["declared_x4"], dd["cost_x4"]), (b["tiebreak_x4"], dt["cost_x4"]), (od["cost_unlimited"], p["optimum"])]
    e["max_abs_diff_bf_vs_others"] = max(abs(x - y) for x, y in pairs)
    worst = max(worst, e["max_abs_diff_bf_vs_others"])
    e["n1_original"] = {"checks_pass": od["checks_pass"] and ot["checks_pass"], "declared_H_x1": od["H_x1"], "declared_H_x2": od["H_x2"], "tiebreak_H_x1": ot["H_x1"], "tiebreak_H_x2": ot["H_x2"],
                        "declared_depth_tick0": [od["depth_first_tick_x1"], od["depth_first_tick_x2"]], "largest_work_x2": od["largest_work_x2"]}
    e["derived"] = {"declared_H_x4": dd["H_x4"], "tiebreak_H_x4": dt["H_x4"], "declared_depths": [dd["depth_by_tick_x1"], dd["depth_by_tick_x2"], dd["depth_by_tick_x4"]],
                    "tiebreak_depths": [dt["depth_by_tick_x1"], dt["depth_by_tick_x2"], dt["depth_by_tick_x4"]], "work_tick0_by_depth": dd["work_tick0_by_depth"]}
    print("%-4s T%d p%g r%g e%g %s" % (e["label"], e["T"], e["price"], e["rel"], e["erase"], e["schedule"]))
    print("     optimum %.12f | never +%.4f myopic2 +%.4f myopic2(best thr) +%.4f set +%.4f => simple-rule headroom %.4f" % (
        p["optimum"], p["never"] - p["optimum"], p["myopic2"] - p["optimum"], p["myopic2_best_threshold"] - p["optimum"], p["set_rule"] - p["optimum"], p["headroom"]))
    print("     N1 original: declared H x1 %.4f x2 %.4f | tie-break H x1 %.4f x2 %.4f | checks_pass %s | derived: H x4 declared %.4f tie-break %.4f | depths x1 %s x2 %s x4 %s (tie %s %s %s)" % (
        od["H_x1"], od["H_x2"], ot["H_x1"], ot["H_x2"], e["n1_original"]["checks_pass"], dd["H_x4"], dt["H_x4"], dd["depth_by_tick_x1"], dd["depth_by_tick_x2"], dd["depth_by_tick_x4"],
        dt["depth_by_tick_x1"], dt["depth_by_tick_x2"], dt["depth_by_tick_x4"]))
    print("     bf_ctrl (independent): max abs diff over 11 values %.2e" % e["max_abs_diff_bf_vs_others"], flush=True)
json.dump({"environments": envs, "n1_original_stdout": {k: v["stdout"] for k, v in res.items() if k.startswith("original")}, "worst_abs_diff": worst}, open(out_json, "x"), indent=1)
print("worst abs diff, independent enumerator vs probe / N1 programs: %.3e" % worst)
