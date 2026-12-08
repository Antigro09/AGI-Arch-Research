#!/usr/bin/env python3
"""EXTRA (not a declared gate): verifier-authored exact optimum for the 40 N0
environments without a passive stream, by direct enumeration of the 16 joint
states of the two relevant blocks. Shares no code with n0_map.cpp.
usage: extra_nopassive_dp.py MAP_JSON"""
import json, sys
from functools import lru_cache

m = {e["env"]: e for e in json.load(open(sys.argv[1]))}
a, b, c, d = 0, 1, 2, 3
P = lambda *bits: (tuple(bits), False)
C = lambda *bits: (tuple(bits), True)
def rep(base): return [base[t % len(base)] for t in range(8)]
SCHED = {
    "L_persistent_4": rep([P(a, c), C(b, d), P(a, b, c)]),
    "parity4_repeated": rep([P(a, b, c, d)]),
    "parity3_repeated": rep([P(a, b, c)]),
    "mixed_4": rep([P(a, b, c, d), C(a, c), P(b, d), C(b, d)]),
    "eight_distinct": [P(a, c), P(b, d), P(a, b, c), P(a, b, c, d), C(a, c), C(b, d), C(a, b), C(c, d)],
}
PRIORS = {"corr": (.56, .04, .04, .36), "uniform": (.25, .25, .25, .25)}
ERASE, LOSS, T, ATT, PER_TICK = .15, 10.0, 8, 4, 2
worst = 0.0; worst_never = 0.0; n_env = 0
for sname, sched in SCHED.items():
    for price in (1, 2):
        for rel in (85, 95):
            for pname, prior in PRIORS.items():
                r = rel / 100.0
                def belief(n):
                    w = []
                    for world in range(16):
                        bits = [(world >> j) & 1 for j in range(4)]
                        p = prior[bits[0] + 2 * bits[1]] * prior[bits[2] + 2 * bits[3]]
                        for j in range(4):
                            # net count n[j] of '+' minus '-' outcomes on bit j
                            p *= (r / (1 - r)) ** n[j] if bits[j] else 1.0
                        w.append(p)
                    s = sum(w)
                    return [x / s for x in w]
                @lru_cache(maxsize=None)
                def info(n):
                    w = belief(n)
                    pbit = tuple(sum(w[x] for x in range(16) if (x >> j) & 1) for j in range(4))
                    risks = []
                    for bits, conj in sched:
                        if conj:
                            pt = sum(w[x] for x in range(16) if all((x >> j) & 1 for j in bits))
                        else:
                            pt = sum(w[x] for x in range(16) if sum(1 - ((x >> j) & 1) for j in bits) % 2 == 0)
                        risks.append(LOSS * min(pt, 1 - pt))
                    return pbit, tuple(risks)
                @lru_cache(maxsize=None)
                def V(t, n, used, bought_this_tick):
                    if t == T:
                        return 0.0
                    pbit, risks = info(n)
                    best = risks[t] + V(t + 1, n, used, 0)          # act now with the Bayes action
                    if used < ATT and bought_this_tick < PER_TICK:
                        for j in range(4):
                            pp = (1 - ERASE) * (pbit[j] * r + (1 - pbit[j]) * (1 - r))
                            pm = (1 - ERASE) - pp
                            up = n[:j] + (n[j] + 1,) + n[j + 1:]
                            dn = n[:j] + (n[j] - 1,) + n[j + 1:]
                            v = price + ERASE * V(t, n, used + 1, bought_this_tick + 1) \
                                + pp * V(t, up, used + 1, bought_this_tick + 1) + pm * V(t, dn, used + 1, bought_this_tick + 1)
                            best = min(best, v)
                    return best
                zero = (0, 0, 0, 0)
                opt = V(0, zero, 0, 0) / 80.0
                never = sum(info(zero)[1]) / 80.0
                name = "%s|price%d|rel%d|nopassive|%s" % (sname, price, rel, pname)
                e = m[name]
                worst = max(worst, abs(opt - e["optimum"])); worst_never = max(worst_never, abs(never - e["never"]))
                n_env += 1
                flag = "" if abs(opt - e["optimum"]) <= 1e-10 and abs(never - e["never"]) <= 1e-10 else "   <-- DIFFERS"
                print("%-48s optimum mine %.12f stored %.12f | never mine %.12f stored %.12f%s" % (name, opt, e["optimum"], never, e["never"], flag))
print("environments checked: %d ; max |optimum diff| %.3e ; max |never diff| %.3e" % (n_env, worst, worst_never))
sys.exit(0 if worst <= 1e-10 and worst_never <= 1e-10 else 1)
