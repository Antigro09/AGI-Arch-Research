#!/usr/bin/env python3
"""Independent G3 recomputation (verifier-authored) from a roster.json alone,
plus optional cross-checks against the per-schedule receipts and the archive.
usage: g3_recompute.py ROSTER_DIR [ARCHIVE_DIR]"""
import json, math, sys
from fractions import Fraction
from statistics import NormalDist

rd = sys.argv[1]
archive = sys.argv[2] if len(sys.argv) > 2 else None
ok = True
def verdict(name, cond, detail=""):
    global ok
    ok = ok and bool(cond)
    print("%-66s %s %s" % (name, "OK" if cond else "MISMATCH", detail))

R = json.load(open(rd + "/roster.json"))
FS = json.load(open(rd + "/family_summary.json"))
z = NormalDist().inv_cdf(0.975)
print("z = %.15f" % z)
lay = R["layouts"]
verdict("128 schedules, n_fresh_per_layout 20000", len(lay) == 128 and R["n_fresh_per_layout"] == 20000)
verdict("ids are persistent 0..63 then transfer 0..63", [(x["family"], x["family_id"], x["layout"]) for x in lay] ==
        [("persistent", 0, i) for i in range(64)] + [("transfer", 1, i) for i in range(64)])

per = []
maxdm = maxds = maxdg = 0.0
for x in lay:
    h = x["control_loss_spent_histogram"]
    n = s1 = s2 = 0
    paid = 0
    for k, c in h.items():
        loss, spent = (int(v) for v in k.split(","))
        assert loss % 10 == 0 and 0 <= loss <= 80 and spent % 2 == 0 and 0 <= spent <= 8 and c > 0, (k, c)
        v = loss + spent
        n += c; s1 += c * v; s2 += c * v * v; paid += c * spent
    mean_x = Fraction(s1, n) / 80
    var_x = (Fraction(s2) - Fraction(s1 * s1, n)) / (n - 1) / 6400
    mean, se = float(mean_x), math.sqrt(float(var_x / n))
    gap = mean - x["L"]
    maxdm = max(maxdm, abs(mean - x["control_mean"])); maxds = max(maxds, abs(se - x["control_se"])); maxdg = max(maxdg, abs(gap - x["B_minus_L"]))
    per.append(dict(fam=x["family"], i=x["layout"], n=n, L=x["L"], mean=mean, se=se, gap=gap, zgap=gap / se,
                    paid=paid / 2 / n, blocks=x["touched_blocks"], cap=x["passive_cap"], trunc=x["truncated"],
                    ibad=x["harness_integer_mismatches"], fdiff=x["harness_max_float_difference"],
                    paid_stored=x["control_mean_paid_attempts"], realized=x["archived_realized_1x_cost"]))
verdict("every histogram totals 20000 episodes", all(p["n"] == 20000 for p in per))
verdict("recomputed per-schedule mean vs stored (<=1e-12)", maxdm <= 1e-12, "max|diff|=%.3e" % maxdm)
verdict("recomputed per-schedule se vs stored (<=1e-12)", maxds <= 1e-12, "max|diff|=%.3e" % maxds)
verdict("recomputed per-schedule B-L vs stored (<=1e-12)", maxdg <= 1e-12, "max|diff|=%.3e" % maxdg)
verdict("paid attempts from histogram vs stored (<=1e-12)", max(abs(p["paid"] - p["paid_stored"]) for p in per) <= 1e-12)
verdict("cap rule: 8 if blocks<=3 else 6; truncated iff cap<8", all(p["cap"] == (8 if p["blocks"] <= 3 else 6) and p["trunc"] == (p["cap"] < 8) for p in per))
verdict("every L in (0,1) and every se > 0", all(0 < p["L"] < 1 and p["se"] > 0 for p in per))

print()
print("Declared family rule (PROTOCOL.md): U_family - L_family <= 0.05  => retired as a superiority design")
for fam in ("persistent", "transfer"):
    rows = [p for p in per if p["fam"] == fam]
    m = len(rows)
    Lf = sum(p["L"] for p in rows) / m
    Bf = sum(p["mean"] for p in rows) / m
    sef = math.sqrt(sum(p["se"] ** 2 for p in rows)) / m
    U = Bf + z * sef
    neg = [p for p in rows if p["gap"] < 0]
    worst = min(rows, key=lambda p: p["zgap"])
    above = [p for p in rows if p["gap"] > 0.05]
    big = max(rows, key=lambda p: p["gap"])
    print("--- %s (%d schedules)" % (fam, m))
    print("   mean bound L_family            %.12f" % Lf)
    print("   mean control expectation B     %.12f" % Bf)
    print("   se of B (independent)          %.12f" % sef)
    print("   U = B + z*se                   %.12f" % U)
    print("   B - L                          %.12f" % (Bf - Lf))
    print("   U - L                          %.12f   rule U-L<=0.05: %s" % (U - Lf, "MET" if U - Lf <= 0.05 else "NOT MET"))
    print("   schedules with control mean below bound: %d  %s" % (len(neg), [(p["i"], round(p["gap"], 6), round(p["zgap"], 3)) for p in sorted(neg, key=lambda p: p["zgap"])]))
    print("   most negative gap: layout %d gap %.6f = %.4f se (L %.6f, mean %.6f, se %.6f, blocks %d, cap %d)" % (worst["i"], worst["gap"], worst["zgap"], worst["L"], worst["mean"], worst["se"], worst["blocks"], worst["cap"]))
    print("   schedules with gap above 0.05: %d  %s" % (len(above), [(p["i"], round(p["gap"], 6), p["blocks"]) for p in above]))
    print("   largest gap: layout %d gap %.6f (%.2f se)" % (big["i"], big["gap"], big["zgap"]))
    print("   schedules whose own U_i - L_i > 0.05: %d" % sum(p["mean"] + z * p["se"] - p["L"] > 0.05 for p in rows))
    print("   blocks histogram %s; truncated %d" % ({b: sum(p["blocks"] == b for p in rows) for b in (2, 3, 4)}, sum(p["trunc"] for p in rows)))
    print("   harness integer mismatches total %d; max float difference %r" % (sum(p["ibad"] for p in rows), max(p["fdiff"] for p in rows)))
    print("   archived realized 1x mean %.12f" % (sum(p["realized"] for p in rows) / m))
    s = FS[fam]
    for key, val in (("L_family", Lf), ("B_family", Bf), ("B_se", sef), ("U_family", U), ("B_minus_L", Bf - Lf), ("U_minus_L", U - Lf),
                     ("largest_layout_gap", big["gap"]), ("archived_realized_1x_mean", sum(p["realized"] for p in rows) / m)):
        verdict("   %s %s vs family_summary (<=1e-12)" % (fam, key), abs(val - s[key]) <= 1e-12, "diff=%.3e" % (val - s[key]))
    for key, val in (("layouts", m), ("headroom_excluded_at_0.05", U - Lf <= 0.05), ("layouts_with_gap_above_0.05", len(above)),
                     ("truncated_layouts", sum(p["trunc"] for p in rows)), ("harness_integer_mismatches", sum(p["ibad"] for p in rows)),
                     ("harness_max_float_difference", max(p["fdiff"] for p in rows))):
        verdict("   %s %s vs family_summary (exact)" % (fam, key), val == s[key], "mine=%r stored=%r" % (val, s[key]))
allneg = sorted((p for p in per if p["gap"] < 0), key=lambda p: p["zgap"])
print()
print("ALL 128: control mean below bound in %d schedules; most negative %.4f se (%s layout %d); gap>0.05 in %d; harness integer mismatches %d" % (
    len(allneg), allneg[0]["zgap"] if allneg else float("nan"), allneg[0]["fam"] if allneg else "-", allneg[0]["i"] if allneg else -1,
    sum(p["gap"] > 0.05 for p in per), sum(p["ibad"] for p in per)))
print("ALL 128: schedules with gap below -2 se: %d; below -3 se: %d" % (sum(p["zgap"] < -2 for p in per), sum(p["zgap"] < -3 for p in per)))

# ---- cross-checks beyond roster.json: per-schedule receipts and the archive
if archive:
    print()
    def tsv(p):
        with open(p, newline="") as fh:
            return [line.rstrip("\n").split("\t") for line in fh]
    arows = tsv(archive + "/run_1x/decisions.tsv")
    hdr = arows[0]; ns = hdr.index("ns"); fl = hdr.index("margin")
    saved = {}
    for r in arows[1:]:
        saved.setdefault((int(r[0]), int(r[1])), []).append(r)
    tapes = {}
    for name in ("archive_L/run_public_v1/tapes.tsv", "run_1x/tapes.tsv"):
        t = tsv(archive + "/" + name); th = t[0]
        d = {}
        for r in t[1:]:
            d.setdefault((int(r[0]), int(r[1])), []).append((int(r[th.index("mask")]), int(r[th.index("conj")])))
        tapes[name] = d
    verdict("both archived tapes.tsv give the same 192 schedules", tapes["archive_L/run_public_v1/tapes.tsv"] == tapes["run_1x/tapes.tsv"] and len(tapes["run_1x/tapes.tsv"]) == 192)
    sched = tapes["run_1x/tapes.tsv"]
    def nblocks(s):
        used = 0
        for mask, _ in s:
            for b in range(4):
                if (mask >> (2 * b)) & 3: used |= 1 << b
        return bin(used).count("1")
    two = [(f, i) for (f, i), s in sorted(sched.items()) if nblocks(s) == 2]
    print("   schedules touching exactly two blocks among all 192: %r; fewer than two: %r" % (two, [(k) for k, s in sorted(sched.items()) if nblocks(s) < 2]))
    ib = 0; fm = 0.0; strbad = 0; sbad = []; cons = []
    for x, p in zip(lay, per):
        d = "%s/f%d_l%02d" % (rd, x["family_id"], x["layout"])
        s = json.load(open(d + "/summary.json"))
        key = (x["family_id"], x["layout"])
        want = [{"mask": m, "conj": c} for m, c in sched[key]]
        if s["schedule"] != want or s["touched_blocks"] != nblocks(sched[key]) or x["touched_blocks"] != s["touched_blocks"]: sbad.append(key)
        if not (s["L"] == x["L"] and s["passive_cap"] == x["passive_cap"] and s["truncated"] == x["truncated"] and s["n_fresh"] == 20000
                and s["split_law_regenerates_saved_tapes"] == 192 and abs(s["control_mean"] - p["mean"]) < 1e-9 and abs(s["control_se"] - p["se"]) < 1e-9
                and s["solve_seconds"] == x["solve_seconds"] and list(s["bound_normalized_by_reveal_tick"]) == ["8"] and s["bound_normalized_by_reveal_tick"]["8"] == s["L"]
                and s["family"] == x["family_id"] and s["layout"] == x["layout"]): cons.append(key)
        h = tsv(d + "/harness_control_decisions.tsv")
        if h[0] != hdr or len(h) != 9 or len(saved[key]) != 8: strbad += 1; continue
        for a, b in zip(saved[key], h[1:]):
            for c in range(len(hdr)):
                if c == ns: continue
                if a[c] != b[c]: strbad += 1
                if c < fl: ib += a[c] != b[c]
                else: fm = max(fm, abs(float(a[c]) - float(b[c])))
    verdict("per-schedule summary schedule/touched_blocks match archived tapes", not sbad, repr(sbad[:5]))
    verdict("per-schedule summary.json consistent with roster.json", not cons, repr(cons[:5]))
    verdict("harness files vs archived 1x rows, my recount: integer mismatches 0", ib == 0, "integer=%d string-cell mismatches (all non-ns columns)=%d max float diff=%r" % (ib, strbad, fm))
    # archived realized cost recomputed from archived decisions (control rows only)
    rb = 0
    for x in lay:
        rows = saved[(x["family_id"], x["layout"])]
        cost = sum(int(r[hdr.index("loss")]) + int(r[hdr.index("paid")]) for r in rows) / 80.0
        rb += abs(cost - x["archived_realized_1x_cost"]) > 1e-12
    verdict("archived_realized_1x_cost equals (loss+paid)/80 from archived 1x decisions", rb == 0, "bad=%d" % rb)
print("G3 RECOMPUTE OVERALL:", "ALL CHECKS OK" if ok else "AT LEAST ONE MISMATCH")
sys.exit(0 if ok else 1)
