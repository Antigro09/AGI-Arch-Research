#!/usr/bin/env python3
"""Falsifier N2, attack on C3(a): search the N2 environment class for an environment where
all four portfolio planners are far above the optimum at the archived allowance.

usage: python3 -B -I search_n2.py N2_PORTFOLIO_BINARY SCRATCH_DIR NEW_OUT_PREFIX PMAX SEED GENERATIONS THREADS

The evaluator is the unmodified cycle_n2/n2_portfolio.cpp binary in `list` mode; fitness is
H_min at the declared limit (smallest cost over P1, P2, P3a, P3b minus the optimum column).
Class searched: two two-bit blocks, uniform prior, four attempts, no passive stream,
T in 8..16, price in 1.0..PMAX in steps of 0.25, reliability in {.9,.95,.99},
erasure in {0,.05,.15}, any schedule of parities and conjunctions.
This is a guided search (seeds built from the 28 open environments' structure plus random
schedules, then mutation and selection), so its hits are post-selected by construction.
Writes NEW_OUT_PREFIX.json (log, top rows) and NEW_OUT_PREFIX_top.tsv (a list file the
unmodified binary accepts).
"""
import json
import os
import random
import subprocess
import sys

binary, scratch, outprefix, pmax, seed, gens, threads = sys.argv[1], sys.argv[2], sys.argv[3], float(sys.argv[4]), int(sys.argv[5]), int(sys.argv[6]), sys.argv[7]
rng = random.Random(seed)
os.makedirs(scratch, exist_ok=True)
for suffix in (".json", "_top.tsv"):
    if os.path.exists(outprefix + suffix):
        sys.exit("output exists")
PRICES = [1.0 + 0.25 * i for i in range(int(round((pmax - 1.0) / 0.25)) + 1)]
RELS, ERASES = (0.9, 0.95, 0.99), (0.0, 0.05, 0.15)
CONJ = [(m, 1) for m in (3, 5, 6, 9, 10, 12, 7, 11, 13, 14, 15)]
ALL = [(m, c) for m in range(1, 16) for c in (0, 1)]
HDR = "scan\tT\tattempts\tprice\trel\terase\tpassive\tp0\tp1\tp2\tp3\tschedule\toptimum\tnever\tbest_rule\theadroom\n"


def rand_target():
    return rng.choice(CONJ) if rng.random() < 0.75 else rng.choice(ALL)


def seeds():
    out = []
    for _ in range(5000):          # conjunctions sharing one bit, with repeats
        pivot = rng.randrange(4)
        pool = [(m, 1) for m in range(1, 16) if (m >> pivot) & 1 and bin(m).count("1") >= 2]
        T = rng.randint(8, 16)
        sched = [rng.choice(pool) for _ in range(T)]
        if rng.random() < 0.3:
            sched[0] = rng.choice(ALL)
        out.append((T, rng.choice(PRICES), rng.choice(RELS), rng.choice(ERASES), tuple(sched)))
    for _ in range(3000):          # conjunction-heavy, any bits
        T = rng.randint(8, 16)
        out.append((T, rng.choice(PRICES), rng.choice(RELS), rng.choice(ERASES), tuple(rand_target() for _ in range(T))))
    for _ in range(2000):          # anything
        T = rng.randint(8, 16)
        out.append((T, rng.choice(PRICES), rng.choice(RELS), rng.choice(ERASES), tuple(rng.choice(ALL) for _ in range(T))))
    return out


def mutate(c):
    T, price, rel, erase, sched = c
    sched = list(sched)
    for _ in range(1 if rng.random() < 0.7 else 2):
        k = rng.random()
        if k < 0.30:
            sched[rng.randrange(T)] = rand_target()
        elif k < 0.40:
            i, j = rng.randrange(T), rng.randrange(T)
            sched[i], sched[j] = sched[j], sched[i]
        elif k < 0.50 and T < 16:
            sched.insert(rng.randrange(T + 1), rng.choice(sched) if rng.random() < 0.6 else rand_target())
            T += 1
        elif k < 0.60 and T > 8:
            del sched[rng.randrange(T)]
            T -= 1
        elif k < 0.70:
            sched[rng.randrange(T)] = rng.choice(sched)
        elif k < 0.88:
            i = PRICES.index(price) + rng.choice((-2, -1, 1, 2))
            price = PRICES[max(0, min(len(PRICES) - 1, i))]
        elif k < 0.94:
            rel = rng.choice(RELS)
        else:
            erase = rng.choice(ERASES)
    return (T, price, rel, erase, tuple(sched))


def sched_str(s):
    return ",".join("%d:%d" % x for x in s)


evaluated = {}
counter = [0]


def evaluate(cands, tag):
    cands = [c for c in dict.fromkeys(cands) if c not in evaluated]
    if not cands:
        return
    lst, out = os.path.join(scratch, tag + ".tsv"), os.path.join(scratch, tag + "_out.tsv")
    with open(lst, "w") as f:
        f.write(HDR)
        for i, (T, price, rel, erase, s) in enumerate(cands):
            f.write("x%d\t%d\t4\t%r\t%r\t%r\t0\t0.25\t0.25\t0.25\t0.25\t%s\t-1\t-1\t0\t0\n" % (i, T, price, rel, erase, sched_str(s)))
    if os.path.exists(out):
        os.remove(out)
    r = subprocess.run([binary, "list", out, threads, lst], capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit("binary failed: " + r.stdout + r.stderr)
    with open(out) as f:
        hdr = f.readline().rstrip("\n").split("\t")
        io, i1 = hdr.index("optimum"), hdr.index("cost_P1_x1")
        for c, line in zip(cands, f):
            col = line.rstrip("\n").split("\t")
            opt = float(col[io])
            hs = [float(col[i1 + j]) - opt for j in range(4)]
            evaluated[c] = (min(hs), hs, opt)
    counter[0] += len(cands)
    os.remove(lst)
    os.remove(out)


log = []
evaluate(seeds(), "seed%d" % seed)
for g in range(gens):
    top = sorted(evaluated, key=lambda c: -evaluated[c][0])[:400]
    best = top[0]
    log.append({"generation": g, "evaluated": counter[0], "best_H_min": evaluated[best][0], "best": [best[0], best[1], best[2], best[3], sched_str(best[4])]})
    print("gen %d evaluated %d best H_min %.6f  T%d p%.2f r%.2f e%.2f %s" % (g, counter[0], evaluated[best][0], best[0], best[1], best[2], best[3], sched_str(best[4])), flush=True)
    evaluate([mutate(c) for c in top for _ in range(25)], "gen%d_%d" % (seed, g))
top = sorted(evaluated, key=lambda c: -evaluated[c][0])[:60]
rows = [{"T": c[0], "price": c[1], "rel": c[2], "erase": c[3], "schedule": sched_str(c[4]), "H_min": evaluated[c][0], "H_P1_P2_P3a_P3b": evaluated[c][1], "optimum": evaluated[c][2]} for c in top]
json.dump({"pmax": pmax, "seed": seed, "generations": gens, "evaluated": counter[0], "count_H_min_above_0.05": sum(v[0] > 0.05 for v in evaluated.values()),
           "count_H_min_above_0.065": sum(v[0] > 0.065 for v in evaluated.values()), "log": log, "top": rows}, open(outprefix + ".json", "x"), indent=1)
with open(outprefix + "_top.tsv", "x") as f:
    f.write(HDR)
    for i, c in enumerate(top):
        f.write("falsifier_n2_p%g_s%d_%d\t%d\t4\t%r\t%r\t%r\t0\t0.25\t0.25\t0.25\t0.25\t%s\t-1\t-1\t0\t0\n" % (pmax, seed, i, c[0], c[1], c[2], c[3], sched_str(c[4])))
print("done: evaluated %d, H_min>0.05: %d, >0.065: %d" % (counter[0], sum(v[0] > 0.05 for v in evaluated.values()), sum(v[0] > 0.065 for v in evaluated.values())))
for r in rows[:10]:
    print("  %.6f T%d p%.2f r%.2f e%.2f %s  H %s" % (r["H_min"], r["T"], r["price"], r["rel"], r["erase"], r["schedule"], " ".join("%.4f" % h for h in r["H_P1_P2_P3a_P3b"])))
