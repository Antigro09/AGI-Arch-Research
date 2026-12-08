# Verifier N2, gate G6b: family statistics recomputed from the per-member output of the unmodified program.
import sys
from decimal import Decimal as Dec
path, lst = sys.argv[1], sys.argv[2]
PL = ["P1", "P2", "P3a", "P3b"]
with open(path) as f:
    hdr = f.readline().rstrip("\n").split("\t")
    rows = [dict(zip(hdr, l.rstrip("\n").split("\t"))) for l in f if l.strip()]
with open(lst) as f:
    lh = f.readline().rstrip("\n").split("\t")
    L = [dict(zip(lh, l.rstrip("\n").split("\t"))) for l in f if l.strip()]
n = len(rows)
assert n == len(L)
print("members", n, "; list rows", len(L), "; distinct schedules", len(set(r["schedule"] for r in L)), "; T", sorted(set(r["T"] for r in L)), "price", sorted(set(r["price"] for r in L)), "rel", sorted(set(r["rel"] for r in L)), "erase", sorted(set(r["erase"] for r in L)), "passive", sorted(set(r["passive"] for r in L)))
for lim in ("x1", "p125", "p150"):
    means = [sum(float(r["cost_%s_%s" % (p, lim)]) - float(r["optimum"]) for r in rows) / n for p in PL]
    hmin = [min(float(r["cost_%s_%s" % (p, lim)]) for p in PL) - float(r["optimum"]) for r in rows]
    ab = sum(1 for h in hmin if h > 0.05)
    abd = sum(1 for r in rows if min(Dec(r["cost_%s_%s" % (p, lim)]) for p in PL) - Dec(r["optimum"]) > Dec("0.05"))
    below = sum(1 for r in rows for p in PL if float(r["cost_%s_%s" % (p, lim)]) < float(r["optimum"]) - 1e-9)
    print("%-4s mean H P1 %.6f P2 %.6f P3a %.6f P3b %.6f ; smallest planner mean %.6f ; mean H_min %.6f largest %.6f smallest %.6f ; H_min>0.05 in %d (decimal %d) = share %.6f ; costs below optimum %d" % (
        lim, means[0], means[1], means[2], means[3], min(means), sum(hmin) / n, max(hmin), min(hmin), ab, abd, ab / n, below))
print("mean optimum %.6f" % (sum(float(r["optimum"]) for r in rows) / n))
# shape of the rule: pivot, counts
from collections import Counter
bad = 0
for r in L:
    it = [int(x.split(":")[0]) for x in r["schedule"].split(",")]
    conj = all(x.endswith(":1") for x in r["schedule"].split(","))
    piv = [q for q in range(4) if all((m >> q) & 1 for m in it)]
    c = Counter(it)
    twos = sorted(v for m, v in c.items() if bin(m).count("1") == 2)
    threes = sorted(v for m, v in c.items() if bin(m).count("1") == 3)
    if not (conj and len(piv) >= 1 and twos == [2, 2, 2] and threes == [1, 1, 1] and len(it) == 9):
        bad += 1
print("members not matching the stated rule (pivot bit in every target; three two-bit conjunctions twice, three three-bit once; T=9; all conjunctions):", bad)
