# Independent check for shortlist row 109. No code from n1_capped.cpp. Exact rational arithmetic.
from fractions import Fraction as F
from functools import lru_cache
from itertools import product
T = 8; PRICE = F(1); REL = F(99, 100); LOSS = F(10); ATT = 4; PER_TICK = 2
A_, B_, C_, D_ = 0, 1, 2, 3
def target(t, w):                       # even ticks b^c, odd ticks a^d
    return (w[B_] ^ w[C_]) if t % 2 == 0 else (w[A_] ^ w[D_])
WORLDS = list(product((0, 1), repeat=4))  # uniform prior 1/16
def weights(h):                          # h: tuple of 8 counts, h[2*bit+value] = times `value` was reported for `bit`
    out = []
    for w in WORLDS:
        p = F(1, 16)
        for bit in range(4):
            for v in (0, 1):
                n = h[2 * bit + v]
                if n: p *= (REL if w[bit] == v else 1 - REL) ** n
        out.append(p)
    return out
def bayes_risk(t, h):
    ws = weights(h); tot = sum(ws); p1 = sum(x for x, w in zip(ws, WORLDS) if target(t, w) == 1) / tot
    return LOSS * min(p1, 1 - p1)
def p_report(h, bit, v):
    ws = weights(h); tot = sum(ws)
    return sum(x * (REL if w[bit] == v else 1 - REL) for x, w in zip(ws, WORLDS)) / tot
@lru_cache(maxsize=None)
def V(t, used, h):                       # minimal expected remaining loss+charges
    if t == T: return F(0)
    best = bayes_risk(t, h) + V(t + 1, 0, h)
    if used < PER_TICK and sum(h) < ATT:
        for bit in range(4):
            c = PRICE
            for v in (0, 1):
                h2 = list(h); h2[2 * bit + v] += 1
                c += p_report(h, bit, v) * V(t, used + 1, tuple(h2))
            best = min(best, c)
    return best
opt = V(0, 0, (0,) * 8) / (LOSS * T)
print("(i) exact optimum, backward induction over every information state and every admissible choice:", opt, "=", float(opt), "| states", V.cache_info().currsize)
def fixed_policy(first, second):
    """tick 0: check first[0] then first[1]; tick 1: check second[0] then second[1]; Bayes action each tick.
    Literal enumeration: 16 worlds x 2^4 report vectors; realised loss 10 when the action differs from the truth."""
    order = list(first) + list(second); total = F(0)
    for w in WORLDS:
        for rep in product((0, 1), repeat=4):
            pr = F(1, 16)
            for bit, r in zip(order, rep): pr *= REL if w[bit] == r else 1 - REL
            cost = 4 * PRICE
            for t in range(T):
                h = [0] * 8
                for bit, r in list(zip(order, rep))[: (2 if t == 0 else 4)]: h[2 * bit + r] += 1
                ws = weights(tuple(h)); tot = sum(ws); p1 = sum(x for x, ww in zip(ws, WORLDS) if target(t, ww) == 1) / tot
                act = 1 if p1 > F(1, 2) else 0
                if p1 == F(1, 2): cost += LOSS / 2          # indifferent: either action has expected loss 5
                elif act != target(t, w): cost += LOSS
            total += pr * cost
    return total / (LOSS * T)
p2 = fixed_policy((B_, C_), (A_, D_)); p3 = fixed_policy((A_, D_), (B_, C_))
print("(ii) policy b,c at tick 0 then a,d at tick 1:", p2, "=", float(p2), "| equals optimum exactly:", p2 == opt)
print("(extra) policy a,d at tick 0 then b,c at tick 1:", p3, "=", float(p3), "| minus optimum:", p3 - opt, "=", float(p3 - opt))
print("stored optimum 0.0698 == 349/5000:", F(698, 10000) == opt, "| '%.12g' of optimum:" % float(opt), "| stored run2 cost_x1 0.129825 == extra policy:", F(129825, 1000000) == p3, "| stored headroom 0.060025 ==", F(60025, 1000000) == p3 - opt)
never = sum(bayes_risk(t, (0,) * 8) for t in range(T)) / (LOSS * T); print("never-buy:", never, "(stored cost_never 0.5)")
