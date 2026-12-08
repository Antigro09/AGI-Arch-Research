#!/usr/bin/env python3
"""Falsifier N0: every schedule that cycles one, two or three distinct targets drawn
from the M target vocabulary restricted to two blocks (parity of 2, 3 or 4 of the bits
a,b,c,d; conjunction of exactly 2), crossed with the in-grid factors of N0
(price 1|2, reliability .85|.95, correlated|uniform prior, erasure .15, four attempts,
horizon eight). Only the schedule leaves the N0 grid. Cycle length three is the M
persistent family's construction (targets repeated by t mod 3).
usage: n0_mclass_envs.py PASSIVE(0|1) [only schedules listed in FILE] > envs
"""
import itertools, sys
passive = int(sys.argv[1])
PAR = ["%d:0" % m for m in range(1, 16) if bin(m).count("1") >= 2]
CON = ["%d:1" % m for m in range(1, 16) if bin(m).count("1") == 2]
V = PAR + CON
scheds = [list(c) for L in (1, 2, 3) for c in itertools.permutations(V, L)]
if len(sys.argv) > 2:
    keep = set(l.strip() for l in open(sys.argv[2]) if l.strip())
    scheds = [s for s in scheds if ",".join(s) in keep]
CORR, UNI = ".56 .04 .04 .36", ".25 .25 .25 .25"
for s in scheds:
    for price in (1.0, 2.0):
        for rel in (.85, .95):
            for corr in (1, 0):
                print("cyc[%s]|price%d|rel%d|%s|%s %r %r 0.15 %d %s %s" % (",".join(s), price, round(rel * 100), "passive" if passive else "nopassive",
                      "corr" if corr else "uniform", price, rel, passive, CORR if corr else UNI, ",".join(s)))
