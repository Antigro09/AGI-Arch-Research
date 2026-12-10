# POST-HOC diagnostic, written after the phase-0 results were seen. Not preregistered; decides nothing.
# Expected number of runs with a final old-task floor above verification accuracy if the floors are
# correct and audit and verification images share one distribution (accuracy set to the pooled rate).
# Simulated runs are treated as independent; the real runs share one pool per task, so events cluster.
# Run from continual/: ../.venv-continual/bin/python -I results/phase0/posthoc/verify_check_simulation.py

import sys, json, numpy as np
sys.path.insert(0,'.')
import summarize_phase0 as S
from gate import clopper_pearson_lb
rng=np.random.default_rng(0)
for b,(name,T) in S.BENCHMARKS.items():
    d=0.05/(T*(T+1)//2); lb=np.array([clopper_pearson_lb(k,600,d) for k in range(601)])
    exp=0; obs=0; details=[]
    for s in S.SEEDS:
        r=json.load(open(f'results/phase0/{S.ARMS["variant"]}/{b}/s{s}.json'))
        oc=S.final_counts(r,'variant',b); ver=r['arm_extra']['verify_acc'][-1]
        any_sim=np.zeros(20000,bool); hit=False
        for j in range(T-1):
            nv=ver['n'][str(j)]; va=ver['acc'][str(j)]; k=int(oc[j].sum())
            p=(k+va*nv)/(600+nv)
            ka=rng.binomial(600,p,20000); kv=rng.binomial(nv,p,20000)
            any_sim |= lb[ka] > kv/nv
            if lb[k]>va: hit=True; details.append((s,j,round(100*lb[k],2),round(100*va,2),nv,round(100*k/600,2)))
        exp+=any_sim.mean(); obs+=hit
    print(name,'observed',obs,'expected under correct floors and equal distributions',round(exp,2))
    for x in details: print('  seed,task,floor,verify,n_verify,audit',x)
