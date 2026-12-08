#!/usr/bin/env python3
"""Falsifier N2, attack on C3(b): a rule-defined family, written out whole (not its hits).

usage: python3 -B -I gen_pivot_family.py NEW_OUT_TSV TAG T PRICE REL ERASE N SEED

Rule ("pivot family"): draw one of the four bits as the pivot, uniformly. The six
conjunctions of two or three bits that contain the pivot each appear once; the remaining
T - 6 ticks are drawn uniformly, with replacement, from the same six; the T ticks are then
shuffled. Uniform prior, four attempts, no passive stream, the given price, reliability
and erasure. N environments from random.Random(SEED). Same row format as
cycle_n1/shortlist.tsv (optimum and never written as -1), accepted unchanged by
cycle_n2/n2_portfolio.cpp in `list` mode.
"""
import os
import random
import sys

outp, tag, T, price, rel, erase, n, seed = sys.argv[1], sys.argv[2], int(sys.argv[3]), float(sys.argv[4]), float(sys.argv[5]), float(sys.argv[6]), int(sys.argv[7]), int(sys.argv[8])
if os.path.exists(outp):
    sys.exit("output exists")
assert 6 <= T <= 16
rng = random.Random(seed)
with open(outp, "x") as f:
    f.write("scan\tT\tattempts\tprice\trel\terase\tpassive\tp0\tp1\tp2\tp3\tschedule\toptimum\tnever\tbest_rule\theadroom\n")
    for i in range(n):
        pivot = rng.randrange(4)
        six = [m for m in range(1, 16) if (m >> pivot) & 1 and bin(m).count("1") in (2, 3)]
        assert len(six) == 6
        sched = six + [rng.choice(six) for _ in range(T - 6)]
        rng.shuffle(sched)
        f.write("%s_%d\t%d\t4\t%r\t%r\t%r\t0\t0.25\t0.25\t0.25\t0.25\t%s\t-1\t-1\t0\t0\n" % (tag, i, T, price, rel, erase, ",".join("%d:1" % m for m in sched)))
