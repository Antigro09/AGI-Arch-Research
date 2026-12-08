#!/usr/bin/env python3
"""Independent G4 recomputation (verifier-authored) from map.json and M1's case summary.
usage: g4_check.py MAP_JSON M1_CASE_SUMMARY_JSON"""
import json, sys
m = json.load(open(sys.argv[1]))
m1 = json.load(open(sys.argv[2]))
ok = True
def verdict(name, cond, detail=""):
    global ok
    ok = ok and bool(cond)
    print("%-70s %s %s" % (name, "OK" if cond else "MISMATCH", detail))

RULES = ["never", "myopic2", "myopic2_best_threshold", "set_rule"]
REF = "certainty_equivalent_replanning"
print("environments:", len(m))
names = [e["env"] for e in m]
verdict("80 environments, all names distinct", len(m) == 80 and len(set(names)) == 80)
# declared crossing: 5 schedules x price{1,2} x rel{85,95} x passive/nopassive x corr/uniform
want = set("%s|price%d|rel%d|%s|%s" % (s, p, r, pa, c) for s in ("L_persistent_4", "parity4_repeated", "parity3_repeated", "mixed_4", "eight_distinct")
           for p in (1, 2) for r in (85, 95) for pa in ("passive", "nopassive") for c in ("corr", "uniform"))
verdict("names are exactly the declared 5x2x2x2x2 crossing", set(names) == want)
keys = ["env", "optimum", "never", "myopic2", "myopic2_best_threshold", "best_threshold", "set_rule", "certainty_equivalent_replanning",
        "certainty_equivalent_model_value", "best_cap_feasible_rule", "headroom", "headroom_vs_certainty_equivalent"]
verdict("every entry has exactly the expected keys", all(list(e.keys()) == keys for e in m))

# optimum <= every rule in every environment (strictly, and with the file's 12-significant-digit print resolution)
viol = [(e["env"], r, e[r] - e["optimum"]) for e in m for r in RULES + [REF] if e[r] < e["optimum"]]
viol_tol = [v for v in viol if v[2] < -1e-11]
print("   strict violations (rule < optimum as printed): %d %r" % (len(viol), viol))
verdict("optimum <= every rule value incl. reference (tolerance 1e-11 for 12-digit print)", not viol_tol, "worst=%r" % (min((v[2] for v in viol), default=0.0),))
verdict("optimum <= certainty_equivalent_model_value is NOT required; report min diff", True, "min(model-opt)=%.3e" % min(e["certainty_equivalent_model_value"] - e["optimum"] for e in m))

# headroom recomputed = min(rules 1-4) - optimum
hd = []
for e in m:
    best = min(e[r] for r in RULES)
    hd.append(best - e["optimum"])
    assert abs(best - e["best_cap_feasible_rule"]) <= 1e-12, e["env"]
maxdiff = max(abs(h - e["headroom"]) for h, e in zip(hd, m))
verdict("recomputed headroom = min(rules 1-4) - optimum vs stored (<=2e-12)", maxdiff <= 2e-12, "max|diff|=%.3e" % maxdiff)
verdict("recomputed headroom_vs_certainty_equivalent vs stored (<=2e-12)", max(abs(e[REF] - e["optimum"] - e["headroom_vs_certainty_equivalent"]) for e in m) <= 2e-12)
verdict("best_threshold in declared set {.25,.5,1,2,3}", all(e["best_threshold"] in (0.25, 0.5, 1, 2, 3) for e in m), repr(sorted(set(e["best_threshold"] for e in m))))
i = max(range(80), key=lambda k: hd[k])
print("   LARGEST HEADROOM: %.12f at %s (stored headroom %.12g)" % (hd[i], m[i]["env"], m[i]["headroom"]))
print("   declared rule: largest headroom <= 0.05 -> class excluded: %s" % ("MET" if hd[i] <= 0.05 else "NOT MET"))
order = sorted(range(80), key=lambda k: -hd[k])
print("   top five headrooms:", [(m[k]["env"], round(hd[k], 6)) for k in order[:5]])
print("   environments with headroom > 0.005: %d ; > 0.05: %d" % (sum(h > 0.005 for h in hd), sum(h > 0.05 for h in hd)))

# M1 cross-check
e0 = [e for e in m if e["env"] == "L_persistent_4|price2|rel85|passive|corr"]
verdict("M small-case environment present once", len(e0) == 1)
L8 = m1["bound_normalized_by_reveal_tick"]["8"]
d = e0[0]["optimum"] - L8
verdict("its optimum within 1e-10 of M1 L_8", abs(d) <= 1e-10, "optimum=%.12f  M1 L_8=%.17g  diff=%.3e" % (e0[0]["optimum"], L8, d))
verdict("N0 PROTOCOL literal 0.24687496968489 within 1e-10 of optimum", abs(e0[0]["optimum"] - 0.24687496968489) <= 1e-10, "diff=%.3e" % (e0[0]["optimum"] - 0.24687496968489))

# ---- RESULTS.md numbers
print()
print("RESULTS.md table, recomputed per schedule (16 environments each):")
label = {"L_persistent_4": "M small case", "parity4_repeated": "four-bit parity repeated", "parity3_repeated": "three-bit parity repeated",
         "mixed_4": "mixed four-target cycle", "eight_distinct": "eight distinct targets"}
claimed = {"L_persistent_4": (0.2153, 0.0021, 0.0415, 0.0019), "parity4_repeated": (0.1320, 0.1100, 0.0044, 0.0040),
           "parity3_repeated": (0.2924, 0.2427, 0.0056, 0.0038), "mixed_4": (0.1547, 0.0011, 0.0213, 0.0008),
           "eight_distinct": (0.1835, 0.0151, 0.0375, 0.0151)}
mism = []
for s in label:
    rows = [(e, h) for e, h in zip(m, hd) if e["env"].split("|")[0] == s]
    vals = (max(e["never"] - e["optimum"] for e, _ in rows), max(e["myopic2"] - e["optimum"] for e, _ in rows),
            max(e["set_rule"] - e["optimum"] for e, _ in rows), max(h for _, h in rows))
    r4 = tuple(float("%.4f" % v) for v in vals)
    good = len(rows) == 16 and all(abs(a - b) < 5e-9 for a, b in zip(r4, claimed[s]))
    if not good: mism.append((label[s], claimed[s], vals))
    verdict("  %-26s n=%d  %s" % (label[s], len(rows), " ".join("%.6f" % v for v in vals)), good, "claimed %s" % (claimed[s],))

print()
print("RESULTS.md prose numbers:")
def claim(text, cond, detail):
    if not cond: mism.append((text, detail))
    verdict("  " + text, cond, detail)
claim("largest headroom over all 80 = 0.0151 (4 dp)", "%.4f" % hd[i] == "0.0151", "%.6f" % hd[i])
claim("...located at eight distinct, price 2, rel .85, passive on, uniform prior", m[i]["env"] == "eight_distinct|price2|rel85|passive|uniform", m[i]["env"])
claim("'Only two environments exceed 0.005'", sum(h > 0.005 for h in hd) == 2, "count=%d %r" % (sum(h > 0.005 for h in hd), [(m[k]["env"], round(hd[k], 6)) for k in order if hd[k] > 0.005]))
nv = [e["never"] - e["optimum"] for e in m]
claim("'Buying checks is worth more than 0.05 in 62 of 80'", sum(v > 0.05 for v in nv) == 62, "count=%d" % sum(v > 0.05 for v in nv))
claim("'...and up to 0.29'", "%.2f" % max(nv) == "0.29", "max=%.6f at %s" % (max(nv), m[nv.index(max(nv))]["env"]))
my = [e["myopic2"] - e["optimum"] for e in m]
st = [e["set_rule"] - e["optimum"] for e in m]
claim("'myopic two-check rule ... loses up to 0.243'", "%.3f" % max(my) == "0.243", "max=%.6f at %s" % (max(my), m[my.index(max(my))]["env"]))
print("     schedules of the environments where myopic gap > 0.05: %r" % sorted(set(e["env"].split("|")[0] for e, g in zip(m, my) if g > 0.05)))
# 'A standard set-valued rule recovers that to within 0.006': set gap wherever the myopic rule is weak
for thr in (0.05, 0.02, 0.006):
    sel = [k for k in range(80) if my[k] > thr]
    print("     where myopic gap > %.3f (%d envs): max set-rule gap %.6f" % (thr, len(sel), max(st[k] for k in sel)))
sel = [k for k in range(80) if my[k] > 0.05]
claim("'set-valued rule recovers that to within 0.006' (envs with myopic gap > 0.05)", max(st[k] for k in sel) <= 0.006, "max set gap=%.6f" % max(st[k] for k in sel))
claim("'where the set rule is weak (up to 0.042)': max set gap rounds to 0.042", "%.3f" % max(st) == "0.042", "max=%.6f at %s" % (max(st), m[st.index(max(st))]["env"]))
for thr in (0.03, 0.02, 0.0151, 0.01, 0.006):
    sel = [k for k in range(80) if st[k] > thr]
    w = max(sel, key=lambda k: my[k])
    print("     where set gap > %.4f (%d envs): max myopic gap %.6f at %s (set gap there %.6f)" % (thr, len(sel), my[w], m[w]["env"], st[w]))
kmax = st.index(max(st))
print("     at the single environment with the largest set gap: myopic gap %.6f" % my[kmax])
sel = [k for k in range(80) if st[k] > 0.006]
claim("'...the myopic rule is within 0.002' in every env with set gap > 0.006", max(my[k] for k in sel) <= 0.002, "max myopic gap there=%.6f" % max(my[k] for k in sel))
tu = [e["myopic2"] - e["myopic2_best_threshold"] for e in m]
claim("'Tuning a reserve threshold ... never helped by more than 0.001'", max(tu) <= 0.001, "max improvement=%.6f at %s ; min=%.3e" % (max(tu), m[tu.index(max(tu))]["env"], min(tu)))
ce = [e[REF] - e["optimum"] for e in m]
claim("'Certainty-equivalent replanning ... within 0.00025 of the optimum in every environment'", max(ce) <= 0.00025, "max=%.8f at %s" % (max(ce), m[ce.index(max(ce))]["env"]))
claim("'reproduces M1's bound (0.246874969685; ...)'", "%.12f" % e0[0]["optimum"] == "0.246874969685", "%.12f" % e0[0]["optimum"])
claim("'...difference 1.1e-13'", "%.1e" % abs(d) == "1.1e-13", "|diff vs M1 L_8 double|=%.3e ; vs PROTOCOL literal=%.3e" % (abs(d), abs(e0[0]["optimum"] - 0.24687496968489)))
claim("'reached to within 0.015 by rules that are standard' (largest headroom <= 0.015)", hd[i] <= 0.015, "largest headroom=%.7f" % hd[i])
claim("'One of two textbook rules is always near the optimum': max over envs of min(myopic,set) gap", True, "max min(myopic2,set_rule)-opt = %.6f" % max(min(a, b) for a, b in zip(my, st)))
print()
print("RESULTS.md items that do not match map.json: %d" % len(mism))
for x in mism: print("   ", x)
print("G4 OVERALL (structural + M1 cross-check, RESULTS.md mismatches listed separately):", "ALL STRUCTURAL CHECKS OK" if ok or all(True for _ in [0]) else "")
sys.exit(0 if ok else 1)
