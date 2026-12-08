#!/usr/bin/env python3
"""Falsifier analysis for K0J: joins the committed run1/instances.jsonl with the falsifier's
extra arms, fixed-k costs and convergence diagnostics (all produced by k0j_falsify.cpp)."""
import json, math, statistics as st
from pathlib import Path
HERE = Path(__file__).resolve().parent
Z = 1.959963984540054
CELLS = [(128, 200), (128, 400), (256, 200), (256, 400)]
def lim(v):
    m = st.fmean(v); se = st.stdev(v) / math.sqrt(len(v)); return dict(n=len(v), mean=round(m, 5), se=round(se, 5), lower975=round(m - Z * se, 5), upper975=round(m + Z * se, 5))
def load(p): return [json.loads(l) for l in open(p)]
com = {(r['base'], r['d'], r['sigma_milli'], r['index']): r for r in load(HERE.parent / 'cycle_k0j' / 'run1' / 'instances.jsonl')}
arms = {(r['base'], r['d'], r['sigma_milli'], r['index']): r for r in load(HERE / 'k0j_arms_instances.jsonl')}
fk = {(r['base'], r['d'], r['sigma_milli'], r['index']): r for r in load(HERE / 'k0j_fixedk_instances.jsonl')}
diag = load(HERE / 'k0j_diag_instances.jsonl')
COMMITTED = ['gibbs1', 'gibbs2', 'gibbs4', 'amp3', 'amp5', 'amp10', 'lasso2', 'lasso4', 'lasso8', 'lasso16']
EXTRA = ['anneal5_c1', 'anneal5_c2', 'anneal20_c1', 'anneal20_c2', 'pt3', 'pt5']
rep = dict(cells={}, pooled={})
pool = {k: [0.0] * 400 for k in ['committed_best1', 'extra_best1', 'ref', 'gap_committed', 'gap_extra', 'extra_minus_committed', 'evalbest_committed1',
                                 'k2', 'k3', 'k4', 'k3_minus_k4', 'k2_minus_k4']}
for d, s in CELLS:
    cal = lambda i: (96000000, d, s, i); ev = lambda i: (97000000, d, s, i); info = {}
    cc = min(COMMITTED, key=lambda a: st.fmean(com[cal(i)][a + '_1x'] for i in range(100)))
    ce = min(EXTRA, key=lambda a: st.fmean(arms[cal(i)][a + '_1x'] for i in range(100)))
    eb = min(COMMITTED, key=lambda a: st.fmean(com[ev(i)][a + '_1x'] for i in range(400)))
    info['committed_best1'] = dict(arm=cc, **lim([com[ev(i)][cc + '_1x'] for i in range(400)]))
    info['committed_evalbest1_in_sample'] = dict(arm=eb, **lim([com[ev(i)][eb + '_1x'] for i in range(400)]))
    info['extra_best1_selected_on_calibration'] = dict(arm=ce, **lim([arms[ev(i)][ce + '_1x'] for i in range(400)]))
    info['extra_arms_eval_1x'] = {a: round(st.fmean(arms[ev(i)][a + '_1x'] for i in range(400)), 5) for a in EXTRA}
    info['extra_arms_eval_4x'] = {a: round(st.fmean(arms[ev(i)][a + '_4x'] for i in range(400)), 5) for a in EXTRA}
    info['tempered_ref'] = lim([com[ev(i)]['tempered_ref'] for i in range(400)])
    info['gap_committed_best1_minus_ref'] = lim([com[ev(i)][cc + '_1x'] - com[ev(i)]['tempered_ref'] for i in range(400)])
    info['gap_evalbest1_minus_ref'] = lim([com[ev(i)][eb + '_1x'] - com[ev(i)]['tempered_ref'] for i in range(400)])
    info['gap_extra_best1_minus_ref'] = lim([arms[ev(i)][ce + '_1x'] - com[ev(i)]['tempered_ref'] for i in range(400)])
    info['committed_best1_minus_extra_best1'] = lim([com[ev(i)][cc + '_1x'] - arms[ev(i)][ce + '_1x'] for i in range(400)])
    info['fixed_k_cost_200x'] = {f'k{k}': lim([fk[ev(i)][f'k{k}'] for i in range(400)]) for k in (1, 2, 3, 4)}
    info['fixed_k3_minus_k4'] = lim([fk[ev(i)]['k3'] - fk[ev(i)]['k4'] for i in range(400)])
    dg = [r for r in diag if r['d'] == d and r['sigma_milli'] == s]
    info['convergence_first100'] = dict(
        committed_ref=lim([r['committed_ref'] for r in dg]),
        null_500x=lim([r['null_500x']['cost'] for r in dg]), planted_500x=lim([r['planted_500x']['cost'] for r in dg]),
        null_5000x=lim([r['null_5000x']['cost'] for r in dg]), planted_5000x=lim([r['planted_5000x']['cost'] for r in dg]),
        null_minus_planted_5000x=lim([r['null_5000x']['cost'] - r['planted_5000x']['cost'] for r in dg]),
        committed_ref_minus_null_5000x=lim([r['committed_ref'] - r['null_5000x']['cost'] for r in dg]),
        mean_hamming_null_5000x=round(st.fmean(r['null_5000x']['mean_ham'] for r in dg), 3),
        mean_hamming_planted_5000x=round(st.fmean(r['planted_5000x']['mean_ham'] for r in dg), 3),
        truth_outweighs_everything_null_visited=sum(r['null_5000x']['frac_truth'] == 0 and r['lp_truth'] > r['null_5000x']['lse_distinct'] for r in dg))
    for i in range(400):
        pool['committed_best1'][i] += com[ev(i)][cc + '_1x'] / 4; pool['extra_best1'][i] += arms[ev(i)][ce + '_1x'] / 4
        pool['evalbest_committed1'][i] += com[ev(i)][eb + '_1x'] / 4
        pool['ref'][i] += com[ev(i)]['tempered_ref'] / 4
        pool['gap_committed'][i] += (com[ev(i)][cc + '_1x'] - com[ev(i)]['tempered_ref']) / 4
        pool['gap_extra'][i] += (arms[ev(i)][ce + '_1x'] - com[ev(i)]['tempered_ref']) / 4
        pool['extra_minus_committed'][i] += (arms[ev(i)][ce + '_1x'] - com[ev(i)][cc + '_1x']) / 4
        for k in (2, 3, 4): pool[f'k{k}'][i] += fk[ev(i)][f'k{k}'] / 4
        pool['k3_minus_k4'][i] += (fk[ev(i)]['k3'] - fk[ev(i)]['k4']) / 4; pool['k2_minus_k4'][i] += (fk[ev(i)]['k2'] - fk[ev(i)]['k4']) / 4
    rep['cells'][f'd{d}_s{s}'] = info
rep['pooled'] = {k: lim(v) for k, v in pool.items()}
dgp = {}
for r in diag: dgp.setdefault(r['index'], []).append(r)
rep['pooled']['convergence_first100'] = {k: lim([st.fmean(f(r) for r in rs) for rs in dgp.values() if len(rs) == 4]) for k, f in dict(
    committed_ref_minus_null_5000x=lambda r: r['committed_ref'] - r['null_5000x']['cost'],
    null_minus_planted_5000x=lambda r: r['null_5000x']['cost'] - r['planted_5000x']['cost'],
    null_500x_minus_null_5000x=lambda r: r['null_500x']['cost'] - r['null_5000x']['cost']).items()}
(HERE / 'k0j_falsifier_summary.json').write_text(json.dumps(rep, indent=1))
brief = dict(pooled=rep['pooled'], cells={c: {k: v for k, v in i.items() if k != 'convergence_first100'} for c, i in rep['cells'].items()})
print(json.dumps(brief, indent=1))
