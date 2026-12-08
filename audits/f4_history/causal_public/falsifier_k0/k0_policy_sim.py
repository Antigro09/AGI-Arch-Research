#!/usr/bin/env python3
"""Falsifier simulation for K0: realized (not Bayes-risk) costs of legal non-anticipative
policies on fresh draws of the stationary clean law, paired with the prophet value.

Also a calibration check: mean realized loss of the Bayes action after k packets must equal
mean r_t(k) if models_for/prob is the true posterior at D = 64.
Usage: k0_policy_sim.py <n_seeds> <procs>
"""
import json, math, random, statistics, sys
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'cycle_k0'))
sys.path.insert(0, str(HERE.parent / 'pilot_i'))
import episode_bound as EB  # noqa: E402
import junta_screen_v2 as I  # noqa: E402

BASE = 9_100_000_007  # falsifier's own stream, disjoint from K0's
H = 16


def seed_job(s):
    rng = random.Random(BASE + s)
    mech = I.law(rng)
    targets = [rng.getrandbits(64) for _ in range(H)]
    packets = [[rng.getrandbits(64) for _ in range(12)] for _ in range(4)]
    calib = [rng.getrandbits(64) for _ in range(32)]
    truth = [I.output(mech, x) for x in targets]
    p = [[.5] * H]; rho = [.5]; rows = []
    for k in range(4):
        rows += [(x, I.output(mech, x)) for x in packets[k]]
        ms = EB.models_for(rows)
        p.append([EB.prob(ms, x) for x in targets])
        cp = [EB.prob(ms, x) for x in calib]
        rho.append(sum(min(q, 1 - q) for q in cp) / 32)
    r = [[10 * min(q, 1 - q) for q in row] for row in p]
    coin = [rng.random() < .5 for _ in range(H)]
    def loss(k, t):
        q = p[k][t]
        a = int(q > .5) if q != .5 else int(coin[t])  # fair tie-break, independent of truth
        return 0 if a == truth[t] else 10
    # prophet (independent re-implementation of the DP)
    INF = 1e18
    val = {(H, k): 0.0 for k in range(5)}
    for t in range(H - 1, -1, -1):
        for k in range(5):
            val[(t, k)] = min(2 * n + r[k + n][t] + val[(t + 1, k + n)] for n in range(3) if k + n <= 4)
    out = dict(seed=s, prophet=val[(0, 0)] / 160)
    out['calib_r'] = [sum(r[k]) for k in range(5)]
    out['calib_loss'] = [sum(loss(k, t) for t in range(H)) for k in range(5)]
    # legal static 2+2
    out['static22'] = (8 + loss(2, 0) + sum(loss(4, t) for t in range(1, H))) / 160
    out['static21'] = (6 + loss(2, 0) + sum(loss(3, t) for t in range(1, H))) / 160
    # adaptive threshold policies: buy while 10*(H-t)*rho_k > c  (c = 2 is the committed control at unlimited cap)
    for c in (1, 2, 3, 5):
        for target_aware in (0, 1):
            k = 0; cost = 0.0
            for t in range(H):
                for _ in range(2):
                    if k >= 4:
                        break
                    want = 10 * (H - t) * rho[k] > c or (target_aware and r[k][t] > 2.5 and rho[k] > 0)
                    if not want:
                        break
                    k += 1; cost += 2
                cost += loss(k, t)
            out[f'adapt_c{c}_ta{target_aware}'] = cost / 160
    return out


def lim(v):
    m = statistics.fmean(v); se = statistics.stdev(v) / math.sqrt(len(v))
    return dict(mean=m, se=se, lower975=m - 1.959963984540054 * se, upper975=m + 1.959963984540054 * se)


def main():
    n, procs = int(sys.argv[1]), int(sys.argv[2])
    with Pool(procs) as pool:
        rows = pool.map(seed_job, range(n), chunksize=4)
    (HERE / 'k0_policy_sim_seeds.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in rows))
    keys = [k for k in rows[0] if k not in ('seed', 'calib_r', 'calib_loss')]
    summ = dict(n=n, base=BASE, committed_bound_lower975=0.0487847143011777)
    for k in keys:
        summ[k] = lim([r[k] for r in rows])
        if k != 'prophet':
            summ[k]['minus_prophet'] = lim([r[k] - r['prophet'] for r in rows])
    summ['calibration'] = {str(k): dict(mean_bayes_risk=statistics.fmean(r['calib_r'][k] for r in rows),
                                        mean_realized_loss=statistics.fmean(r['calib_loss'][k] for r in rows),
                                        diff=lim([r['calib_loss'][k] - r['calib_r'][k] for r in rows]))
                           for k in range(5)}
    (HERE / 'k0_policy_sim_summary.json').write_text(json.dumps(summ, indent=1))
    print(json.dumps(summ, indent=1))


if __name__ == '__main__':
    main()
