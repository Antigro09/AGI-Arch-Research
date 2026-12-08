#!/usr/bin/env python3
"""K0 falsifier: mode-specific prophet bounds (clean/duplicate, erasure, stale) and an
independent rerun of the committed exact control at 1x on seeds 1000..1999, to test whether
any single mode leaves more than 0.05 between the control and a valid lower bound.

Erasure: each row's label is missing w.p. 0.35 independently (junta_screen_v2.paid_reply).
Stale: every purchase after the first is a replay of the previous packet w.p. 0.25.
Both are i.i.d. over banks, so the canonical-sequence argument of K0 applies per mode.
Usage: k0_mode_bounds.py <bound_seeds> <control_seeds> <procs>
"""
import io, json, math, random, statistics, sys
from multiprocessing import Pool
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'cycle_k0')); sys.path.insert(0, str(HERE.parent / 'pilot_i'))
import episode_bound as EB, junta_screen_v2 as I  # noqa: E402
H = 16


def dp(r_of_purchases):
    best = [0.0] * 5
    for t in range(H - 1, -1, -1):
        best = [min(2 * n + r_of_purchases[k + n][t] + best[k + n] for n in range(3) if k + n <= 4) for k in range(5)]
    return best[0] / 160


def bound_job(s):
    rng = random.Random(9_300_000_013 + s); mech = I.law(rng)
    targets = [rng.getrandbits(64) for _ in range(H)]
    packets = [[(rng.getrandbits(64), rng.random()) for _ in range(12)] for _ in range(4)]
    stale = [False] + [rng.random() < .25 for _ in range(3)]
    def risks(keep):
        r = [[5.0] * H]; rows = []
        for k in range(4):
            rows += [(x, I.output(mech, x)) for x, u in packets[k] if keep(u)]
            ms = EB.models_for(rows); r.append([10 * min(p, 1 - p) for p in (EB.prob(ms, x) for x in targets)])
        return r
    clean = risks(lambda u: True); eras = risks(lambda u: u >= .35)
    info = [0]
    for j in range(4):
        info.append(info[-1] + (0 if stale[j] else 1))
    return dict(clean=dp(clean), duplicate=dp(clean), erasure=dp(eras), stale=dp([clean[i] for i in info]))


def control_job(seed):
    I.fit.__defaults__ = (I.DIMENSION, 'exact', I.FIT_CAP)
    return {m: I.run_episode(I.make_world('persistent', seed, m), 'exact', io.StringIO())[0]['cost'] for m in I.MODES}


def lim(v):
    m = statistics.fmean(v); se = statistics.stdev(v) / math.sqrt(len(v))
    return dict(n=len(v), mean=m, se=se, lower975=m - 1.959963984540054 * se, upper975=m + 1.959963984540054 * se)


if __name__ == '__main__':
    nb, nc, procs = int(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
    with Pool(procs) as pool:
        bs = pool.map(bound_job, range(nb), chunksize=4)
        cs = pool.map(control_job, range(1000, 1000 + nc), chunksize=4)
    rep = dict(bound={}, control_1x={}, headroom_upper95={})
    for m in I.MODES:
        rep['bound'][m] = lim([b[m] for b in bs]); rep['control_1x'][m] = lim([c[m] for c in cs])
        rep['headroom_upper95'][m] = rep['control_1x'][m]['upper975'] - rep['bound'][m]['lower975']
    rep['bound']['mode_mean'] = lim([sum(b.values()) / 4 for b in bs])
    rep['control_1x']['mode_mean'] = lim([sum(c.values()) / 4 for c in cs])
    rep['headroom_upper95']['mode_mean'] = rep['control_1x']['mode_mean']['upper975'] - rep['bound']['mode_mean']['lower975']
    rep['committed'] = dict(control_1x_mean=0.08227812500000001, bound_mean=0.049882439111404706, headroom_upper95=0.03766753252329505)
    (HERE / 'k0_mode_bounds.json').write_text(json.dumps(rep, indent=1)); print(json.dumps(rep, indent=1))
