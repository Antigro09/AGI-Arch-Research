#!/usr/bin/env python3
"""Falsifier checks for K0 (read-only use of cycle_k0/episode_bound.py and pilot_i/junta_screen_v2.py).

A. models_for/prob vs an independent brute force over all (support, table) pairs, d = 6..8.
B. bound_seed's schedule DP vs explicit enumeration of every legal schedule.
C. fit default patching: does the cap inside Posterior.get_fit change?
D. transfer family gives the same control cost as persistent.
E. legality of the "buy four at tick 0" static schedule in the committed harness.
F. generator-inversion note (outside the mathematical law).
"""
import io, itertools, json, random, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'cycle_k0'))
sys.path.insert(0, str(HERE.parent / 'pilot_i'))
import episode_bound as EB  # noqa: E402
import junta_screen_v2 as I  # noqa: E402

report = {}

# ---- A ----
worst = 0.0; cases = 0; degenerate = 0
rng = random.Random(424242)
orig_D = EB.D
for d in (6, 7, 8):
    EB.D = d
    mechs = [(s, tb) for s in itertools.combinations(range(d), 3) for tb in range(256)]
    for _ in range(120):
        mech = I.law(rng, d)
        n = rng.choice([0, 1, 2, 3, 5, 8, 12, 16, 24])
        xs = [rng.getrandbits(d) for _ in range(n)]
        if n and rng.random() < .3:
            xs += [rng.choice(xs) for _ in range(3)]  # repeated inputs
        rows = [(x, I.output(mech, x)) for x in xs]
        cons = [m for m in mechs if all(I.output(m, x) == y for x, y in rows)]
        assert cons
        ms = EB.models_for(rows)
        assert len(ms) == len({m[0] for m in cons}), 'support count mismatch'
        for q in range(1 << d):
            bf = sum(I.output(m, q) for m in cons) / len(cons)
            worst = max(worst, abs(bf - EB.prob(ms, q)))
            cases += 1
EB.D = orig_D
report['A_bruteforce_posterior'] = dict(max_abs_error=worst, query_points=cases)

# ---- B ----
def all_schedules(h=16, cap=4):
    out = []
    def rec(t, used, cur):
        if t == h:
            out.append(tuple(cur)); return
        for n in range(3):
            if used + n <= cap:
                cur.append(n); rec(t + 1, used + n, cur); cur.pop()
    rec(0, 0, [])
    return out
SCHED = all_schedules()
dp_err = 0.0
for s in (0, 1, 2, 3, 4, 5):
    rr = random.Random(EB.BOUND_BASE + s)
    mech = I.law(rr)
    targets = [rr.getrandbits(64) for _ in range(16)]
    packets = [[rr.getrandbits(64) for _ in range(12)] for _ in range(4)]
    r = [[5.0] * 16]; rows = []
    for k in range(4):
        rows += [(x, I.output(mech, x)) for x in packets[k]]
        ms = EB.models_for(rows)
        r.append([10 * min(p, 1 - p) for p in (EB.prob(ms, x) for x in targets)])
    best = 1e9
    for sch in SCHED:
        k = 0; c = 0.0
        for t, n in enumerate(sch):
            k += n; c += 2 * n + r[k][t]
        best = min(best, c)
    dp_err = max(dp_err, abs(best / 160 - EB.bound_seed(s)['prophet']))
report['B_dp_vs_enumeration'] = dict(schedules=len(SCHED), seeds=6, max_abs_error=dp_err)

# ---- C ----
before = I.fit.__defaults__
res = {}
for mult in (1, 4):
    out = EB.control_seed((1003, mult))
    res[mult] = dict(defaults=list(I.fit.__defaults__), cost=out['cost'],
                     incomplete=sum(v['incomplete'] for v in out['modes'].values()))
# find a seed whose 1x and 4x differ
diff = None
for seed in range(1000, 1040):
    a = EB.control_seed((seed, 1)); b = EB.control_seed((seed, 4))
    ia = sum(v['incomplete'] for v in a['modes'].values()); ib = sum(v['incomplete'] for v in b['modes'].values())
    if ia != ib:
        diff = dict(seed=seed, incomplete_1x=ia, incomplete_4x=ib, cost_1x=a['cost'], cost_4x=b['cost']); break
report['C_default_patch'] = dict(original=list(before), runs=res, first_seed_with_cap_effect=diff)

# ---- D ----
I.fit.__defaults__ = (I.DIMENSION, 'exact', I.FIT_CAP)
same = True
for seed in (1000, 1001, 1002):
    for mode in I.MODES:
        a, _ = I.run_episode(I.make_world('persistent', seed, mode), 'exact', io.StringIO())
        b, _ = I.run_episode(I.make_world('transfer', seed, mode), 'exact', io.StringIO())
        same &= a['cost'] == b['cost'] and a['attempts'] == b['attempts']
report['D_transfer_equals_persistent_control'] = same

# ---- E ----
I.fit.__defaults__ = (I.DIMENSION, 'exact', 10 ** 12)
w = I.make_world('persistent', 1000, 'clean')
s4, sched4 = I.run_episode(w, 'exact', io.StringIO(), {(0, 0), (0, 1), (0, 2), (0, 3)})
s22, sched22 = I.run_episode(w, 'exact', io.StringIO(), {(0, 0), (0, 1), (1, 0), (1, 1)})
report['E_four_at_tick0'] = dict(requested=[[0, a] for a in range(4)], executed=sched4, attempts=s4['attempts'],
                                 legal_2_plus_2_executed=sched22)

# ---- F ----
hits = 0
for seed in range(1000, 1010):
    w = I.make_world('persistent', seed, 'clean')
    visible = (w['targets'][0], w['calibration'][0])
    for guess in range(0, 5000):
        g = random.Random(891_001 + 10_007 * guess)
        mech = I.law(g); I.law(g)
        if (g.getrandbits(64),) == visible[:1]:
            hits += mech == w['laws'][0]; break
report['F_seed_inversion_recovers_law'] = dict(episodes=10, recovered=hits,
    note='zero purchases, cost 0; exploits the public PRNG seeding, not the mathematical law')

print(json.dumps(report, indent=1))
(HERE / 'k0_checks.json').write_text(json.dumps(report, indent=1))
