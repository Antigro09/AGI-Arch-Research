#!/usr/bin/env python3
"""N2: summarise the declared runs and apply the protocol's checks 1 to 3 (check 1 as amended).

usage: python3 -B -I analyze.py RUN_DIR FAMILIES_DIR N1_DIR FALSIFIER_N1_DIR PROBE_BIN_DIR SCRATCH_DIR NEW_SUMMARY_JSON NEW_ABOVE_TSV CHECK1_DIR

CHECK1_DIR       outputs of `n2_portfolio check1` (check1_S0.json, check1_A8.json, ...), protocol amendment 1

RUN_DIR          outputs of `n2_portfolio list` (S0.tsv, S1_x2.tsv, S1_x4.tsv, A8.tsv, ...)
FAMILIES_DIR     the lists written by gen_families.py
N1_DIR           cycle_n1 (shortlist.tsv, run2/shortlist_result.json, run3/shortlist_tiebreak_result.json)
FALSIFIER_N1_DIR falsifier_n1 (the two counterexample lists)
PROBE_BIN_DIR    binaries n0_probe_T8 ... n0_probe_T16 built from falsifier_m1/n0_probe.cpp with -DPROBE_T=T
SCRATCH_DIR      empty or new directory for the probe's input files
Standard library only. Exit status 1 if any check fails.
"""
import csv
import gzip
import json
import os
import subprocess
import sys

run_dir, fam_dir, n1_dir, fn1_dir, probe_dir, scratch, out_json, out_tsv, check1_dir = sys.argv[1:10]
for p in (out_json, out_tsv):
    if os.path.exists(p):
        sys.exit("output already exists: " + p)
os.makedirs(scratch, exist_ok=True)

PLANNERS = ["P1", "P2", "P3a", "P3b"]
LIMITS = ["x1", "p125", "p150"]
FAMILIES = ["A8", "B9", "B10", "R", "C9", "C10", "R2"]
SETS = [("S0", os.path.join(run_dir, "S0.tsv"), os.path.join(n1_dir, "shortlist.tsv")),
        ("S1_x2", os.path.join(run_dir, "S1_x2.tsv"), os.path.join(fn1_dir, "counterexample_x2.tsv")),
        ("S1_x4", os.path.join(run_dir, "S1_x4.tsv"), os.path.join(fn1_dir, "counterexample_x4.tsv"))]
SETS += [(f, os.path.join(run_dir, f + ".tsv"), os.path.join(fam_dir, f + "_s1.tsv")) for f in FAMILIES]


def read_tsv(path):
    """Reads PATH, or PATH.gz when PATH is absent (large lists and outputs are stored compressed)."""
    if os.path.exists(path):
        with open(path, newline="") as f:
            return list(csv.DictReader(f, delimiter="\t"))
    with gzip.open(path + ".gz", "rt", newline="") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def probe(items):
    """items: list of (name, T, price, rel, erase, schedule) -> {name: probe record}."""
    out = {}
    by_t = {}
    for it in items:
        by_t.setdefault(int(it[1]), []).append(it)
    for T, its in sorted(by_t.items()):
        procs = []
        for c in range(16):
            part = its[c::16]
            if not part:
                continue
            path = os.path.join(scratch, "probe_T%d_%d_%d.env" % (T, len(out), c))
            with open(path, "w") as f:
                for name, _, price, rel, erase, sched in part:
                    f.write("%s %s %s %s 0 0.25 0.25 0.25 0.25 %s\n" % (name, price, rel, erase, sched))
            procs.append(subprocess.Popen([os.path.join(probe_dir, "n0_probe_T%d" % T), "1", path], stdout=subprocess.PIPE, text=True))
        for pr in procs:
            o, _ = pr.communicate()
            if pr.returncode != 0:
                sys.exit("probe failed")
            for line in o.splitlines():
                d = json.loads(line)
                out[d["env"]] = d
    return out


summary = {"sets": {}, "checks": {}}
ok_all = True
above_rows = []
probe_items = []
probe_meta = {}
total_env = 0
total_above = {l: 0 for l in LIMITS}
below_opt = 0

for name, run_path, list_path in SETS:
    R = read_tsv(run_path)
    L = [r for r in read_tsv(list_path) if r["passive"] == "0"]
    assert len(R) == len(L), (name, len(R), len(L))
    n = len(R)
    total_env += n
    st = {"environments": n}
    H = {l: {p: [] for p in PLANNERS} for l in LIMITS}
    hmin = {l: [] for l in LIMITS}
    for k, (r, l) in enumerate(zip(R, L)):
        assert r["scan"] == l["scan"] and int(r["row"]) == k
        opt = float(r["optimum"])
        for lim in LIMITS:
            hs = []
            for p in PLANNERS:
                c = float(r["cost_%s_%s" % (p, lim)])
                if c < opt - 1e-9:
                    below_opt += 1
                H[lim][p].append(c - opt)
                hs.append(c - opt)
            hmin[lim].append(min(hs))
        if hmin["x1"][-1] > 0.05:
            above_rows.append((name, k, r, l))
            pid = "%s__%d" % (name, k)
            probe_items.append((pid, l["T"], l["price"], l["rel"], l["erase"], l["schedule"]))
            probe_meta[pid] = ("above", name, k, opt)
        if name in FAMILIES and k % 97 == 0:
            pid = "%s__%d" % (name, k)
            if pid not in probe_meta:
                probe_items.append((pid, l["T"], l["price"], l["rel"], l["erase"], l["schedule"]))
            probe_meta[pid] = ("sample" if pid not in probe_meta else "above+sample", name, k, opt)
    for lim in LIMITS:
        hm = hmin[lim]
        arg = max(range(n), key=lambda i: hm[i])
        d = {"H_min_above_0.05": sum(h > 0.05 for h in hm), "H_min_above_0.02": sum(h > 0.02 for h in hm), "largest_H_min": hm[arg], "largest_H_min_row": arg,
             "mean_H_min": sum(hm) / n, "mean_H_by_planner": {p: sum(H[lim][p]) / n for p in PLANNERS},
             "above_0.05_by_planner": {p: sum(h > 0.05 for h in H[lim][p]) for p in PLANNERS}}
        d["smallest_planner_mean_H"] = min(d["mean_H_by_planner"].values())
        d["best_or_tied_best_share"] = {p: sum(H[lim][p][i] <= hm[i] + 1e-12 for i in range(n)) / n for p in PLANNERS}
        st[lim] = d
        total_above[lim] += d["H_min_above_0.05"]
    st["largest_work_x1_share_of_limit"] = {p: max(int(r["work_%s_x1" % p]) for r in R) / 295000.0 for p in PLANNERS}
    st["largest_bytes_P3"] = max(int(r["bytes_P3"]) for r in R)
    st["distinct_targets_min_max"] = [min(int(r["distinct_targets"]) for r in R), max(int(r["distinct_targets"]) for r in R)]
    summary["sets"][name] = st

# check 1: S0 against N1's stored results
R0 = read_tsv(SETS[0][1])
n1d = [e for e in json.load(open(os.path.join(n1_dir, "run2", "shortlist_result.json")))["environments"] if e["passive"] == 0]
n1t = [e for e in json.load(open(os.path.join(n1_dir, "run3", "shortlist_tiebreak_result.json")))["environments"] if e["passive"] == 0]
assert len(R0) == len(n1d) == len(n1t) == 1501
d1 = max(abs(float(r["cost_P1_x1"]) - e["cost_x1"]) for r, e in zip(R0, n1d))
d2 = max(abs(float(r["cost_P2_x1"]) - e["cost_x1"]) for r, e in zip(R0, n1t))
d0 = max(abs(float(r["optimum"]) - e["optimum"]) for r, e in zip(R0, n1d))
assert all(r["scan"] == e["scan"] for r, e in zip(R0, n1d))
# check 1b (amendment 1): stored twelve-digit values agree to one unit in the last stored digit
n_p1 = sum(abs(float(r["cost_P1_x1"]) - e["cost_x1"]) > 0 for r, e in zip(R0, n1d))
n_p2 = sum(abs(float(r["cost_P2_x1"]) - e["cost_x1"]) > 0 for r, e in zip(R0, n1t))
c1b = d1 < 1.5e-12 and d2 < 1.5e-12 and d0 < 1e-9
summary["checks"]["1b_S0_stored_digits_against_N1"] = {"largest_difference_P1_cost": d1, "largest_difference_P2_cost": d2, "largest_difference_optimum": d0,
                                                         "rows_differing_P1": n_p1, "rows_differing_P2": n_p2, "tolerance": 1.5e-12, "pass": c1b,
                                                         "as_first_declared_below_1e-12": d1 < 1e-12 and d2 < 1e-12}
# check 1a (amendment 1): N1's evaluator against this one at full precision, every set
c1a = True
worst1a = 0.0
n1a = 0
for name, _, _ in SETS:
    c = json.load(open(os.path.join(check1_dir, "check1_%s.json" % name)))
    assert c["environments"] == summary["sets"][name]["environments"]
    n1a += c["environments"]
    worst1a = max(worst1a, c["largest_difference_optimum"], c["largest_difference_P1_at_limit"], c["largest_difference_P2_at_limit"])
    c1a = c1a and c["pass"] and worst1a < 1e-13
summary["checks"]["1a_evaluators_agree_at_full_precision"] = {"environments": n1a, "largest_difference": worst1a, "tolerance": 1e-13, "pass": c1a}
c1 = c1a and c1b
ok_all = ok_all and c1

# check 2: no cost below the optimum
c2 = below_opt == 0
summary["checks"]["2_no_cost_below_optimum"] = {"violations": below_opt, "pass": c2}
ok_all = ok_all and c2

# check 3: independent optimum on every 97th row of each family (and, for context, on the rows above 0.05)
P = probe(probe_items)
worst = 0.0
nsample = 0
for pid, (kind, name, k, opt) in probe_meta.items():
    if "sample" in kind:
        nsample += 1
        worst = max(worst, abs(P[pid]["optimum"] - opt))
c3 = worst < 1e-9
summary["checks"]["3_optimum_against_independent_solver"] = {"environments_compared": nsample, "largest_difference": worst, "pass": c3}
ok_all = ok_all and c3

with open(out_tsv, "w") as f:
    f.write("set\trow\tscan\tT\tprice\trel\terase\tdistinct_targets\tschedule\toptimum\tH_P1\tH_P2\tH_P3a\tH_P3b\tH_min\tbest_simple_rule_minus_optimum\tset_rule_minus_optimum\tnever_minus_optimum\tprobe_optimum_minus_optimum\n")
    wdiff = 0.0
    n_simple = 0
    n_never = 0
    for name, k, r, l in above_rows:
        opt = float(r["optimum"])
        hs = [float(r["cost_%s_x1" % p]) - opt for p in PLANNERS]
        pr = P["%s__%d" % (name, k)]
        wdiff = max(wdiff, abs(pr["optimum"] - opt))
        n_simple += pr["best_cap_feasible_rule"] - opt > 0.05
        n_never += all(abs(h - (pr["never"] - opt)) < 1e-9 for h in hs)
        f.write("%s\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%.12g\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.6f\t%.3g\n" % (
            name, k, r["scan"], l["T"], l["price"], l["rel"], l["erase"], r["distinct_targets"], l["schedule"], opt, hs[0], hs[1], hs[2], hs[3], min(hs),
            pr["best_cap_feasible_rule"] - opt, pr["set_rule"] - opt, pr["never"] - opt, pr["optimum"] - opt))
summary["above_0.05_at_x1"] = {"environments": len(above_rows), "largest_probe_optimum_difference": wdiff,
                               "also_above_0.05_against_best_uncapped_simple_rule": n_simple, "all_four_planners_equal_never_buy": n_never,
                               "best_simple_rule_minus_optimum_min_max": ([min(P["%s__%d" % (n_, k)]["best_cap_feasible_rule"] - float(r["optimum"]) for n_, k, r, l in above_rows),
                                                                          max(P["%s__%d" % (n_, k)]["best_cap_feasible_rule"] - float(r["optimum"]) for n_, k, r, l in above_rows)] if above_rows else None)}
summary["totals"] = {"environments": total_env, "H_min_above_0.05": total_above}
summary["all_checks_pass"] = ok_all
with open(out_json, "w") as f:
    json.dump(summary, f, indent=1)
print("environments %d; H_min > 0.05 at x1 %d, +25%% %d, +50%% %d" % (total_env, total_above["x1"], total_above["p125"], total_above["p150"]))
for name, _, _ in SETS:
    s = summary["sets"][name]
    print("%-6s n %6d  x1: above %4d largest %.4f mean H_min %.5f planner means %s  smallest mean %.5f  P3a work share %.2f" % (
        name, s["environments"], s["x1"]["H_min_above_0.05"], s["x1"]["largest_H_min"], s["x1"]["mean_H_min"],
        " ".join("%s %.4f" % (p, s["x1"]["mean_H_by_planner"][p]) for p in PLANNERS), s["x1"]["smallest_planner_mean_H"], s["largest_work_x1_share_of_limit"]["P3a"]))
print("check 1a %s (%d environments, %.1e); check 1b %s (P1 %.1e in %d rows, P2 %.1e in %d rows, optimum %.1e); check 2 %s; check 3 %s (%d environments, %.1e)" % (
    c1a, n1a, worst1a, c1b, d1, n_p1, d2, n_p2, d0, c2, c3, nsample, worst))
print("above 0.05 at x1: %d; of those also above 0.05 against the best uncapped simple rule: %d; all four planners equal to never-buy: %d" % (len(above_rows), n_simple, n_never))
print("all_checks_pass", ok_all)
sys.exit(0 if ok_all else 1)
