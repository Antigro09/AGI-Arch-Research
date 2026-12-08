#!/usr/bin/env python3
"""Environment lists for n0_probe (format documented in build_n0_probe.py).
usage: n0_envs.py KIND > file     KIND = grid80 | ...
"""
import sys, random, itertools
P_ac, P_bd, P_abc, P_all = "5:0", "10:0", "7:0", "15:0"
C_bd, C_ac, C_ab, C_cd = "10:1", "5:1", "3:1", "12:1"
SCHED = [("L_persistent_4", [P_ac, C_bd, P_abc]), ("parity4_repeated", [P_all]), ("parity3_repeated", [P_abc]),
         ("mixed_4", [P_all, C_ac, P_bd, C_bd]), ("eight_distinct", [P_ac, P_bd, P_abc, P_all, C_ac, C_bd, C_ab, C_cd])]
CORR, UNI = ".56 .04 .04 .36", ".25 .25 .25 .25"
def line(name, price, rel, erase, passive, prior, targets):
    return "%s %r %r %r %d %s %s" % (name, price, rel, erase, passive, prior, ",".join(targets))
def grid80():
    out = []
    for price in (1.0, 2.0):
        for rel in (.85, .95):
            for passive in (1, 0):
                for corr in (1, 0):
                    for n, s in SCHED:
                        name = "%s|price%d|rel%d|%s|%s" % (n, price, round(rel * 100), "passive" if passive else "nopassive", "corr" if corr else "uniform")
                        out.append(line(name, price, rel, .15, passive, CORR if corr else UNI, s))
    return out
ALL_TARGETS = ["%d:0" % m for m in range(1, 16)] + ["%d:1" % m for m in range(1, 16) if bin(m).count("1") >= 2]
def random_schedules(seed, count, passive, distinct_len):
    rng = random.Random(seed); out = []
    for k in range(count):
        L = rng.choice(distinct_len)
        base = [rng.choice(ALL_TARGETS) for _ in range(L)]
        for price in (1.0, 2.0):
            for rel in (.85, .95):
                for corr in (1, 0):
                    name = "rand%d_%05d|price%d|rel%d|%s|%s" % (seed, k, price, round(rel * 100), "passive" if passive else "nopassive", "corr" if corr else "uniform")
                    out.append(line(name, price, rel, .15, passive, CORR if corr else UNI, base))
    return out
def excursions(passive):
    """one factor moved outside the grid at a time, all five schedules, both priors"""
    out = []
    base = dict(price=2.0, rel=.85, erase=.15)
    moves = [("price", v) for v in (0.25, 0.5, 3.0, 4.0, 5.0, 6.0, 8.0)] + [("rel", v) for v in (.65, .75, .9, .99, 1.0)] + [("erase", v) for v in (0.0, .05, .3, .5)]
    for rel0 in (.85, .95):
        for key, v in moves:
            if key == "rel" and rel0 == .95: continue
            p = dict(base); p["rel"] = rel0; p[key] = v
            for corr in (1, 0):
                for n, s in SCHED:
                    name = "%s|price%g|rel%g|erase%g|%s|%s" % (n, p["price"], p["rel"], p["erase"], "passive" if passive else "nopassive", "corr" if corr else "uniform")
                    out.append(line(name, p["price"], p["rel"], p["erase"], passive, CORR if corr else UNI, s))
    return out
def grid_sched_only(passive):
    out = []
    for price in (1.0, 2.0):
        for rel in (.85, .95):
            for corr in (1, 0):
                for n, s in SCHED:
                    name = "%s|price%d|rel%d|%s|%s" % (n, price, round(rel * 100), "passive" if passive else "nopassive", "corr" if corr else "uniform")
                    out.append(line(name, price, rel, .15, passive, CORR if corr else UNI, s))
    return out
if __name__ == "__main__":
    kind = sys.argv[1]
    if kind == "grid80": rows = grid80()
    elif kind == "grid_nopassive": rows = grid_sched_only(0)
    elif kind == "grid_passive": rows = grid_sched_only(1)
    elif kind == "random_nopassive": rows = random_schedules(int(sys.argv[2]), int(sys.argv[3]), 0, [1, 2, 3, 4, 8])
    elif kind == "excursions_nopassive": rows = excursions(0)
    elif kind == "excursions_passive": rows = excursions(1)
    else: sys.exit(__doc__)
    print("\n".join(rows))
