#!/usr/bin/env python3
"""K0 episode bound for the committed pilot I v2 stationary law. See PROTOCOL.md."""
import hashlib, io, json, math, random, statistics, sys, time
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'pilot_i'))
import junta_screen_v2 as I  # noqa: E402

D, H, PRICE, ROWS, MAXK = 64, 16, 2, 12, 4
BOUND_BASE = 7_300_000_019


def models_for(rows):
    """Exact uniform (support, table) posterior: weight 2^-m per consistent support."""
    n = len(rows)
    allb = (1 << n) - 1
    pos = sum(1 << i for i, (_, y) in enumerate(rows) if y)
    neg = allb ^ pos
    cols = [0] * D
    for i, (x, _) in enumerate(rows):
        for j in range(D):
            if (x >> j) & 1:
                cols[j] |= 1 << i
    ncols = [allb ^ c for c in cols]
    out = []
    for a in range(D - 2):
        ca, na = cols[a], ncols[a]
        for b in range(a + 1, D - 1):
            cb, nb = cols[b], ncols[b]
            pairs = (na & nb, ca & nb, na & cb, ca & cb)
            for c in range(b + 1, D):
                cc, nc = cols[c], ncols[c]
                known = positive = m = 0
                ok = True
                for idx in range(4):
                    p = pairs[idx]
                    if not p:
                        continue
                    for cv in (0, 1):
                        cell = p & (cc if cv else nc)
                        if cell:
                            hp = cell & pos
                            if hp and cell & neg:
                                ok = False
                                break
                            flag = 1 << (idx | (cv << 2))
                            known |= flag
                            if hp:
                                positive |= flag
                            m += 1
                    if not ok:
                        break
                if ok:
                    out.append((a, b, c, known, positive, 2.0 ** -m))
    return out


def prob(models, x):
    num = den = 0.0
    for a, b, c, known, positive, w in models:
        flag = 1 << (((x >> a) & 1) | (((x >> b) & 1) << 1) | (((x >> c) & 1) << 2))
        num += w * ((1.0 if positive & flag else 0.0) if known & flag else .5)
        den += w
    return num / den


def bound_seed(s):
    rng = random.Random(BOUND_BASE + s)
    mech = I.law(rng)
    targets = [rng.getrandbits(D) for _ in range(H)]
    packets = [[rng.getrandbits(D) for _ in range(ROWS)] for _ in range(MAXK)]
    r = [[5.0] * H]
    rows = []
    for k in range(MAXK):
        rows += [(x, I.output(mech, x)) for x in packets[k]]
        ms = models_for(rows)
        r.append([10 * min(p, 1 - p) for p in (prob(ms, x) for x in targets)])
    best = [0.0] * (MAXK + 1)
    for t in range(H - 1, -1, -1):
        best = [min(PRICE * n + r[k + n][t] + best[k + n]
                    for n in range(3) if k + n <= MAXK) for k in range(MAXK + 1)]
    static = [(PRICE * k + sum(r[k])) / 160 for k in range(MAXK + 1)]
    return dict(seed=s, prophet=best[0] / 160, static=static)


def control_seed(job):
    seed, mult = job
    I.fit.__defaults__ = (I.DIMENSION, 'exact', I.FIT_CAP * mult)
    out = {}
    for mode in I.MODES:
        summary, _ = I.run_episode(I.make_world('persistent', seed, mode), 'exact', io.StringIO())
        out[mode] = dict(cost=summary['cost'], quality=summary['quality'],
                         coverage=summary['coverage'], attempts=summary['attempts'],
                         incomplete=summary['compute']['incomplete_fits'])
    return dict(seed=seed, mult=mult, modes=out,
                cost=sum(v['cost'] for v in out.values()) / len(out))


def selfcheck():
    worst = 0.0
    rng = random.Random(20261207)
    for case in range(40):
        mech = I.law(rng)
        n = rng.choice([12, 24, 36, 48])
        xs = [rng.getrandbits(D) for _ in range(n)]
        rows = [(x, I.output(mech, x)) for x in xs]
        ms = models_for(rows)
        ref = I.fit([dict(source_id=str(i), timestamp=0, x=x, label=y) for i, (x, y) in enumerate(rows)],
                    D, 'exact', 10 ** 12)
        assert ref.complete and ref.support_count == len(ms)
        for _ in range(16):
            x = rng.getrandbits(D)
            worst = max(worst, abs(ref.prob(x) - prob(ms, x)))
    return worst


def limits(values):
    n = len(values)
    mean = statistics.fmean(values)
    se = statistics.stdev(values) / math.sqrt(n)
    return dict(n=n, mean=mean, se=se, lower975=mean - 1.959963984540054 * se,
                upper975=mean + 1.959963984540054 * se)


def main():
    out = Path(sys.argv[1])
    out.mkdir(parents=True, exist_ok=False)
    nb, nc, procs = int(sys.argv[2]), int(sys.argv[3]), int(sys.argv[4])
    begin = time.time()
    check = selfcheck()
    with Pool(procs) as pool:
        bounds = pool.map(bound_seed, range(nb), chunksize=8)
        controls = pool.map(control_seed, [(s, m) for m in (1, 2, 4) for s in range(1000, 1000 + nc)],
                            chunksize=8)
    with (out / 'bound_seeds.jsonl').open('w') as f:
        for b in bounds:
            f.write(json.dumps(b) + '\n')
    with (out / 'control_seeds.jsonl').open('w') as f:
        for c in controls:
            f.write(json.dumps(c) + '\n')
    lower = limits([b['prophet'] for b in bounds])
    static = [statistics.fmean(b['static'][k] for b in bounds) for k in range(MAXK + 1)]
    summary = dict(
        protocol_sha256=hashlib.sha256((HERE / 'PROTOCOL.md').read_bytes()).hexdigest(),
        source_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
        pilot_i_source_sha256=hashlib.sha256((HERE.parent / 'pilot_i' / 'junta_screen_v2.py').read_bytes()).hexdigest(),
        selfcheck_max_probability_error=check, prophet_lower_bound=lower,
        best_static_clean_cost=dict(by_packets=static, minimum=min(static)),
        control={}, seconds=None)
    for mult in (1, 2, 4):
        rows = [c for c in controls if c['mult'] == mult]
        lim = limits([c['cost'] for c in rows])
        lim['by_mode'] = {m: statistics.fmean(c['modes'][m]['cost'] for c in rows) for m in I.MODES}
        lim['mean_attempts'] = statistics.fmean(v['attempts'] for c in rows for v in c['modes'].values())
        lim['incomplete_fits'] = sum(v['incomplete'] for c in rows for v in c['modes'].values())
        lim['headroom_upper95'] = lim['upper975'] - lower['lower975']
        lim['headroom_point'] = lim['mean'] - lower['mean']
        summary['control'][f'{mult}x'] = lim
    summary['seconds'] = time.time() - begin
    summary['decision'] = ('RETIRE: persistent/transfer expected headroom upper limit <= 0.05 at 1x'
                           if summary['control']['1x']['headroom_upper95'] <= .05 else
                           'INCONCLUSIVE at 1x: tighten before deciding')
    (out / 'summary.json').write_text(json.dumps(summary, indent=2))
    print(json.dumps(summary, indent=2))


if __name__ == '__main__':
    main()
