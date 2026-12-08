#!/usr/bin/env python3
"""EXTRA (not a declared gate): verifier-authored exact optimum for one N0
environment WITH the passive stream, same from-protocol recursion as
extra_reveal_dp.py with the environment's price, reliability, prior and schedule.
usage: extra_passive_env_dp.py MAP_JSON ENV_NAME"""
import json, sys
from functools import lru_cache
sys.setrecursionlimit(100000)
env = [e for e in json.load(open(sys.argv[1])) if e["env"] == sys.argv[2]][0]
sname, price_s, rel_s, passive_s, prior_s = sys.argv[2].split("|")
assert passive_s == "passive"

PRIOR = (.56, .04, .04, .36) if prior_s == 'corr' else (.25, .25, .25, .25)          # block states 00,10,01,11 ; index = x + 2*y
T, PRICE, LOSS, ATTEMPTS, PER_TICK = 8, float(price_s[5:]), 10.0, 4, 2
ERASE, REL = .15, int(rel_s[3:]) / 100.0
P_GROUP, P_DELAY = .75, .30           # group per tick ; first delivery delayed 1 or 2 ticks (equally)
ROOT_ERR, CHILD_ERR, CONTRADICT = .25, .15, .12
# local bits: 0,1 = global 2,3 (block 1) ; 2,3 = global 6,7 (block 3)
_P = lambda *b: (tuple(b), False)
_C = lambda *b: (tuple(b), True)
_BASE = {"L_persistent_4": [_P(0, 2), _C(1, 3), _P(0, 1, 2)], "parity4_repeated": [_P(0, 1, 2, 3)], "parity3_repeated": [_P(0, 1, 2)],
         "mixed_4": [_P(0, 1, 2, 3), _C(0, 2), _P(1, 3), _C(1, 3)],
         "eight_distinct": [_P(0, 2), _P(1, 3), _P(0, 1, 2), _P(0, 1, 2, 3), _C(0, 2), _C(1, 3), _C(0, 1), _C(2, 3)]}[sname]
SCHED = _BASE
# likelihood of both canonical child signs '+' given the bit is 1 / 0 (root then two children)
L_PP_1 = (1 - ROOT_ERR) * (1 - CHILD_ERR) ** 2 + ROOT_ERR * CHILD_ERR ** 2
L_PP_0 = ROOT_ERR * (1 - CHILD_ERR) ** 2 + (1 - ROOT_ERR) * CHILD_ERR ** 2
RATIO_PASSIVE = L_PP_1 / L_PP_0                                     # 219/79
RATIO_PAID = REL / (1 - REL)                                        # 17/3
P_VALID_ON_BIT = (1 - CONTRADICT) / 8.0                             # readable group on one given bit of eight
p_now = P_GROUP * (1 - P_DELAY)                                     # seen at its own tick
p_late = P_GROUP * P_DELAY / 2                                      # each of delay 1, delay 2
H1 = p_late / (1 - p_now)                                           # arrives at delay 1 | unseen so far
H2 = p_late / (1 - p_now - p_late)                                  # arrives at delay 2 | unseen so far

@lru_cache(maxsize=None)
def belief(m, n):
    w = []
    for world in range(16):
        bits = [(world >> j) & 1 for j in range(4)]
        p = PRIOR[bits[0] + 2 * bits[1]] * PRIOR[bits[2] + 2 * bits[3]]
        for j in range(4):
            if bits[j]:
                p *= RATIO_PASSIVE ** m[j] * RATIO_PAID ** n[j]
        w.append(p)
    s = sum(w)
    w = [x / s for x in w]
    pbit = tuple(sum(w[x] for x in range(16) if (x >> j) & 1) for j in range(4))
    risks = []
    for bits, conj in SCHED:
        if conj:
            pt = sum(w[x] for x in range(16) if all((x >> j) & 1 for j in bits))
        else:
            pt = sum(w[x] for x in range(16) if sum(1 - ((x >> j) & 1) for j in bits) % 2 == 0)
        risks.append(LOSS * min(pt, 1 - pt))
    return pbit, tuple(risks)

def step(v, j, d):
    return v[:j] + (v[j] + d,) + v[j + 1:]

def solve(R):
    @lru_cache(maxsize=None)
    def tick(t, m, n, used, seen1, seen2):
        # start of tick t, before arrivals. seen1/seen2: group stamped t-1 / t-2 already seen
        if t == R or t == T:
            return 0.0
        total = 0.0
        for a0, q0 in ((1, p_now), (0, 1 - p_now)):
            for a1, q1 in (((0, 1.0),) if seen1 else ((1, H1), (0, 1 - H1))):
                for a2, q2 in (((0, 1.0),) if seen2 else ((1, H2), (0, 1 - H2))):
                    total += q0 * q1 * q2 * arrive(a0 + a1 + a2, t, m, n, used, bool(a0), bool(seen1 or a1))
        return total
    @lru_cache(maxsize=None)
    def arrive(k, t, m, n, used, s1, s2):
        if k == 0:
            return buy(t, m, n, used, PER_TICK, s1, s2)
        pbit = belief(m, n)[0]
        acc, stay = 0.0, 1.0
        for j in range(4):
            up = P_VALID_ON_BIT * (pbit[j] * L_PP_1 + (1 - pbit[j]) * L_PP_0)      # both children '+'
            dn = P_VALID_ON_BIT * (pbit[j] * L_PP_0 + (1 - pbit[j]) * L_PP_1)      # both children '-'
            acc += up * arrive(k - 1, t, step(m, j, 1), n, used, s1, s2) + dn * arrive(k - 1, t, step(m, j, -1), n, used, s1, s2)
            stay -= up + dn
        return acc + stay * arrive(k - 1, t, m, n, used, s1, s2)
    @lru_cache(maxsize=None)
    def buy(t, m, n, used, left, s1, s2):
        pbit, risks = belief(m, n)
        best = risks[t % len(SCHED)] + tick(t + 1, m, n, used, s1, s2)
        if used < ATTEMPTS and left > 0:
            for j in range(4):
                pp = (1 - ERASE) * (pbit[j] * REL + (1 - pbit[j]) * (1 - REL))
                pm = (1 - ERASE) - pp
                v = PRICE + ERASE * buy(t, m, n, used + 1, left - 1, s1, s2) \
                    + pp * buy(t, m, step(n, j, 1), used + 1, left - 1, s1, s2) + pm * buy(t, m, step(n, j, -1), used + 1, left - 1, s1, s2)
                if v < best:
                    best = v
        return best
    z = (0, 0, 0, 0)
    val = tick(0, z, z, 0, True, True) / 80.0
    return val, tick.cache_info().currsize + arrive.cache_info().currsize + buy.cache_info().currsize

val, size = solve(T)
diff = val - env["optimum"]
print("%s  optimum mine %.12f  stored %.12f  diff %.3e  (memo entries %d)" % (sys.argv[2], val, env["optimum"], diff, size), flush=True)
sys.exit(0 if abs(diff) <= 1e-11 else 1)
