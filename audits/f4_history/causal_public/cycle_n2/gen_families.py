#!/usr/bin/env python3
"""N2: regenerate one of the falsifier's seven search families as a whole.

usage: python3 -B -I gen_families.py FAMILY SEED NEW_OUTPUT_TSV
FAMILY: A8 | B9 | B10 | R | C9 | C10 | R2

The generation code between the two marker comments is copied unchanged from
audits/f4_history/causal_public/falsifier_n1/search.py (only the argument line differs),
so the lists are the falsifier's families, not a selection from them. Same row format
as cycle_n1/shortlist.tsv; optimum and never are written as -1 (not known here).
"""
import itertools
import os
import random
import sys

# ---- copied from falsifier_n1/search.py ----
family, seed, outp = sys.argv[1:4]
rng = random.Random(int(seed))
PAR2, PAR3 = [3, 5, 6, 9, 10, 12], [7, 11, 13, 14]
CONJ = [15, 7, 11, 13, 14, 5, 6, 9, 10, 3, 12]


def charge(mask, conj):
    subs = [(mask >> (2 * b)) & 3 for b in range(2)]
    if not conj:
        return 24 + 32 + 30 * sum(1 for s in subs if s) + 12 + 32
    if bin(mask).count("1") != 2:
        m = sum(3 if s == 3 else 1 for s in subs if s)
        return 24 + 32 * m + 30 * m + 12 + 32
    same = 3 in subs
    return 24 + 96 + 30 * (2 + (1 if same else 2)) + 12 + 32


def tok(mask, conj):
    return "%d:%d" % (mask, conj)


rows = []


def add(T, sched, price, rel, erase):
    assert len(sched) == T
    rows.append((T, price, rel, erase, ",".join(sched)))


if family == "B9":
    for trap in PAR2 + PAR3:
        for S in itertools.combinations(CONJ, 8):
            if sum(charge(m, 1) for m in S) + charge(trap, 0) <= 2600:
                continue
            orders = [sorted(S, key=lambda m: -charge(m, 1)), sorted(S, key=lambda m: charge(m, 1))]
            for _ in range(2):
                o = list(S)
                rng.shuffle(o)
                orders.append(o)
            for o in orders:
                for price in (2.5, 2.625, 2.75, 2.875, 3.0, 3.125, 3.25, 3.375, 3.5):
                    add(9, [tok(trap, 0)] + [tok(m, 1) for m in o], price, 0.99, 0.0)
elif family == "B10":
    for trap in PAR2 + PAR3:
        for S in itertools.combinations(CONJ, 8):
            if sum(charge(m, 1) for m in S) + 160 <= 2600:
                continue
            o = list(S)
            rng.shuffle(o)
            for price in (2.0, 2.5, 3.0, 3.5):
                for erase in (0.0, 0.15):
                    add(10, [tok(trap, 0), "15:0"] + [tok(m, 1) for m in o], price, 0.99, erase)
        for S in rng.sample(list(itertools.combinations(CONJ, 9)), 30):
            o = list(S)
            rng.shuffle(o)
            for price in (2.0, 2.5, 3.0, 3.5):
                add(10, [tok(trap, 0)] + [tok(m, 1) for m in o], price, 0.99, 0.0)
elif family == "A8":
    for trap in PAR2 + PAR3:
        for k in range(0, 6):
            nb = 7 - k
            combos = list(itertools.combinations(CONJ, nb))
            for S in rng.sample(combos, min(12, len(combos))):
                o = list(S)
                rng.shuffle(o)
                for price in (2.0, 2.5, 3.0):
                    for rel in (0.95, 0.99):
                        for erase in (0.0, 0.05, 0.15):
                            add(8, [tok(trap, 0)] + ["15:0"] * k + [tok(m, 1) for m in o], price, rel, erase)
elif family == "R":
    kinds = [(m, 0) for m in range(1, 16)] + [(m, 1) for m in CONJ]
    for _ in range(8000):
        T = rng.choice((8, 8, 9, 10, 12, 16))
        nd = rng.randint(5, min(T, 16))
        base = rng.sample(kinds, nd)
        sched = base + [rng.choice(base) for _ in range(T - nd)]
        rng.shuffle(sched)
        add(T, [tok(m, c) for m, c in sched], rng.choice((1.0, 1.5, 2.0, 2.5, 3.0)), rng.choice((0.9, 0.95, 0.99)), rng.choice((0.0, 0.05, 0.15)))
elif family == "C9":      # added after B9/B10 fell short at the edge of their price grid: wider prices (above the shortlist's 3.0)
    for trap in PAR2 + PAR3:
        for S in itertools.combinations(CONJ, 8):
            if sum(charge(m, 1) for m in S) + charge(trap, 0) <= 2600:
                continue
            orders = [sorted(S, key=lambda m: -charge(m, 1)), sorted(S, key=lambda m: charge(m, 1))]
            o = list(S)
            rng.shuffle(o)
            orders.append(o)
            for o in orders:
                for price in (3.5, 3.75, 4.0, 4.25, 4.5, 5.0, 5.5, 6.0):
                    for erase in (0.0, 0.15):
                        add(9, [tok(trap, 0)] + [tok(m, 1) for m in o], price, 0.99, erase)
elif family == "C10":     # two leading parity ticks, then eight ballast conjunctions; wide prices
    lead = [15] + PAR2 + PAR3
    heavy = [S for S in itertools.combinations(CONJ, 8) if sum(charge(m, 1) for m in S) > 2556 - 1]
    for trap in PAR2 + PAR3:
        for x1 in lead:
            for S in rng.sample(heavy, min(6, len(heavy))) + rng.sample(list(itertools.combinations(CONJ, 8)), 6):
                o = list(S)
                rng.shuffle(o)
                for price in (2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 6.0):
                    for erase in (0.0, 0.15):
                        add(10, [tok(trap, 0), tok(x1, 0)] + [tok(m, 1) for m in o], price, 0.99, erase)
elif family == "R2":      # random: 1-4 leading parity ticks, then 8-11 distinct conjunctions, T 9..14, wide prices
    for _ in range(40000):
        m = rng.randint(1, 4)
        nb = rng.randint(8, 11)
        lead = [tok(rng.choice(range(1, 16)), 0) for _ in range(m)]
        if rng.random() < 0.5:
            lead = [lead[0]] + ["15:0"] * (m - 1)
        bal = rng.sample(CONJ, nb)
        add(m + nb, lead + [tok(x, 1) for x in bal], rng.choice((2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 6.0)), rng.choice((0.95, 0.99)), rng.choice((0.0, 0.05, 0.15)))
else:
    sys.exit("unknown family")

# ---- end of copied code ----

if os.path.exists(outp):
    sys.exit("output already exists")
tag = "%s_s%s" % (family, seed)
with open(outp, "w") as f:
    f.write("scan\tT\tattempts\tprice\trel\terase\tpassive\tp0\tp1\tp2\tp3\tschedule\toptimum\tnever\tbest_rule\theadroom\n")
    for i, (T, price, rel, erase, sched) in enumerate(rows):
        f.write("%s_%d\t%d\t4\t%r\t%r\t%r\t0\t0.25\t0.25\t0.25\t0.25\t%s\t-1\t-1\t0\t0\n" % (tag, i, T, price, rel, erase, sched))
print("%s seed %s: %d environments" % (family, seed, len(rows)))
