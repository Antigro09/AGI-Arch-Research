#!/usr/bin/env python3
"""Falsifier N1, attack 3: look for an environment of the N1 kind where the four simple
rules are more than 0.05 above the optimum AND the N1 control is more than 0.05 above
the optimum at multiplier 2 or 4.

usage: python3 -B -I search.py FAMILY SEED N1_REPRICE_BINARY PROBE_DIR SCRATCH_DIR OUT_JSON

FAMILY: B9 | B10 | A8 | R
  B9  T=9 : one parity "trap" at tick 0, then eight distinct conjunction targets (work ballast)
  B10 T=10: trap, then a^b^c^d once or nine ballast targets
  A8  T=8 : trap, a^b^c^d k times, then 7-k ballast conjunctions
  R   random schedules of mostly distinct targets, T in 8, 9, 10, 12, 16
No passive stream, uniform prior, four attempts, price <= 3.5, reliability <= .99.
Pipeline: generate -> n1_reprice list_tiebreak at the N1 price list (optimum = unlimited
control) -> for rows with H_x2 > 0.05 or H_x4 > 0.02, n0_probe gives the optimum again and
the four simple rules -> the declared control is run on the finalists.
Large intermediate files stay in SCRATCH_DIR; OUT_JSON keeps counts and the top rows.
"""
import itertools
import json
import os
import random
import subprocess
import sys

family, seed, binary, probedir, scratch, outp = sys.argv[1:7]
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

os.makedirs(scratch, exist_ok=True)
tag = "%s_s%s" % (family, seed)
tsv = os.path.join(scratch, tag + ".tsv")
hdr = "scan\tT\tattempts\tprice\trel\terase\tpassive\tp0\tp1\tp2\tp3\tschedule\toptimum\tnever\tbest_rule\theadroom\n"


def write_tsv(path, items):
    with open(path, "w") as f:
        f.write(hdr)
        for i, (T, price, rel, erase, sched) in items:
            f.write("%s_%d\t%d\t4\t%r\t%r\t%r\t0\t0.25\t0.25\t0.25\t0.25\t%s\t-1\t-1\t0\t0\n" % (tag, i, T, price, rel, erase, sched))


def run_list(mode, path, out):
    if os.path.exists(out):
        os.remove(out)
    r = subprocess.run([binary, mode, out, "8", path], capture_output=True, text=True)
    if r.returncode not in (0, 1):
        sys.exit("n1_reprice failed: " + r.stderr)
    return json.load(open(out))["environments"]


write_tsv(tsv, list(enumerate(rows)))
E = run_list("list_tiebreak", tsv, os.path.join(scratch, tag + "_tiebreak.json"))
assert len(E) == len(rows)
sel = [e for e in E if e["H_x2"] > 0.05 or e["H_x4"] > 0.02]
print("family %s: %d environments; tie-break control H_x2>0.05: %d, H_x4>0.05: %d, H_x4>0.02: %d; depth<4 at tick 0 at x4: %d" % (
    family, len(E), sum(e["H_x2"] > 0.05 for e in E), sum(e["H_x4"] > 0.05 for e in E), sum(e["H_x4"] > 0.02 for e in E), sum(e["depth_first_tick_x4"] < 4 for e in E)), flush=True)

# simple rules by the N0 probe (one binary per horizon), eight processes
probe = {}
byT = {}
for e in sel:
    byT.setdefault(e["T"], []).append(e)
for T, es in byT.items():
    procs = []
    for c in range(8):
        part = es[c::8]
        if not part:
            continue
        p = os.path.join(scratch, "%s_T%d_%d.env" % (tag, T, c))
        with open(p, "w") as f:
            for e in part:
                f.write("%s %r %r %r 0 0.25 0.25 0.25 0.25 %s\n" % (e["scan"], float(e["price"]), float(e["rel"]), float(e["erase"]), e["schedule"]))
        procs.append(subprocess.Popen([os.path.join(probedir, "n0_probe_T%d" % T), "1", p], stdout=subprocess.PIPE, text=True))
    for pr in procs:
        o, _ = pr.communicate()
        if pr.returncode != 0:
            sys.exit("probe failed")
        for line in o.splitlines():
            d = json.loads(line)
            probe[d["env"]] = d

fin = []
maxdiff = 0.0
for e in sel:
    p = probe[e["scan"]]
    maxdiff = max(maxdiff, abs(p["optimum"] - e["optimum"]))
    rec = {"id": e["scan"], "T": e["T"], "price": e["price"], "rel": e["rel"], "erase": e["erase"], "schedule": e["schedule"],
           "optimum_probe": p["optimum"], "optimum_unlimited_control": e["optimum"], "never": p["never"], "myopic2": p["myopic2"],
           "myopic2_best_threshold": p["myopic2_best_threshold"], "set_rule": p["set_rule"], "simple_rule_headroom": p["headroom"],
           "tiebreak_H_x1": e["H_x1"], "tiebreak_H_x2": e["H_x2"], "tiebreak_H_x4": e["H_x4"],
           "tiebreak_depths_x2": e["depth_by_tick_x2"], "tiebreak_depths_x4": e["depth_by_tick_x4"], "work_tick0_by_depth": e["work_tick0_by_depth"]}
    fin.append(rec)
print("probed %d; largest |probe optimum - unlimited control| = %.3e" % (len(fin), maxdiff), flush=True)
both2 = [r for r in fin if r["simple_rule_headroom"] > 0.05 and r["tiebreak_H_x2"] > 0.05]
both4 = [r for r in fin if r["simple_rule_headroom"] > 0.05 and r["tiebreak_H_x4"] > 0.05]
top2 = sorted(fin, key=lambda r: -min(r["simple_rule_headroom"], r["tiebreak_H_x2"]))[:12]
top4 = sorted(fin, key=lambda r: -min(r["simple_rule_headroom"], r["tiebreak_H_x4"]))[:12]
keep = {r["id"]: r for r in top2 + top4}
# declared control on the kept rows
idx = {e["scan"]: i for i, e in enumerate(E)}
small = os.path.join(scratch, tag + "_final.tsv")
write_tsv(small, [(idx[i], rows[idx[i]]) for i in keep])
Dd = run_list("list", small, os.path.join(scratch, tag + "_final_declared.json"))
for e in Dd:
    keep[e["scan"]].update({"declared_H_x1": e["H_x1"], "declared_H_x2": e["H_x2"], "declared_H_x4": e["H_x4"], "declared_depths_x2": e["depth_by_tick_x2"], "declared_depths_x4": e["depth_by_tick_x4"]})
out = {"family": family, "seed": int(seed), "environments": len(E), "probed": len(fin), "max_abs_optimum_disagreement": maxdiff,
       "tiebreak_H_x2_above_0.05": sum(e["H_x2"] > 0.05 for e in E), "tiebreak_H_x4_above_0.05": sum(e["H_x4"] > 0.05 for e in E),
       "rules_and_tiebreak_x2_both_above_0.05": len(both2), "rules_and_tiebreak_x4_both_above_0.05": len(both4),
       "top_by_min_rule_headroom_and_H_x2": top2, "top_by_min_rule_headroom_and_H_x4": top4}
json.dump(out, open(outp, "x"), indent=1)
print("rules>0.05 and tie-break control>0.05:  at x2: %d   at x4: %d" % (len(both2), len(both4)))
for name, top in (("x2", top2), ("x4", top4)):
    print("top by min(simple-rule headroom, tie-break H_%s):" % name)
    for r in top[:6]:
        print("  T%d p%.3f r%.2f e%.2f %-52s opt %.6f rules+%.4f (set %.4f my %.4f nev %.4f) tie H1 %.4f H2 %.4f H4 %.4f decl H2 %.4f H4 %.4f d2 %s d4 %s" % (
            r["T"], r["price"], r["rel"], r["erase"], r["schedule"], r["optimum_probe"], r["simple_rule_headroom"], r["set_rule"] - r["optimum_probe"],
            r["myopic2_best_threshold"] - r["optimum_probe"], r["never"] - r["optimum_probe"], r["tiebreak_H_x1"], r["tiebreak_H_x2"], r["tiebreak_H_x4"],
            r["declared_H_x2"], r["declared_H_x4"], r["tiebreak_depths_x2"], r["tiebreak_depths_x4"]))
