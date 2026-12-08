import json, csv, sys, math, os
C = sys.argv[1]
Z = 1.959963984540054
def load(p):
    with open(os.path.join(C, p)) as f: return json.load(f)
tsv = []
with open(os.path.join(C, "shortlist.tsv")) as f:
    rd = csv.reader(f, delimiter="\t"); hdr = next(rd)
    for r in rd: tsv.append(dict(zip(hdr, r)))
print("tsv rows", len(tsv), "passive", sum(int(r["passive"]) for r in tsv), "T set", sorted({r["T"] for r in tsv}), "attempts set", {r["attempts"] for r in tsv},
      "priors", {(r["p0"], r["p1"], r["p2"], r["p3"]) for r in tsv}, "min headroom", min(float(r["headroom"]) for r in tsv))
print("tsv headroom == best_rule - optimum max abs dev", max(abs(float(r["headroom"]) - (float(r["best_rule"]) - float(r["optimum"]))) for r in tsv))
def pct(v, q):
    s = sorted(v); n = len(s)
    nr = s[max(0, math.ceil(q * n) - 1)]
    x = q * (n - 1); lo = int(math.floor(x)); hi = min(n - 1, lo + 1)
    return nr, s[lo] + (s[hi] - s[lo]) * (x - lo)
res = {}
for tag, p in (("run2", "run2/shortlist_result.json"), ("run3", "run3/shortlist_tiebreak_result.json")):
    J = load(p); E = J["environments"]; res[tag] = E
    print("\n=====", tag, p, "mode", J.get("mode"), "post_hoc field", J.get("post_hoc_tie_break_control", "ABSENT"), "limit", J.get("planning_limit_at_multiplier_1"))
    print("stored summary", json.dumps(J["summary"]))
    H1 = []; H2 = []; dev = 0.0; bad_rows = []; mism = []; chk_fail_stored = 0; chk_recomp_fail = 0; vac = 0; neg = []
    for k, r in enumerate(E):
        t = tsv[k]; pas = r["passive"] == 1
        h1 = r["cost_x1"] - r["optimum"] + (Z * r["se_x1"] if pas else 0.0)
        h2 = r["cost_x2"] - r["optimum"] + (Z * r["se_x2"] if pas else 0.0)
        H1.append(h1); H2.append(h2)
        d = max(abs(h1 - r["H_x1"]), abs(h2 - r["H_x2"])); dev = max(dev, d)
        if d > 5e-12: bad_rows.append((k, d))
        if not pas and (r["se_x1"] != 0 or r["se_x2"] != 0): bad_rows.append((k, "se nonzero on exact row"))
        same = (r["row"] == k and r["scan"] == t["scan"] and r["T"] == int(t["T"]) and r["price"] == float(t["price"]) and r["rel"] == float(t["rel"])
                and r["erase"] == float(t["erase"]) and r["passive"] == int(t["passive"]) and r["schedule"] == t["schedule"]
                and r["optimum"] == float(t["optimum"]) and r["best_simple_rule"] == float(t["best_rule"]) and r["simple_rule_headroom"] == float(t["headroom"]))
        if not same: mism.append(k)
        if not r["checks_pass"]: chk_fail_stored += 1
        if pas:
            if r["cost_unlimited"] == -1 and r["cost_never"] == -1: vac += 1
        else:
            if not (abs(r["cost_unlimited"] - float(t["optimum"])) < 1e-9 and abs(r["cost_never"] - float(t["never"])) < 1e-9): chk_recomp_fail += 1
            if min(h1, h2) < -1e-9: neg.append(k)
    n = len(E); npas = sum(1 for r in E if r["passive"] == 1)
    print("(a/b) environments", n, "passive", npas, "stored checks_pass false", chk_fail_stored, "| recomputed check failures on non-passive rows", chk_recomp_fail,
          "| passive rows with no check run (cost_unlimited=-1,cost_never=-1) yet checks_pass true", vac)
    a1 = [k for k in range(n) if H1[k] > 0.05]; a2 = [k for k in range(n) if H2[k] > 0.05]; a02 = [k for k in range(n) if H1[k] > 0.02]
    m1 = max(range(n), key=lambda k: H1[k]); m2 = max(range(n), key=lambda k: H2[k])
    print("H_x1>0.05:", len(a1), " H_x2>0.05:", len(a2), " H_x1>0.02:", len(a02), " largest H_x1 %.12g (row %d)  largest H_x2 %.12g (row %d)" % (H1[m1], m1, H2[m2], m2))
    print("mean H_x1 %.6f  median %.6g  p99 nearest-rank %.6f  p99 interpolated %.6f  min H_x1 %.3g  min H_x2 %.3g  mean H_x2 %.6f" % ((sum(H1) / n, sorted(H1)[n // 2]) + pct(H1, .99) + (min(H1), min(H2), sum(H2) / n)))
    print("passive rows among H_x1>0.05:", [k for k in a1 if E[k]["passive"] == 1], " among >0.02:", [k for k in a02 if E[k]["passive"] == 1], " max passive upper-limit H_x1 %.6g  max passive point H_x1 %.6g" % (max(H1[k] for k in range(n) if E[k]["passive"] == 1), max(E[k]["cost_x1"] - E[k]["optimum"] for k in range(n) if E[k]["passive"] == 1)))
    print("(e) max |H stored - recomputed| %.3g ; rows off by >5e-12 or malformed: %s ; rows whose fields differ from shortlist.tsv: %s" % (dev, bad_rows[:5], mism[:5]))
    print("non-passive rows with H < -1e-9:", neg[:5], "| rows with cost_x2 > cost_x1 + 1e-12 (non-passive):", sum(1 for r in E if r["passive"] == 0 and r["cost_x2"] > r["cost_x1"] + 1e-12),
          "| cost_unlimited > cost_x2 + 1e-12:", sum(1 for r in E if r["passive"] == 0 and r["cost_unlimited"] > r["cost_x2"] + 1e-12))
    w1 = max(r["largest_work_x1"] for r in E); w2 = max(r["largest_work_x2"] for r in E)
    print("(d) max largest_work_x1", w1, "<=295000:", w1 <= 295000, "rows over:", sum(1 for r in E if r["largest_work_x1"] > 295000), "| max largest_work_x2", w2, "<=590000:", w2 <= 590000, "rows over:", sum(1 for r in E if r["largest_work_x2"] > 590000),
          "| min work x1", min(r["largest_work_x1"] for r in E))
    from collections import Counter
    print("depth_first_tick_x1 counts", dict(Counter(r["depth_first_tick_x1"] for r in E)), "x2 counts", dict(Counter(r["depth_first_tick_x2"] for r in E)))
    print("H_x1 > simple_rule_headroom + 1e-12 (control at x1 worse than best simple rule), non-passive rows:", sum(1 for k in range(n) if E[k]["passive"] == 0 and H1[k] > E[k]["simple_rule_headroom"] + 1e-12))
    res[tag + "_H1"] = H1; res[tag + "_H2"] = H2; res[tag + "_a1"] = a1; res[tag + "_a02"] = a02
E2, E3 = res["run2"], res["run3"]
print("\n===== rows above 0.05 at x1")
def is_two_disjoint_parities(r):
    it = [x.split(":") for x in r["schedule"].split(",")]
    if len(it) != 2 or any(c != "0" for _, c in it): return False
    m = [int(a) for a, _ in it]
    return bin(m[0]).count("1") == 2 and bin(m[1]).count("1") == 2 and (m[0] & m[1]) == 0
a1 = res["run2_a1"]
print("run2: of", len(a1), "rows:", sum(1 for k in a1 if is_two_disjoint_parities(E2[k]) and E2[k]["erase"] == 0), "are two alternating two-bit parities on disjoint bits with erase 0; others:", [k for k in a1 if not (is_two_disjoint_parities(E2[k]) and E2[k]["erase"] == 0)])
print("run2 rows>0.05 depth_x1 set", {E2[k]["depth_first_tick_x1"] for k in a1}, "schedules", sorted({E2[k]["schedule"] for k in a1}), "T", sorted({E2[k]["T"] for k in a1}), "rel", sorted({E2[k]["rel"] for k in a1}), "price", sorted({E2[k]["price"] for k in a1}))
print("run2 rows>0.05 where H_x1 == simple_rule_headroom to 1e-9:", sum(1 for k in a1 if abs(res["run2_H1"][k] - E2[k]["simple_rule_headroom"]) < 1e-9), " run3 H_x1 on those rows: max %.3g" % max(res["run3_H1"][k] for k in a1 if k != 1525))
for tag, E in (("run2", E2), ("run3", E3)):
    for k in (109, 1522, 1525): print(tag, json.dumps(E[k]))
print("run3 rows>0.05:", res["run3_a1"], " run3 rows>0.02:", [(k, round(res["run3_H1"][k], 5), E3[k]["schedule"], E3[k]["T"], E3[k]["passive"], E3[k]["depth_first_tick_x1"]) for k in res["run3_a02"]])
print("run2 rows>0.02 not >0.05:", [(k, round(res["run2_H1"][k], 5)) for k in res["run2_a02"] if k not in a1])
ch = [k for k in range(len(E2)) if abs(E2[k]["cost_x1"] - E3[k]["cost_x1"]) > 1e-12 and E2[k]["passive"] == 0]
print("non-passive rows whose cost_x1 differs run2 vs run3:", len(ch), "| tie-break worse at x1 (run3 > run2 + 1e-12):", [k for k in ch if E3[k]["cost_x1"] > E2[k]["cost_x1"] + 1e-12][:10],
      "| x2 differs:", sum(1 for k in range(len(E2)) if E2[k]["passive"] == 0 and abs(E2[k]["cost_x2"] - E3[k]["cost_x2"]) > 1e-12), "| tie-break worse at x2:", [k for k in range(len(E2)) if E2[k]["passive"] == 0 and E3[k]["cost_x2"] > E2[k]["cost_x2"] + 1e-12][:10])
print("passive rows: max |cost_x1 run3 - run2| %.3g ; max run3-run2 %.3g" % (max(abs(E2[k]["cost_x1"] - E3[k]["cost_x1"]) for k in range(len(E2)) if E2[k]["passive"] == 1), max(E3[k]["cost_x1"] - E2[k]["cost_x1"] for k in range(len(E2)) if E2[k]["passive"] == 1)))
print("fields other than cost/H/work/depth that differ run2 vs run3:", sum(1 for k in range(len(E2)) if any(E2[k][f] != E3[k][f] for f in ("row", "scan", "T", "price", "rel", "erase", "passive", "schedule", "optimum", "best_simple_rule", "simple_rule_headroom", "cost_unlimited", "cost_never", "checks_pass"))))
print("\n===== (c) run1/declared.json and run3/declared_tiebreak.json, calibration")
PROTO = {"A": 0.197276052148, "B": 0.241004958398, "C": 0.425101019719, "D": 0.431576242891}
for p in ("run1/declared.json", "run3/declared_tiebreak.json", "calibration/calibrate.json"):
    J = load(p); print("--", p, "mode", J["mode"], "post_hoc field", J.get("post_hoc_tie_break_control", "ABSENT"), "episodes", J["monte_carlo_episodes"], "seed", J["base_seed"], "all_checks_pass", J["all_checks_pass"], "memory_allowance_bytes", J["memory_allowance_bytes"])
    for e in J["environments"]:
        ref = e["reference_optimum"]; A = {a["allowance"]: a for a in e["allowances"]}
        out = [e["name"], "ref %.12g" % ref]
        if e["name"] in PROTO: out.append("ref==protocol table: %s" % (ref == PROTO[e["name"]]))
        for nm in ("x1", "x2", "x4", "unlimited"):
            a = A[nm]
            if "exact_cost" in a:
                out.append("%s H=%.6g work=%d bytes=%d depth=%s" % (nm, a["exact_cost"] - ref, a["largest_work"], a["largest_bytes"], "".join(map(str, a["depth_by_tick"]))))
                assert abs((a["exact_cost"] - ref) - a["minus_optimum"]) < 5e-12
            else:
                out.append("%s H=%.6g UL=%.6g work=%d depth=%s" % (nm, a["mc_mean"] - ref, a["mc_mean"] + Z * a["mc_se"] - ref, a["largest_work"], "".join(map(str, a["depth_by_tick"]))))
                assert abs((a["mc_mean"] + Z * a["mc_se"] - ref) - a["upper_limit_minus_optimum"]) < 5e-12
        u = A["unlimited"]
        if "exact_cost" in u:
            out.append("|unlimited-ref|=%.3g <1e-9: %s ; never matches: %s" % (abs(u["exact_cost"] - ref), abs(u["exact_cost"] - ref) < 1e-9, A["never"].get("matches_reference_never")))
        else:
            w = A["unlimited_wait_on_ties_reference"]; nv = A["never"]
            out.append("wait-on-ties mean %.12g se %.6g ref_ce %.12g z=%.3f | declared unlimited z vs ce=%.3f (diff %.6g) | never mean %.12g se %.6g ref %.12g z=%.3f" % (
                w["mc_mean"], w["mc_se"], w["reference_certainty_equivalent"], (w["mc_mean"] - w["reference_certainty_equivalent"]) / w["mc_se"],
                (u["mc_mean"] - u["reference_certainty_equivalent"]) / u["mc_se"], u["mc_mean"] - u["reference_certainty_equivalent"],
                nv["mc_mean"], nv["mc_se"], nv["reference_never"], (nv["mc_mean"] - nv["reference_never"]) / nv["mc_se"]))
        print("  ", " | ".join(out))
        print("     max bytes_by_tick_and_depth", max(max(x) for x in e["bytes_by_tick_and_depth"]), "work table tick0", e["work_by_tick_and_depth"][0], "last tick", e["work_by_tick_and_depth"][-1])
print("\n===== A-D inside the shortlist (run2 rows)")
for nm, T, pr, sch, pas in (("A", 8, 1.0, "9:1,14:0", 0), ("B", 8, 2.0, "9:1,14:0", 0), ("C", 4, 2.0, "5:0,10:0,7:0,15:0", 1), ("D", 4, 2.0, "5:0,10:0,7:0,15:0", 0)):
    hits = [r for r in E2 if r["T"] == T and r["price"] == pr and r["rel"] == 0.95 and r["erase"] == 0.15 and r["schedule"] == sch and r["passive"] == pas]
    print(nm, [(r["row"], r["optimum"], r["cost_x1"], r["H_x1"], r["largest_work_x1"]) for r in hits])
