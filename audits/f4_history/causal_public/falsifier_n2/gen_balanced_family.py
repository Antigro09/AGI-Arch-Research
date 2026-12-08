#!/usr/bin/env python3
"""Falsifier N2, attack on C3(b): a second, narrower rule-defined family, written out whole.

usage: python3 -B -I gen_balanced_family.py NEW_OUT_TSV TAG SHAPE PRICE REL ERASE N SEED

Rule ("balanced pivot family", SHAPE = R.K): choose a pivot bit (4 ways) and K of the three
three-bit conjunctions that contain it (C(3,K) ways). The schedule is an ordering of the
multiset: each of the three two-bit conjunctions containing the pivot R times, each chosen
three-bit conjunction once. T = 3R + K. Uniform prior, four attempts, no passive stream, the
given price, reliability and erasure.
N = 0 writes every member: all pivots, all choices, all distinct orderings.
N > 0 writes N members drawn uniformly (pivot, choice, shuffle) from random.Random(SEED).
Row format of cycle_n1/shortlist.tsv; accepted unchanged by cycle_n2/n2_portfolio.cpp `list`.
"""
import itertools
import os
import random
import sys

outp, tag, shape, price, rel, erase, n, seed = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4]), float(sys.argv[5]), float(sys.argv[6]), int(sys.argv[7]), int(sys.argv[8])
if os.path.exists(outp):
    sys.exit("output exists")
R, K = (int(x) for x in shape.split("."))
T = 3 * R + K
assert 1 <= R and 0 <= K <= 3 and T <= 16


def parts(pivot):
    twos = [m for m in range(1, 16) if (m >> pivot) & 1 and bin(m).count("1") == 2]
    threes = [m for m in range(1, 16) if (m >> pivot) & 1 and bin(m).count("1") == 3]
    return twos, threes


def orderings(counts):
    """all distinct orderings of a multiset given as {item: count}"""
    items = sorted(counts)
    total = sum(counts.values())
    cur = []

    def rec():
        if len(cur) == total:
            yield tuple(cur)
            return
        for it in items:
            if counts[it]:
                counts[it] -= 1
                cur.append(it)
                yield from rec()
                cur.pop()
                counts[it] += 1
    yield from rec()


def members():
    if n == 0:
        for pivot in range(4):
            twos, threes = parts(pivot)
            for ch in itertools.combinations(threes, K):
                counts = {m: R for m in twos}
                counts.update({m: 1 for m in ch})
                yield from orderings(counts)
    else:
        rng = random.Random(seed)
        for _ in range(n):
            twos, threes = parts(rng.randrange(4))
            sched = twos * R + rng.sample(threes, K)
            rng.shuffle(sched)
            yield tuple(sched)


with open(outp, "x") as f:
    f.write("scan\tT\tattempts\tprice\trel\terase\tpassive\tp0\tp1\tp2\tp3\tschedule\toptimum\tnever\tbest_rule\theadroom\n")
    for i, sched in enumerate(members()):
        f.write("%s_%d\t%d\t4\t%r\t%r\t%r\t0\t0.25\t0.25\t0.25\t0.25\t%s\t-1\t-1\t0\t0\n" % (tag, i, T, price, rel, erase, ",".join("%d:1" % m for m in sched)))
