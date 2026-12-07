"""Independent public trace/accounting and paired development metric replay (no policy import)."""
import argparse,collections,gzip,hashlib,itertools,json,math
from pathlib import Path
import numpy as np

F=('persistent','transfer','switch');D=64;T=16;S=8

def generate(f,c,j):
    # Separate implementation of the declared exogenous tape. NumPy RNG is pinned by environment.
    r=np.random.default_rng(972313+1000003*f+10007*c+131*j)
    tasks=r.standard_normal((T,2,D));query=r.standard_normal((T,4,12,D))
    if f==1:
        tasks[:8,:,32:]=tasks[:8,:,32:]*.35;tasks[8:,:,:32]=tasks[8:,:,:32]*.35
    flips=r.integers(0,2,T);first=int(r.integers(0,2));law=[];changes=[]
    def draw():
        values=r.choice([-1,1],5);indices=r.choice(64,5,replace=False);return dict(zip(indices,values/math.sqrt(5)))
    w=draw()
    for t in range(T):
        change=t>0 and f==2 and r.random()<.125
        if change:w=draw()
        law.append(w.copy());changes.append(bool(change))
    return tasks,query,flips,first,law,changes,r.standard_normal(T),r.standard_normal(T),r.standard_normal((T,2)),r.random((T,4)),r.standard_normal((T,4,12))

def evaluate(x,w):return math.fsum(float(x[k])*float(v) for k,v in w.items())
def equal(a,b):
    if a is None or b is None:return a is b
    return math.isclose(float(a),float(b),rel_tol=1e-10,abs_tol=1e-10)

def smoke():
    # Exact small disclosed-model posterior: 8 choose 2 * 4 signed laws.
    models=[]
    for ii in itertools.combinations(range(8),2):
        for signs in itertools.product((-1,1),repeat=2):
            w=np.zeros(8);w[list(ii)]=np.array(signs)/math.sqrt(2);models.append(w)
    W=np.array(models);x=np.arange(1,9,dtype=float)/4;chosen=W[3]
    # Identical missing observation, same task, opposite mechanism reverses action.
    rival=-chosen;query=np.eye(8);reply=query@chosen
    assert x@chosen != 0 and (x@chosen>0)!=(x@rival>0)
    assert not np.array_equal(query@chosen,query@rival)
    l=-.5*np.sum(((W@query.T-reply)/.20)**2,axis=1);a=np.exp(l-l.max());a/=a.sum()
    b=[]
    for model in models:
        v=1.
        for k in range(8):v*=math.exp(-.5*((model[k]-reply[k])/.20)**2)
        b.append(v)
    b=np.array(b);b/=b.sum();assert np.max(abs(a-b))<1e-12
    p=float(a@(W@x>=0));base=.5;post=min(p,1-p)
    return dict(models=len(W),same_observation=[None,None,None],action_reversal=True,reply_means_distinct=True,posterior_max_error=float(np.max(abs(a-b))),passive_bayes_risk=base,observed_reply_bayes_risk=post,price=.2,scope='Small exact posterior for one realized legal-reply analog, not integrated value or full H planning. Gaussian noise prevents deterministic separation.')

def main(root):
    files=sorted(root.glob('*.jsonl.gz'));assert len(files)==9
    stats=collections.defaultdict(lambda:np.zeros(6));layout=collections.defaultdict(lambda:np.zeros(3));ledgers={};checks=collections.Counter();maxerr=0.;masked={};candidate={};truth_counts=collections.Counter()
    for path in files:
        with gzip.open(path,'rt') as file:
            for line in file:
                z=json.loads(line);f,c,j,t,arm=[z[k] for k in ('f','c','j','t','arm')];key=(f,c,j,arm)
                if t==0:
                    assert key not in ledgers;ledgers[key]=[generate(f,c,j),8,0.,None,0]
                tape,b,last,p,nextt=ledgers[key];X,Q,flip,start,w,changes,shared,ind,conf,erases,noise=tape
                assert t==nextt
                if t==0:p=start
                assert p==z['start'];m=(t+c)%4;y=evaluate(X[t,p],w[t]);o=[None]*3
                if m==0:
                    last=y+1.4*shared[t]+(2.5 if c==3 and t>=8 else 0);o=[last,last,y+2*ind[t]]
                elif m==1:o=[last,last,y+2*ind[t]]
                elif m==2:o=[*conf[t],y+2*ind[t]]
                assert all(equal(a,v) for a,v in zip(o,z['obs'])),(key,t,'obs')
                seen=set();assert len(z['paid'])<=2
                for q,reply in z['paid']:
                    assert isinstance(q,int) and 0<=q<4 and b>=2;erased=q not in seen and erases[t,q]<.25;seen.add(q);b-=2;p=1-p
                    assert erased==(reply is None)
                    if reply is not None:
                        ex=[evaluate(row,w[t])+.2*n for row,n in zip(Q[t,q],noise[t,q])];assert len(reply)==12 and all(equal(a,v) for a,v in zip(ex,reply));maxerr=max(maxerr,max(abs(a-v) for a,v in zip(ex,reply)))
                    checks['attempts']+=1;checks['erasures']+=int(erased);checks['price_units']+=2
                a=z['action'];assert a in (0,1,2) and b==z['budget'];truth=1 if evaluate(X[t,p],w[t])>=0 else 2
                loss=0 if a==truth else 5 if a==0 else 10;assert loss==z['loss'];assert z['end']==(p^int(flip[t]));assert 0<=z['prob']<=1 and 0<=z['fit_evals']<=32000
                if arm not in ('passive','always'):assert a==(1 if z['prob']>=.5 else 2)
                else:assert a==0
                if arm=='candidate':candidate[f,c,j,t]=(z['paid'],z['start'],z['end'],z['budget'])
                if arm=='masked':masked[f,c,j,t]=(z['paid'],z['start'],z['end'],z['budget'])
                v=np.array([loss+2*len(z['paid']),loss>0,a!=0,1,len(z['paid']),z['fit_evals']],dtype=float);stats[f,arm]+=v;layout[f,c,j,arm]+=np.array([v[0]/10,v[1],v[2]])/T
                checks['decisions']+=1;truth_counts[f,truth]+=1;ledgers[key]=[tape,b,last,z['end'],t+1]
    assert candidate==masked and len(candidate)==3*4*S*T
    assert all(v[-1]==T for v in ledgers.values());assert len(ledgers)==3*4*S*20
    controls=('ridge','omp','beam','exchange','early','single0','single2','independent','passive','always','beam_early3','exchange_early3','beam_confidence','exchange_confidence')
    cands=('candidate','candidate_early3','candidate_confidence');out={}
    for f in range(3):
        out[F[f]]={a:dict(cost=float(v[0]/(10*v[3])),wrong=float(v[1]/v[3]),coverage=float(v[2]/v[3]),decisions=int(v[3]),attempts=int(v[4]),fit_evals_sum_of_per_tick_max=int(v[5])) for (ff,a),v in stats.items() if ff==f}
    # Independent, paired cluster max-standardized deviation intervals across families, controls, metrics.
    rng=np.random.default_rng(77181);draw=rng.integers(0,S,(5000,3,4,S));comps={}
    for ca in cands:
        keys=[];values=[];rep=[]
        for f in range(3):
            for ctl in controls:
                d=np.array([[layout[f,c,j,ctl]-layout[f,c,j,ca] for j in range(S)] for c in range(4)])*np.array([1,1,-1])
                rr=np.stack([d[c,draw[:,f,c,:]].mean(axis=1) for c in range(4)],axis=1).mean(axis=1)
                values.extend(d.mean(axis=(0,1)));rep.extend(rr.T);keys.extend((F[f],ctl,m) for m in ('cost','quality','coverage'))
        values=np.array(values);rep=np.array(rep).T;sd=rep.std(axis=0,ddof=1);z=np.zeros_like(rep);nz=sd>1e-12;z[:,nz]=abs(rep[:,nz]-values[nz])/sd[nz];crit=float(np.quantile(z.max(axis=1),.95,method='higher'));rows=[]
        for i in range(0,len(keys),3):
            metrics=[dict(metric=keys[k][2],benefit=float(values[k]),lower=float(values[k]-crit*sd[k]),upper=float(values[k]+crit*sd[k])) for k in range(i,i+3)]
            rows.append(dict(family=keys[i][0],control=keys[i][1],metrics=metrics,clears=all(m['lower']>v for m,v in zip(metrics,(.05,-.01,-.01)))))
        comps[ca]=dict(critical=crit,cleared=sum(r['clears'] for r in rows),total=len(rows),entries=rows)
    headroom={}
    for f in F:
        ctl=min(controls,key=lambda a:out[f][a]['cost']);v=out[f][ctl]['cost'];headroom[f]=dict(control=ctl,baseline=v,oracle_floor=0,point_headroom=v,can_clear_strict_point_margin=v>.05)
    return dict(status='PUBLIC_REPLAY_PASS_NO_CG1_QUALIFICATION',counts=dict(checks),episode_count=len(ledgers),layout_count=96,matched_masked_decisions=len(candidate),max_reply_absolute_error=maxerr,smoke=smoke(),family=out,headroom=headroom,comparisons=comps,limitations='Independent tape, observations, replies, legality, cost, quality, coverage and metrics; not independent planner optimization. Shared declared NumPy RNG. Objective-eval receipt does not measure all compute. No full-class exact planner. No fresh holdout.',sha256={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in files})
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('root',type=Path);a=p.parse_args();res=main(a.root);(a.root/'independent_summary.json').write_text(json.dumps(res,indent=2)+'\n');print(json.dumps({k:v for k,v in res.items() if k not in ('family','comparisons','sha256')},indent=2));print({k:(v['cleared'],v['total']) for k,v in res['comparisons'].items()})
