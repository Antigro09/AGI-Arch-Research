#!/usr/bin/env python3
"""K0J driver and analysis. Usage: run_k0j.py <jlaw binary> <new output dir> [procs]"""
import hashlib, json, math, statistics, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
CELLS = [(128, 200), (128, 400), (256, 200), (256, 400)]
CAL, EVAL, REF = (96_000_000, 100), (97_000_000, 400), 500
ARMS = ['gibbs1', 'gibbs2', 'gibbs4', 'amp3', 'amp5', 'amp10', 'lasso2', 'lasso4', 'lasso8', 'lasso16']
Z = 1.959963984540054


def lim(v):
    m = statistics.fmean(v); se = statistics.stdev(v) / math.sqrt(len(v))
    return dict(n=len(v), mean=m, se=se, lower975=m - Z * se, upper975=m + Z * se)


def main():
    binary, out = sys.argv[1], Path(sys.argv[2]); procs = int(sys.argv[3]) if len(sys.argv) > 3 else 16
    out.mkdir(parents=True, exist_ok=False)
    jobs = []
    for d, s in CELLS:
        for base, n in (CAL, EVAL):
            for start in range(0, n, 10):
                jobs.append([binary, str(base), str(d), str(s), str(start), '10', str(REF if base == EVAL[0] else 0)])
    with ThreadPoolExecutor(procs) as ex:
        outs = list(ex.map(lambda j: subprocess.run(j, capture_output=True, text=True, check=True).stdout, jobs))
    rows = [json.loads(line) for o in outs for line in o.splitlines()]
    rows.sort(key=lambda r: (r['base'], r['d'], r['sigma_milli'], r['index']))
    (out / 'instances.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in rows))
    cal = [r for r in rows if r['base'] == CAL[0]]; ev = [r for r in rows if r['base'] == EVAL[0]]
    summary = dict(protocol_sha256=hashlib.sha256((HERE / 'PROTOCOL.md').read_bytes()).hexdigest(),
                   source_sha256=hashlib.sha256((HERE / 'jlaw.cpp').read_bytes()).hexdigest(),
                   driver_sha256=hashlib.sha256(Path(__file__).read_bytes()).hexdigest(),
                   reference_multiplier=REF, cells={}, pooled={})
    idx = sorted({r['index'] for r in ev})
    def cell(rs, d, s): return [r for r in rs if r['d'] == d and r['sigma_milli'] == s]
    pooled = {k: [0.0] * len(idx) for k in ['prophet', 'ref', 'ref_b', 'best1', 'best2', 'best4', 'gap1', 'gap2', 'gap4', 'room1']}
    for d, s in CELLS:
        c, e = cell(cal, d, s), cell(ev, d, s); info = dict(support_over_24=sum(r['support'] > 24 for r in e))
        info['prophet'] = lim([r['prophet'] for r in e]); info['tempered_ref'] = lim([r['tempered_ref'] for r in e])
        info['tempered_ref_b'] = lim([r['tempered_ref_b'] for r in e])
        info['genie_mean_risk_by_packets'] = [statistics.fmean(r['genie_risk'][k] for r in e) for k in range(5)]
        info['all_arms_eval'] = {f'{a}_{m}x': statistics.fmean(r[f'{a}_{m}x'] for r in e) for m in (1, 2, 4) for a in ARMS}
        for m in (1, 2, 4):
            choice = min(ARMS, key=lambda a: statistics.fmean(r[f'{a}_{m}x'] for r in c))
            info[f'best_{m}x'] = dict(arm=choice, calibration=statistics.fmean(r[f'{choice}_{m}x'] for r in c),
                                      **lim([r[f'{choice}_{m}x'] for r in e]))
            info[f'attainable_gap_{m}x'] = lim([r[f'{choice}_{m}x'] - r['tempered_ref'] for r in e])
            for i, r in enumerate(e):
                pooled[f'best{m}'][i] += r[f'{choice}_{m}x'] / 4; pooled[f'gap{m}'][i] += (r[f'{choice}_{m}x'] - r['tempered_ref']) / 4
        for i, r in enumerate(e):
            pooled['prophet'][i] += r['prophet'] / 4; pooled['ref'][i] += r['tempered_ref'] / 4; pooled['ref_b'][i] += r['tempered_ref_b'] / 4
        summary['cells'][f'd{d}_s{s}'] = info
    P = {k: lim(v) for k, v in pooled.items() if k != 'room1'}
    summary['pooled'] = P
    summary['pooled']['bound_headroom_upper95_1x'] = P['best1']['upper975'] - P['prophet']['lower975']
    summary['pooled']['bound_headroom_point_1x'] = P['best1']['mean'] - P['prophet']['mean']
    if summary['pooled']['bound_headroom_upper95_1x'] <= .05:
        decision = 'RETIRE: bound headroom upper limit <= 0.05'
    elif P['gap1']['upper975'] <= .05:
        decision = 'NO CREDIBLE ROOM: attainable gap upper limit <= 0.05 (credibility judgment, not a bound)'
    else:
        decision = 'ROOM NOT EXCLUDED: attainable gap upper limit > 0.05; a candidate for this law is justified'
    summary['decision'] = decision
    (out / 'summary.json').write_text(json.dumps(summary, indent=2))
    brief = dict(pooled=summary['pooled'], decision=decision,
                 cells={k: dict(prophet=v['prophet']['mean'], ref=v['tempered_ref']['mean'], ref_b=v['tempered_ref_b']['mean'],
                                best1=(v['best_1x']['arm'], v['best_1x']['mean']), best4=(v['best_4x']['arm'], v['best_4x']['mean']),
                                gap1=v['attainable_gap_1x']['mean'], genie=v['genie_mean_risk_by_packets'], over24=v['support_over_24'])
                        for k, v in summary['cells'].items()})
    print(json.dumps(brief, indent=1))


if __name__ == '__main__':
    main()
