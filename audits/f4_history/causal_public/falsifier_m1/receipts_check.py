#!/usr/bin/env python3
"""Falsifier M1, attack 5: receipts in roster.json.
Lists every schedule whose control mean is below its bound L, the gap in standard
errors, checks the family aggregation, and checks the fresh-seed formula for
collisions (with each other, across layouts/families, and with the original seeds).
usage: receipts_check.py ROSTER_JSON FAMILY_SUMMARY_JSON
"""
import json, math, sys
roster = json.load(open(sys.argv[1]))
fam = json.load(open(sys.argv[2]))
rows = roster["layouts"]
n = roster["n_fresh_per_layout"]
print("layouts", len(rows), "n_fresh", n)
neg = []
for r in rows:
    z = r["B_minus_L"] / r["control_se"]
    r["z"] = z
    if r["B_minus_L"] < 0:
        neg.append(r)
print("schedules with control mean below L:", len(neg))
for r in sorted(neg, key=lambda r: r["z"]):
    print("  %s l%02d blocks %d trunc %s L %.6f B %.6f se %.6f gap %.6f z %.2f" % (
        r["family"], r["layout"], r["touched_blocks"], r["truncated"], r["L"], r["control_mean"],
        r["control_se"], r["B_minus_L"], r["z"]))
print("ten smallest z overall:")
for r in sorted(rows, key=lambda r: r["z"])[:10]:
    print("  %s l%02d blocks %d trunc %s L %.6f B %.6f se %.6f gap %.6f z %.2f archived1x %.4f" % (
        r["family"], r["layout"], r["touched_blocks"], r["truncated"], r["L"], r["control_mean"],
        r["control_se"], r["B_minus_L"], r["z"], r["archived_realized_1x_cost"]))
print("largest gaps:")
for r in sorted(rows, key=lambda r: -r["B_minus_L"])[:8]:
    print("  %s l%02d blocks %d trunc %s L %.6f B %.6f se %.6f gap %.6f lower975 %.6f" % (
        r["family"], r["layout"], r["touched_blocks"], r["truncated"], r["L"], r["control_mean"],
        r["control_se"], r["B_minus_L"], r["B_minus_L"] - 1.959963984540054 * r["control_se"]))
for name in ("persistent", "transfer"):
    rs = [r for r in rows if r["family"] == name]
    L = sum(r["L"] for r in rs) / len(rs)
    B = sum(r["control_mean"] for r in rs) / len(rs)
    se = math.sqrt(sum(r["control_se"] ** 2 for r in rs)) / len(rs)
    gaps = [r["B_minus_L"] for r in rs]
    m = sum(gaps) / len(gaps)
    sd = math.sqrt(sum((g - m) ** 2 for g in gaps) / (len(gaps) - 1))
    print(name, "L %.6f B %.6f se_within %.6f U-L %.6f (file %.6f)" % (L, B, se, B + 1.959963984540054 * se - L, fam[name]["U_minus_L"]))
    print("   between-schedule sd of gap %.6f; se of mean gap treating schedules as a sample %.6f; t-upper(63 df, .975) %.6f" % (
        sd, sd / math.sqrt(len(gaps)), m + 1.9983 * sd / math.sqrt(len(gaps))))
    print("   gap by touched blocks:", {k: (sum(1 for r in rs if r["touched_blocks"] == k), round(sum(r["B_minus_L"] for r in rs if r["touched_blocks"] == k) / max(1, sum(1 for r in rs if r["touched_blocks"] == k)), 6)) for k in (2, 3, 4)})
    print("   min gap %.6f max gap %.6f; count gap>0.05: %d; count lower975>0.05: %d" % (
        min(gaps), max(gaps), sum(g > 0.05 for g in gaps),
        sum(r["B_minus_L"] - 1.959963984540054 * r["control_se"] > 0.05 for r in rs)))
    print("   archived realized 1x mean %.6f vs fresh B %.6f" % (sum(r["archived_realized_1x_cost"] for r in rs) / len(rs), B))
    # realized 1x minus fresh expectation: one tape per layout
    d = [r["archived_realized_1x_cost"] - r["control_mean"] for r in rs]
    md = sum(d) / len(d); sdd = math.sqrt(sum((x - md) ** 2 for x in d) / (len(d) - 1))
    print("   archived-minus-fresh mean %.6f se %.6f z %.2f" % (md, sdd / math.sqrt(len(d)), md / (sdd / math.sqrt(len(d)))))
# seeds
def fresh(f, i, k): return 4000000000000 + 10000000 * (64 * f + i) + k
def orig(f, i): return 91000000 + 10000 * f + i
ranges = {}
for f in (0, 1, 2):
    for i in range(64):
        ranges[(f, i)] = (fresh(f, i, 0), fresh(f, i, 200000 - 1))
ks = sorted(ranges.values())
overlap = any(ks[j][1] >= ks[j + 1][0] for j in range(len(ks) - 1))
print("fresh seed ranges (k < 200000) overlap between (family, layout):", overlap)
print("spacing between consecutive bases 10,000,000 vs max k used 200,000 (case) / 20,000 (roster)")
origs = [orig(f, i) for f in (0, 1, 2) for i in range(64)]
print("original seeds range", min(origs), max(origs), "fresh min", ks[0][0], "-> disjoint:", max(origs) < ks[0][0])
print("case_p4 fresh seeds k<200000 and roster f0_l04 seeds k<20000 share the same prefix:", fresh(0, 4, 0), "(roster f0 l04 tapes are the first 20000 case tapes)")
