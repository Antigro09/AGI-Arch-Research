#!/usr/bin/env python3
# Verifier N2, gate G4: headline figures recomputed from the verifier's own replayed TSVs.
# Independent of cycle_n2/analyze.py and falsifier_n2/check_tables.py (no code reused).
# usage: python3 -B -I g4_headline.py REPLAY_RUN_DIR REPLAY_FAMILIES_DIR N1_SHORTLIST X2_LIST X4_LIST RESULTS_MD
import sys, re, json
from decimal import Decimal as Dec
from collections import Counter

run_dir, fam_dir, shortlist, x2, x4, results_md = sys.argv[1:7]
ORDER = ["S0", "S1_x2", "S1_x4", "A8", "B9", "B10", "R", "C9", "C10", "R2"]
LISTS = {"S0": shortlist, "S1_x2": x2, "S1_x4": x4}
for f in ORDER[3:]:
    LISTS[f] = "%s/%s_s1.tsv" % (fam_dir, f)
PL = ["P1", "P2", "P3a", "P3b"]
LIM = ["x1", "p125", "p150"]

def table(path):
    with open(path, "r") as fh:
        lines = fh.read().split("\n")
    hdr = lines[0].split("\t")
    out = []
    for ln in lines[1:]:
        if ln == "":
            continue
        cells = ln.split("\t")
        assert len(cells) == len(hdr), (path, len(cells), len(hdr))
        out.append(dict(zip(hdr, cells)))
    return hdr, out

def never_cost(T, sched):
    # cost of never buying under the uniform prior: 5 per parity tick, 10*min(2^-k, 1-2^-k) per k-bit conjunction tick
    items = sched.split(",")
    tot = 0.0
    for t in range(T):
        m, c = items[t % len(items)].split(":")
        k = bin(int(m)).count("1")
        tot += 5.0 if c == "0" else 10.0 * min(0.5 ** k, 1.0 - 0.5 ** k)
    return tot / (10.0 * T)

res = {}
tot_env = 0
tot_above = dict((l, 0) for l in LIM)
tot_above_dec = dict((l, 0) for l in LIM)
glob_max = dict((l, (-1.0, "", -1)) for l in LIM)
open_rows = []
n_costs = 0
n_below = 0
max_bytes = 0
for s in ORDER:
    hdr, rows = table("%s/%s.tsv" % (run_dir, s))
    lh, lrows = table(LISTS[s])
    lrows = [r for r in lrows if r["passive"] == "0"]
    assert len(rows) == len(lrows), (s, len(rows), len(lrows))
    n = len(rows)
    tot_env += n
    d = {"n": n}
    for lim in LIM:
        H = dict((p, []) for p in PL)
        hmin = []
        above_dec = 0
        for k, (r, l) in enumerate(zip(rows, lrows)):
            assert int(r["row"]) == k and r["scan"] == l["scan"] and int(r["T"]) == int(l["T"]), (s, k)
            opt = float(r["optimum"])
            hs = []
            for p in PL:
                c = float(r["cost_%s_%s" % (p, lim)])
                n_costs += 1
                if c < opt - 1e-9:
                    n_below += 1
                H[p].append(c - opt)
                hs.append(c - opt)
            hmin.append(min(hs))
            # the same threshold test in exact decimal arithmetic on the stored digits
            if min(Dec(r["cost_%s_%s" % (p, lim)]) for p in PL) - Dec(r["optimum"]) > Dec("0.05"):
                above_dec += 1
        above = sum(1 for h in hmin if h > 0.05)
        arg = max(range(n), key=lambda i: hmin[i])
        means = dict((p, sum(H[p]) / n) for p in PL)
        best = min(means, key=lambda p: means[p])
        d[lim] = {"above": above, "above_dec": above_dec, "largest": hmin[arg], "largest_row": arg, "means": means, "best_mean": means[best], "best_planner": best,
                  "above_by_planner": dict((p, sum(1 for h in H[p] if h > 0.05)) for p in PL),
                  "nearest_below_0.05": max([h for h in hmin if h <= 0.05] or [float("nan")]),
                  "nearest_above_0.05": min([h for h in hmin if h > 0.05] or [float("nan")])}
        tot_above[lim] += above
        tot_above_dec[lim] += above_dec
        if hmin[arg] > glob_max[lim][0]:
            glob_max[lim] = (hmin[arg], s, arg)
        if lim == "x1":
            for k, (r, l) in enumerate(zip(rows, lrows)):
                if hmin[k] > 0.05:
                    cs = [float(r["cost_%s_x1" % p]) for p in PL]
                    open_rows.append({"set": s, "row": k, "scan": r["scan"], "T": int(l["T"]), "price": l["price"], "rel": l["rel"], "erase": l["erase"], "nd": int(r["distinct_targets"]),
                                      "opt": r["optimum"], "hmin": hmin[k], "spread": max(cs) - min(cs), "cost_strings": sorted(set(r["cost_%s_x1" % p] for p in PL)),
                                      "never_diff": max(abs(c - never_cost(int(l["T"]), l["schedule"])) for c in cs), "schedule": l["schedule"]})
    d["max_work"] = dict((p, max(int(r["work_%s_x1" % p]) for r in rows)) for p in PL)
    d["max_bytes_P3"] = max(int(r["bytes_P3"]) for r in rows)
    max_bytes = max(max_bytes, d["max_bytes_P3"])
    res[s] = d

print("== per set, archived limit (x1); values to 6 decimals, RESULTS.md prints 4")
print("set    n      above(float/decimal) largest_H_min(row)  mean_H P1 P2 P3a P3b                      smallest_mean(planner)  above_by_planner P1/P2/P3a/P3b  nearest_H_min_below/above_0.05")
for s in ORDER:
    x = res[s]["x1"]
    print("%-6s %6d %5d/%-5d %.6f(%d)  %s  %.6f(%s)  %s  %.6f/%s" % (s, res[s]["n"], x["above"], x["above_dec"], x["largest"], x["largest_row"],
          " ".join("%.6f" % x["means"][p] for p in PL), x["best_mean"], x["best_planner"], "/".join(str(x["above_by_planner"][p]) for p in PL),
          x["nearest_below_0.05"], ("%.6f" % x["nearest_above_0.05"]) if x["above"] else "-"))
print("total environments %d ; costs examined %d ; costs below optimum by more than 1e-9: %d" % (tot_env, n_costs, n_below))
print("totals H_min>0.05: x1 %d  p125 %d  p150 %d   (exact decimal test: %d %d %d)" % (tot_above["x1"], tot_above["p125"], tot_above["p150"], tot_above_dec["x1"], tot_above_dec["p125"], tot_above_dec["p150"]))
for lim in LIM:
    bm = max(ORDER, key=lambda s: res[s][lim]["best_mean"])
    fam = [s for s in ORDER if not s.startswith("S1")]
    bm2 = max(fam, key=lambda s: res[s][lim]["best_mean"])
    print("limit %-4s above %5d largest_H_min %.6f (%s row %d) ; largest smallest-planner-mean over a set %.6f (%s) ; same excluding S1 %.6f (%s)" % (
        lim, tot_above[lim], glob_max[lim][0], glob_max[lim][1], glob_max[lim][2], res[bm][lim]["best_mean"], bm, res[bm2][lim]["best_mean"], bm2))
print("per set at p125/p150: above, largest, smallest planner mean")
for s in ORDER:
    print("  %-6s p125 %5d %.6f %.6f(%s) | p150 %5d %.6f %.6f(%s)" % (s, res[s]["p125"]["above"], res[s]["p125"]["largest"], res[s]["p125"]["best_mean"], res[s]["p125"]["best_planner"],
          res[s]["p150"]["above"], res[s]["p150"]["largest"], res[s]["p150"]["best_mean"], res[s]["p150"]["best_planner"]))
print("largest work at x1 by set (P1 P2 P3a P3b), share of 295000 for P3a/P3b; max bytes_P3")
for s in ORDER:
    w = res[s]["max_work"]
    print("  %-6s %d %d %d %d   P3a %.6f P3b %.6f  bytes %d" % (s, w["P1"], w["P2"], w["P3a"], w["P3b"], w["P3a"] / 295000.0, w["P3b"] / 295000.0, res[s]["max_bytes_P3"]))

print("== the rows with H_min > 0.05 at x1: %d" % len(open_rows))
print("  by set:", dict(Counter(o["set"] for o in open_rows)))
print("  price split:", dict(sorted(Counter(o["price"] for o in open_rows).items())))
print("  reliability:", dict(Counter(o["rel"] for o in open_rows)))
print("  erasure:", dict(sorted(Counter(o["erase"] for o in open_rows).items())))
print("  distinct targets:", dict(sorted(Counter(o["nd"] for o in open_rows).items())))
print("  horizon T:", dict(sorted(Counter(o["T"] for o in open_rows).items())))
print("  H_min smallest %.6f largest %.6f (over the 0.05 line by %.6f .. %.6f)" % (min(o["hmin"] for o in open_rows), max(o["hmin"] for o in open_rows), min(o["hmin"] for o in open_rows) - 0.05, max(o["hmin"] for o in open_rows) - 0.05))
print("  all four planners' stored cost strings identical in every one of them:", all(len(o["cost_strings"]) == 1 for o in open_rows), "; largest spread %.3e" % max(o["spread"] for o in open_rows))
print("  largest |cost - never-buy cost (own formula)| %.3e" % max(o["never_diff"] for o in open_rows))
oc = Counter(o["opt"] for o in open_rows)
print("  distinct optimum values: %d ; multiplicities %s" % (len(oc), sorted(oc.values(), reverse=True)))
ticks = sum(o["T"] for o in open_rows)
par = sum(1 for o in open_rows for t in range(o["T"]) if o["schedule"].split(",")[t % len(o["schedule"].split(","))].endswith(":0"))
print("  ticks %d of which parity targets %d" % (ticks, par))
for o in open_rows:
    print("   %-6s row %5d %-12s T %2d price %s rel %s erase %s nd %2d opt %s H_min %.6f" % (o["set"], o["row"], o["scan"], o["T"], o["price"], o["rel"], o["erase"], o["nd"], o["opt"], o["hmin"]))

# ---- comparison with the RESULTS.md tables, parsed from the file ----
txt = open(results_md).read()
def sect(a, b):
    i = txt.index(a); j = txt.index(b, i)
    return txt[i:j]
t1 = [l for l in sect("## Result on the declared sets", "### The 28 environments").split("\n") if l.startswith("|")]
keymap = [("S0,", "S0"), ("S1, counterexamples E1", "S1_x2"), ("S1, counterexamples X1", "S1_x4"), ("A8 ", "A8"), ("B9 ", "B9"), ("B10 ", "B10"), ("R (", "R"), ("C9 ", "C9"), ("C10 ", "C10"), ("R2 ", "R2")]
mism = []
ncmp = 0
def num(sx):
    return sx.replace("*", "").replace(",", "").strip()
seen = set()
for l in t1:
    cells = [c.strip() for c in l.strip().strip("|").split("|")]
    for pref, s in keymap:
        if cells[0].startswith(pref):
            seen.add(s)
            x = res[s]["x1"]
            mine = [str(res[s]["n"]), str(x["above"]), "%.4f" % x["largest"], "%.4f" % x["best_mean"], " / ".join(str(x["above_by_planner"][p]) for p in PL)]
            theirs = [num(cells[1]), num(cells[2]), num(cells[3]), num(cells[4]), " / ".join(num(v) for v in cells[5].split("/"))]
            for name, a, b in zip(["environments", "H_min above 0.05", "largest H_min", "best planner mean", "planners above 0.05"], mine, theirs):
                ncmp += 1
                if a != b:
                    mism.append("table 1 %s %s: replay %s, RESULTS.md %s" % (s, name, a, b))
    if cells[0].replace("*", "").strip() == "All":
        for name, a, b in zip(["environments", "H_min above 0.05", "largest H_min"], [str(tot_env), str(tot_above["x1"]), "%.4f" % glob_max["x1"][0]], [num(cells[1]), num(cells[2]), num(cells[3])]):
            ncmp += 1
            if a != b:
                mism.append("table 1 All %s: replay %s, RESULTS.md %s" % (name, a, b))
        seen.add("All")
assert seen == set(ORDER) | {"All"}, seen
t2 = [l for l in sect("## How much this depends on the price list", "## Checks").split("\n") if l.startswith("|")]
for l in t2:
    cells = [c.strip() for c in l.strip().strip("|").split("|")]
    for label, lim in (("As declared", "x1"), ("25% dearer", "p125"), ("50% dearer", "p150")):
        if cells[0] == label:
            seen.add(label)
            bm = max(ORDER, key=lambda s: res[s][lim]["best_mean"])
            fam = [s for s in ORDER if not s.startswith("S1")]
            bm2 = max(fam, key=lambda s: res[s][lim]["best_mean"])
            ncmp += 2
            if num(cells[1]) != str(tot_above[lim]):
                mism.append("table 2 %s count: replay %d, RESULTS.md %s" % (label, tot_above[lim], cells[1]))
            if num(cells[2]) != "%.4f" % glob_max[lim][0]:
                mism.append("table 2 %s largest H_min: replay %.4f, RESULTS.md %s" % (label, glob_max[lim][0], cells[2]))
            vals = re.findall(r"(\d\.\d{4}) \(([^)]*)\)", cells[3])
            print("  table 2 row %-11s RESULTS.md cell: %r ; replay: all sets %.4f (%s), S0+families %.4f (%s)" % (label, cells[3], res[bm][lim]["best_mean"], bm, res[bm2][lim]["best_mean"], bm2))
            ncmp += 1
            if vals[0][0] != "%.4f" % res[bm][lim]["best_mean"] or not ((bm == "S1_x4" and vals[0][1].startswith("S1 X1 to X3")) or vals[0][1] == bm):
                mism.append("table 2 %s largest best-planner mean: replay %.4f (%s), RESULTS.md %s" % (label, res[bm][lim]["best_mean"], bm, cells[3]))
            if len(vals) > 1:
                ncmp += 1
                if vals[1][0] != "%.4f" % res[bm2][lim]["best_mean"] or vals[1][1] != bm2:
                    mism.append("table 2 %s second figure: replay %.4f (%s), RESULTS.md %s" % (label, res[bm2][lim]["best_mean"], bm2, cells[3]))
assert {"As declared", "25% dearer", "50% dearer"} <= seen
print("== comparison with RESULTS.md tables: %d cells compared, %d mismatches" % (ncmp, len(mism)))
for m in mism:
    print("  MISMATCH", m)
