"""Independent Python source-corpus, exogenous tape, posterior, ledger and paired-score replay for public F."""
import csv, hashlib, itertools, json, math, pathlib, sys
import numpy as np
ROOT=pathlib.Path(sys.argv[1]); N=16; T=24; Q=8; H=112
NAMES=['joint','single_common','single_independent','independent_copy','passive','always','composition_budget','mixture_budget','mixture_adaptive','deferred_control','candidate','no_probe']
FAMILIES=['persistent','transfer','switch']; CELLS=['fresh','stale','conflict','missing']; MASK=(1<<64)-1
class Random:
    def __init__(self,s): self.s=s
    def integer(self):
        self.s=(self.s+0x9e3779b97f4a7c15)&MASK
        z=self.s
        z=((z^(z>>30))*0xbf58476d1ce4e5b9)&MASK
        z=((z^(z>>27))*0x94d049bb133111eb)&MASK
        return z^(z>>31)
    def pick(self,n): return self.integer()%n
    def uniform(self): return (self.integer()>>11)/2**53
    def normal(self): return math.sqrt(-2*math.log(max(self.uniform(),1e-15)))*math.cos(2*math.pi*self.uniform())
    def shuffle(self,x):
        for i in reversed(range(1,len(x))):
            j=self.pick(i+1);x[i],x[j]=x[j],x[i]

def sigmoid(x): return 1/(1+np.exp(-x/.20))
def source():
    r=Random(0xF4C0A57A1); clean=np.zeros((3,4,N)); grid=np.arange(N); u=(2*(grid%4)-3)/3;v=(2*(grid//4)-3)/3
    design=np.stack([u,v,u*v,np.sin(1.7*u),np.cos(2.1*v),np.tanh(1.8*(u+v))],axis=-1)
    for p,k in itertools.product(range(3),range(4)):
        a=design @ np.array([r.normal() for _ in range(6)]);clean[p,k]=(a-a.mean())/a.std()
    table=np.loadtxt(ROOT/'source.tsv'); ix=0; error=0.; learned={}
    for p,q in [(0,-1),(1,-1),(2,-1),(0,1),(0,2),(1,2)]:
        for k in range(4):
            for l in (range(4) if q>=0 else [-1]):
                true=clean[p,k]+(clean[q,l] if q>=0 else 0)
                y=[]
                for j,x in itertools.product(range(6),range(N)):
                    row=table[ix];ix+=1
                    assert tuple(row[:6])==(p,k,q,l,j,x)
                    expected=true[x]+.08*r.normal();error=max(error,abs(expected-row[6]));assert abs(expected-row[6])<2e-12
                    y.append(row[6])
                learned[p,k,q,l]=np.asarray(y).reshape(6,N).mean(0)
    assert ix==len(table)==5760
    triples=[learned[0,a,-1,-1]+learned[1,b,-1,-1]+learned[2,c,-1,-1] for a,b,c in itertools.product(range(4),repeat=3)]
    pairs=[learned[p,k,q,l] for p,q in [(0,1),(0,2),(1,2)] for k,l in itertools.product(range(4),repeat=2)]
    return clean,np.array(triples+pairs),error

def law(r,clean):
    k=[r.pick(4) for _ in range(3)]; a=np.array([.75+.5*r.uniform() for _ in range(3)]); b=np.array([-.2+.4*r.uniform() for _ in range(3)])
    w=clean[np.arange(3),k]; return a@w+b@np.array([w[0]*w[1],w[0]*w[2],w[1]*w[2]])

def fixture(f,c,j,clean):
    r=Random(0xF4C0B91D7+1000003*f+1009*c+17*j); cat=list(range(N));r.shuffle(cat);menu=cat[:8];r.shuffle(cat)
    bank=r.pick(2);last=r.pick(2);y=law(r,clean); tape=[]
    for t in range(T):
        off=8*(f==1 and t>=12); task=[cat[off+r.pick(8)] for _ in range(2)];flip=r.pick(2)
        common,indep,orient=[r.uniform() for _ in range(3)]; er=np.array([r.uniform() for _ in range(Q)]); rep=np.array([r.uniform() for _ in range(2*Q)]).reshape(2,Q)
        tape.append((task,flip,y.copy(),common,indep,orient,er,rep)); reset=r.pick(12);new=law(r,clean)
        if f==2 and reset==0:y=new
    return bank,last,menu,tape

def replay():
    clean,hyps,source_error=source(); signs=hyps>=0; probs=sigmoid(hyps)
    mixture=np.array([.8/64]*64+[.2/48]*48); comp=np.array([1/64]*64+[0.]*48)
    episodes=np.zeros((3,4,16,len(NAMES),3)); ops=np.zeros((3,len(NAMES),3),np.int64); totals={'decisions':0,'episodes':0,'attempts':0,'erasures':0,'paid_units':0,'posterior_actions':0,'source_rows':5760,'source_max_abs_error':source_error,'ties_within_tolerance':0}
    for f in range(3):
        traces=np.loadtxt(ROOT/f'traces_{f}.tsv',dtype=np.int64).reshape(4,16,len(NAMES),T,22)
        rec=np.loadtxt(ROOT/f'episodes_{f}.tsv').reshape(4,16,len(NAMES),12)
        for c,j in itertools.product(range(4),range(16)):
            initial,last0,menu,tape=fixture(f,c,j,clean)
            for arm in range(len(NAMES)):
                prior=comp if arm==6 else mixture; posterior=prior.copy(); bank=initial;last=last0;budget=8;tot=np.zeros(3);attempts=0;erasures=0
                for t,(task,flip,y,common,indep,orient,erase,reply) in enumerate(tape):
                    row=traces[c,j,arm,t];assert tuple(row[:7])==(f,c,j,arm,t,bank,task[bank])
                    if t and f==2:posterior=(11*posterior+prior)/12
                    truth=int(y[task[bank]]>=0); a=b=d=-1
                    if c!=3:
                        d=truth if indep<.65 else 1-truth
                        if c==0:
                            a=b=truth if common<(.5 if f==2 and t>=12 else .7) else 1-truth;last=a
                        elif c==1:a=b=last
                        else:a=int(orient>=.5);b=1-a;last=a
                    assert tuple(row[7:10])==(a,b,d)
                    s=signs[:,task[bank]]
                    if c==0 and arm!=2:
                        posterior*=np.where(s==a,.7,.3)
                        if arm==3:posterior*=np.where(s==b,.7,.3)
                    if arm!=1 and d>=0:posterior*=np.where(s==d,.65,.35)
                    posterior/=posterior.sum()
                    n=int(row[10]);assert 0<=n<=2 and budget>=2*n
                    if arm in (4,11):assert n==0
                    for k in range(n):
                        q,r=map(int,row[11+2*k:13+2*k]);assert 0<=q<Q
                        erased=not(k==1 and q==row[11]) and erase[q]<.25
                        want=-1 if erased else int(reply[k,q]<sigmoid(y[menu[q]]));assert r==want
                        if erased:erasures+=1
                        else:
                            pr=probs[:,menu[q]];posterior*=pr if r==1 else 1-pr;posterior/=posterior.sum()
                        budget-=2;bank^=1;attempts+=1
                    for k in range(n,2):assert tuple(row[11+2*k:13+2*k])==(-1,-1)
                    assert bank==row[15] and budget==row[21]
                    a=int(row[16]);x=task[bank];p=float(posterior@signs[:,x]);expected=0 if arm==4 and 1e-11<p<1-1e-11 else 1 if p>=.5 else 2
                    if a!=expected:
                        assert arm!=4 and abs(p-.5)<1e-10,(f,c,j,arm,t,p,a,expected);totals['ties_within_tolerance']+=1
                    truth=int(y[x]>=0);loss=5 if a==0 else 10*int((a==1)!=bool(truth));cost=2*n+loss;quality=int(loss==0);coverage=int(a!=0)
                    assert tuple(row[17:21])==(truth,cost,quality,coverage)
                    tot+=np.array([cost/10,quality,coverage]);bank^=flip
                    totals['decisions']+=1;totals['posterior_actions']+=1
                expected=tot/T;assert np.allclose(expected,rec[c,j,arm,4:7],atol=1e-12,rtol=0);assert tuple(rec[c,j,arm,7:9])==(attempts,erasures)
                episodes[f,c,j,arm]=expected;ops[f,arm]+=rec[c,j,arm,9:12].astype(np.int64);totals['episodes']+=1;totals['attempts']+=attempts;totals['erasures']+=erasures;totals['paid_units']+=2*attempts
    return episodes,ops,totals

def main():
    a,ops,totals=replay(); rng=np.random.default_rng(0xF4C0E1); controls=list(range(10)); cnd=10; comparisons=[]
    # Simultaneous descriptive paired cluster max-t intervals. A layout is a 24-tick cluster;
    # resample within each of the 4 sensor cells, independently across families.
    diffs=np.stack([a[:,:,:,k,:]-a[:,:,:,cnd,:] for k in controls],axis=3);diffs[...,1:]*=-1
    point=diffs.mean((1,2)); reps=np.empty((5000,3,len(controls),3));
    for i in range(len(reps)):
        inds=rng.integers(0,16,(3,4,16));sample=np.stack([np.stack([diffs[f,c,inds[f,c]] for c in range(4)]) for f in range(3)]);reps[i]=sample.mean((1,2))
    se=reps.std(0,ddof=1);den=np.where(se>1e-14,se,1.);max_t=np.max(np.abs((reps-point)/den),axis=(1,2,3));crit=float(np.quantile(max_t,.95,method='higher'));lo=point-crit*se;hi=point+crit*se
    for f,k in itertools.product(range(3),controls):
        low=lo[f,k].tolist();comparisons.append({'family':FAMILIES[f],'control':NAMES[k],'benefit':point[f,k].tolist(),'lower':low,'upper':hi[f,k].tolist(),'passes':all(x>y for x,y in zip(low,[.05,-.01,-.01]))})
    mean=a.mean((1,2));strongest=[]
    for f in range(3):
        k=int(np.argmin(mean[f,:10,0])); strongest.append({'family':FAMILIES[f],'control':NAMES[k],'control_metrics':mean[f,k].tolist(),'candidate_metrics':mean[f,cnd].tolist(),'benefit':point[f,k].tolist(),'lower':lo[f,k].tolist(),'upper':hi[f,k].tolist()})
    summary={'status':'PUBLIC_SCREEN_REPLAY_PASS_NOT_F4_PASS','metrics':['normalized_cost','quality','coverage'],'totals':totals,'source_models':112,'layouts_per_family_cell':16,'arms':NAMES,'means':{FAMILIES[f]:{NAMES[k]:mean[f,k].tolist() for k in range(len(NAMES))} for f in range(3)},'operation_counts':{FAMILIES[f]:{NAMES[k]:ops[f,k].tolist() for k in range(len(NAMES))} for f in range(3)},'operation_count_order':['proposals','posterior_updates_during_planning_or_probes','marginals'],'bootstrap':{'replicates':5000,'seed':0xF4C0E1,'critical_max_abs_standardized_deviation':crit,'scope':'descriptive public only, paired within family/cell'},'strongest':strongest,'comparisons':comparisons,'joint_passes':sum(x['passes'] for x in comparisons),'comparison_count':len(comparisons),'limitations':['Independent posterior terminal and score replay, not independent recomputation of planner argmin.','Fitted finite library misspecified versus continuous target scales and interactions.','Forecast uses single marginal future reports rather than full joint histories.','Mask/history corruption diagnostics not run in this negative screen.','No Lean, D1, D2, or holdout.'],'sha256':{p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted(ROOT.glob('*.tsv'))}}
    pathlib.Path(sys.argv[2]).write_text(json.dumps(summary,indent=2)+'\n');print(json.dumps({k:summary[k] for k in ('status','totals','strongest','joint_passes','comparison_count')},indent=2))
if __name__=='__main__':main()
