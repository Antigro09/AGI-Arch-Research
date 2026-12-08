#!/usr/bin/env python3
"""Independent G2 check (verifier-authored). Reads only; prints findings.
usage: g2_check.py STORED_CASE_DIR RERUN_CASE_DIR ARCHIVE_DIR"""
import csv, json, math, sys
from fractions import Fraction
from statistics import NormalDist

stored, rerun, archive = sys.argv[1:4]
ok = True
def verdict(name, cond, detail=""):
    global ok
    ok = ok and bool(cond)
    print("%-62s %s %s" % (name, "OK" if cond else "MISMATCH", detail))

# ---- 1. summary.json: every field except solve_seconds
a = json.load(open(stored + "/summary.json"))
b = json.load(open(rerun + "/summary.json"))
verdict("summary key sets equal", list(a.keys()) == list(b.keys()), "(%d keys, same order)" % len(a))
diff = [k for k in a if k != "solve_seconds" and a[k] != b.get(k)]
verdict("summary fields equal except solve_seconds", not diff, "differing=%r" % diff)
print("   solve_seconds stored=%r rerun=%r" % (a["solve_seconds"], b["solve_seconds"]))
la = open(stored + "/summary.json").read().split("\n")
lb = open(rerun + "/summary.json").read().split("\n")
textdiff = [i for i in range(max(len(la), len(lb))) if (la[i] if i < len(la) else None) != (lb[i] if i < len(lb) else None)]
verdict("summary text differs only on the solve_seconds line", len(la) == len(lb) and all('"solve_seconds"' in la[i] for i in textdiff),
        "differing lines=%r" % [i + 1 for i in textdiff])

# ---- 2. episodes.tsv byte identity
ea = open(stored + "/episodes.tsv", "rb").read()
eb = open(rerun + "/episodes.tsv", "rb").read()
verdict("episodes.tsv byte-identical", ea == eb, "(%d bytes)" % len(ea))

# ---- 3. harness decisions identical except ns
def tsv(p):
    with open(p, newline="") as fh:
        return [line.rstrip("\n").split("\t") for line in fh]
ha, hb = tsv(stored + "/harness_control_decisions.tsv"), tsv(rerun + "/harness_control_decisions.tsv")
ns = ha[0].index("ns")
verdict("harness header equal, 9 lines each", ha[0] == hb[0] and len(ha) == 9 and len(hb) == 9)
bad = [(r, ha[0][c], ha[r][c], hb[r][c]) for r in range(len(ha)) for c in range(len(ha[0])) if c != ns and ha[r][c] != hb[r][c]]
verdict("harness stored vs rerun: all cells equal except ns (string compare)", not bad and all(len(x) == len(ha[0]) for x in ha + hb), "bad=%r" % bad[:5])
print("   ns column stored=%r rerun=%r" % ([r[ns] for r in ha[1:]], [r[ns] for r in hb[1:]]))
# byte identity after blanking the ns field
def blank(rows): return "\n".join("\t".join("" if c == ns else v for c, v in enumerate(r)) for r in rows)
verdict("harness byte-identical once the ns field is blanked", blank(ha) == blank(hb))

# ---- 4. independent statistics from the stored episodes.tsv (exact integer sums)
rows = tsv(stored + "/episodes.tsv")
verdict("episodes header", rows[0] == ["k", "control_loss", "control_spent", "policy_loss", "policy_spent"], repr(rows[0]))
data = rows[1:]
n = len(data)
verdict("episode count 200000, k = 0..n-1 in order", n == 200000 and all(int(r[0]) == i for i, r in enumerate(data)))
c = [int(r[1]) + int(r[2]) for r in data]      # raw control cost
p = [int(r[3]) + int(r[4]) for r in data]      # raw policy cost
d = [x - y for x, y in zip(c, p)]
def stats(v):
    s1, s2 = sum(v), sum(x * x for x in v)
    mean = Fraction(s1, n) / 80
    var = (Fraction(s2) - Fraction(s1 * s1, n)) / (n - 1) / 6400   # unbiased sample variance of v/80
    return float(mean), math.sqrt(float(var / n)), mean
cm, cse, cmx = stats(c); pm, pse, pmx = stats(p); dm, dse, dmx = stats(d)
z = NormalDist().inv_cdf(0.975)
print("   z = Phi^-1(0.975) = %.15f (binary uses 1.959963984540054; |diff| = %.2e)" % (z, abs(z - 1.959963984540054)))
L = a["bound_normalized_by_reveal_tick"]["8"]
U = cm + z * cse
print("   control mean          %.12f  exact %s" % (cm, cmx))
print("   control se            %.12f" % cse)
print("   policy mean           %.12f  exact %s" % (pm, pmx))
print("   policy se             %.12f" % pse)
print("   paired diff (c-p)     %.12f  se %.12f  exact %s" % (dm, dse, dmx))
print("   paired diff 97.5%% lower/upper  %.12f / %.12f" % (dm - z * dse, dm + z * dse))
print("   U (one-sided 97.5%%)   %.12f" % U)
print("   L = bound[8]          %.12f" % L)
print("   U - L                 %.12f" % (U - L))
print("   B - L                 %.12f" % (cm - L))
print("   control paid attempts %.6f   policy paid attempts %.6f" % (sum(int(r[2]) for r in data) / 2 / n, sum(int(r[4]) for r in data) / 2 / n))
tol = 1e-12
for key, val in (("control_mean", cm), ("control_se", cse), ("policy_mean", pm), ("policy_se", pse),
                 ("control_minus_policy_mean", dm), ("control_minus_policy_se", dse),
                 ("control_upper975", U), ("U_minus_L", U - L), ("B_minus_L", cm - L), ("policy_minus_L", pm - L),
                 ("control_lower975", cm - z * cse),
                 ("control_minus_policy_lower975", dm - z * dse), ("control_minus_policy_upper975", dm + z * dse),
                 ("control_mean_paid_attempts", sum(int(r[2]) for r in data) / 2 / n),
                 ("policy_mean_paid_attempts", sum(int(r[4]) for r in data) / 2 / n)):
    verdict("recomputed %s vs stored summary (|diff|<=1e-12)" % key, abs(val - a[key]) <= tol, "diff=%.3e" % (val - a[key]))
verdict("stored L equals bound_normalized_by_reveal_tick['8']", a["L"] == L)
verdict("mean identity: control - policy = paired diff (exact)", cmx - pmx == dmx)
verdict("declared case rule U - L <= 0.05", U - L <= 0.05, "U-L=%.6f" % (U - L))

# ---- 5. reveal-tick bounds
bn = a["bound_normalized_by_reveal_tick"]; br = a["bound_raw_by_reveal_tick"]
seq = [bn[str(r)] for r in range(1, 9)]
verdict("all eight reveal ticks reported", sorted(bn) == [str(r) for r in range(1, 9)])
verdict("reveal-tick bounds nondecreasing", all(seq[i] <= seq[i + 1] for i in range(7)), " ".join("%.6f" % x for x in seq))
verdict("normalized = raw/80 for each tick (<=1e-15)", all(abs(bn[k] - br[k] / 80) <= 1e-15 for k in bn))
ft = json.load(open(archive + "/run_first_tick_bound/summary.json"))
ent = [x for x in ft["layouts"] if x["family"] == "persistent" and x["layout"] == 4]
print("   archived first-tick entry:", json.dumps(ent))
verdict("exactly one archived persistent layout 4 entry", len(ent) == 1)
arch = ent[0]["normalized_expected_episode_cost_lower_bound"]
frac = Fraction(arch["fraction"]) if isinstance(arch, dict) else None
verdict("archived fraction is 4760037/80000000", frac == Fraction(4760037, 80000000), "archived=%r" % (arch,))
verdict("bound[1] equals 4760037/80000000 to 1e-12", abs(seq[0] - 4760037 / 80000000) <= 1e-12, "diff=%.3e" % (seq[0] - 4760037 / 80000000))
verdict("archived first target mask/conj match schedule[0]", ent[0]["first_target_mask"] == a["schedule"][0]["mask"] and int(bool(ent[0]["first_target_conjunction"])) == a["schedule"][0]["conj"])
zs = (pm - L) / pse
verdict("simulated policy mean within 3 SE of L", abs(zs) <= 3, "(policy-L)/se = %.4f" % zs)

# ---- 6. harness vs archived 1x rows for family 0 layout 4
arows = tsv(archive + "/run_1x/decisions.tsv")
verdict("archived header equals harness header", arows[0] == ha[0])
sel = [r for r in arows[1:] if r[0] == "0" and r[1] == "4"]
print("   archived family0 layout4 rows: %d, cache values %r" % (len(sel), sorted(set(r[2] for r in sel))))
verdict("8 archived rows, t=0..7, cache=0", len(sel) == 8 and [r[3] for r in sel] == [str(t) for t in range(8)] and all(r[2] == "0" for r in sel))
for name, h in (("stored", ha), ("rerun", hb)):
    bad = [(i, ha[0][c], sel[i][c], h[i + 1][c]) for i in range(8) for c in range(len(ha[0])) if c != ns and sel[i][c] != h[i + 1][c]]
    verdict("%s harness vs archived 1x rows: all cells equal except ns (string compare)" % name, not bad, "mismatches=%d %r" % (len(bad), bad[:6]))
    fl = ha[0].index("margin")
    ibad = sum(sel[i][c] != h[i + 1][c] for i in range(8) for c in range(fl) if c != ns)
    fmax = max(abs(float(sel[i][c]) - float(h[i + 1][c])) for i in range(8) for c in range(fl, len(ha[0])) if c != ns)
    print("   %s: integer-column mismatches %d, max float-column |difference| %r" % (name, ibad, fmax))
print("G2 OVERALL:", "ALL CHECKS OK" if ok else "AT LEAST ONE MISMATCH")
sys.exit(0 if ok else 1)
