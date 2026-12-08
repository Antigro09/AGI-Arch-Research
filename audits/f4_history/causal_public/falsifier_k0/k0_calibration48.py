#!/usr/bin/env python3
"""K0 falsifier: calibration of models_for/prob at D=64 after 48 clean rows (and 36 in run 1).
If the posterior is exact, mean realized 0/10 loss of the Bayes action equals mean 10*min(p,1-p).
Per-seed difference over 400 fresh targets; seeds are the independent units. The per-seed
difference is strongly right-skewed (rare seeds where a minority hypothesis is true), so a
bootstrap interval is reported next to the normal z.
Usage: k0_calibration48.py <n_seeds> <procs> [first_seed]   (run 1 used 1500 3 0 with rows 36 and 48)"""
import json, math, random, statistics, sys
from multiprocessing import Pool
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'cycle_k0')); sys.path.insert(0, str(HERE.parent / 'pilot_i'))
import episode_bound as EB, junta_screen_v2 as I  # noqa: E402

def job(s):
    rng = random.Random(9_200_000_011 + s); mech = I.law(rng)
    xs = [rng.getrandbits(64) for _ in range(48)]; qs = [rng.getrandbits(64) for _ in range(400)]
    ms = EB.models_for([(x, I.output(mech, x)) for x in xs]); risk = loss = 0.0
    for q in qs:
        p = EB.prob(ms, q); risk += 10 * min(p, 1 - p)
        a = int(p > .5) if p != .5 else rng.getrandbits(1)
        loss += 0 if a == I.output(mech, q) else 10
    return (s, risk / 400, loss / 400, mech[1])

if __name__ == '__main__':
    n, procs = int(sys.argv[1]), int(sys.argv[2]); first = int(sys.argv[3]) if len(sys.argv) > 3 else 0
    with Pool(procs) as pool: rows = pool.map(job, range(first, first + n), chunksize=8)
    d = [r[2] - r[1] for r in rows]; m = statistics.fmean(d); se = statistics.stdev(d) / math.sqrt(n)
    rb = random.Random(1); boots = sorted(statistics.fmean(rb.choices(d, k=n)) for _ in range(2000))
    rep = dict(rows=48, seeds=n, first_seed=first, mean_bayes_risk_per_target=statistics.fmean(r[1] for r in rows),
               mean_realized_loss_per_target=statistics.fmean(r[2] for r in rows), diff=m, se=se, z=m / se,
               bootstrap_95=[boots[49], boots[1949]], seeds_with_positive_diff=sum(x > 0 for x in d),
               seeds_with_negative_diff=sum(x < 0 for x in d), max_diff=max(d), min_diff=min(d))
    (HERE / f'k0_calibration48_run2_{n}seeds.json').write_text(json.dumps(rep, indent=1)); print(json.dumps(rep, indent=1))
    (HERE / f'k0_calibration48_run2_{n}seeds.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in rows))
