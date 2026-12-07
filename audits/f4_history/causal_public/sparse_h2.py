"""Public H2: acquisition-policy extensions; imports immutable sparse_pilot.py."""
import argparse,gzip,json,time
from pathlib import Path
import numpy as np
import sparse_pilot as h

POLICIES=('early3','confidence')
METHODS=('beam','exchange','candidate')

class Search(h.Inference):
    """Same objective/cap as H, stronger exchange uses unused budget for additional restarts."""
    def fit(self,t):
        super().fit(t)
        if self.arm!='exchange':return
        # H's conventional exchange sometimes stops with unused evaluation capacity.
        # Continue ordinary coordinate-exchange from additional beam hypotheses.
        pool=list(self.warm)
        if not pool:return
        # Deterministic diversification; nothing from the target scorer.
        for i in range(32):
            if self.evals+h.K*2*h.D>h.CAP:break
            base=np.array(pool[i%len(pool)],dtype=int)
            q=(i*29+int(np.sum(base)))%(2*h.D)
            if q//2 in base//2:continue
            base[i%h.K]=q
            cur=self.single(base)
            pool.append(tuple(sorted(cur)))
        pool=sorted(set(pool),key=self.score)[:36]
        self.warm=pool[:12];self.set_models(pool)


def paths(g,t,p):
    xx=[];zz=[]
    for s in range(t,min(h.H,t+8)):
        xx.append(g['xs'][s,p]);zz.append(g['xs'][s,1-p]);p^=int(g['toggles'][s])
    return np.array(xx),np.array(zz)


def choose(inf,policy,f,g,t,p,b,seen,suc,change):
    if b<2:return None
    X,Z=paths(g,t,p);C=inf.C
    discount=(.875 if f==2 else .94)**np.arange(len(X))
    var=np.einsum('ij,jk,ik->i',Z,C,Z)
    a=inf.probabilities(X);z=inf.probabilities(Z)
    risk=lambda p:np.minimum(p,1-p)
    forecast_risk=float(discount@risk(a)/discount.sum())
    if policy=='early3':
        buy=suc<3
    else:
        if f!=2:
            buy=(suc<2 and t<4) or forecast_risk>.16
        else:
            if t<8 and b<=4 and not change:return None
            buy=(suc<1 and t<4) or forecast_risk>.20 or change
    if not buy:return None
    best=(-float('inf'),None)
    for q in range(h.Q):
        P=g['probes'][t,q];U=C@P.T
        C2=C-U@np.linalg.solve(.04*np.eye(h.R)+P@U,U.T)
        after=np.einsum('ij,jk,ik->i',Z,C2,Z)
        gain=np.clip(1-np.sqrt(np.maximum(after,0)/np.maximum(var,1e-12)),0,1)
        success=1. if q in seen else .75
        # Same forecast-based acquisition rule for every inference algorithm.
        v=float(discount@(success*gain*.5+risk(a)-risk(z)))
        if v>best[0]:best=(v,q)
    return best[1]


def run(f,c,j,method,policy):
    full=h.generator(f,c,j)
    # Pass only public arrays to the policy. The world/tape stay here.
    public={k:full[k] for k in ('xs','probes','toggles')}
    p=full['bank'];b=8;last=0.;suc=0;inf=Search(f,method);rows=[]
    change=False
    for t in range(h.H):
        start=p;m,o,last=h.observations(full,t,p,c,last)
        # Evidence-only residual; never read switch flag in the policy.
        if t>0 and o[2] is not None:
            x=public['xs'][t,p];pred=float(x@inf.mu);sd=float(np.sqrt(4+x@inf.C@x))
            change=abs(o[2]-pred)>3*sd
        else:change=False
        inf.packet(t,public['xs'][t,p],m,o);inf.fit(t);seen=set();paid=[];maxeval=inf.evals
        while len(paid)<2:
            q=choose(inf,policy,f,public,t,p,b,seen,suc,change)
            if q is None:break
            assert 0<=q<h.Q and b>=2
            erased=q not in seen and full['erasure'][t,q]<.25;seen.add(q);b-=2;p^=1
            reply=None if erased else (public['probes'][t,q]@full['w'][t]+.2*full['noise'][t,q]).tolist()
            paid.append([q,reply])
            if reply is not None:
                suc+=1;inf.add(t,public['probes'][t,q],reply,.2);inf.fit(t);maxeval=max(maxeval,inf.evals)
        pr=float(inf.probabilities(public['xs'][t,p])[0]);a=1 if pr>=.5 else 2
        truth=1 if public['xs'][t,p]@full['w'][t]>=0 else 2;loss=0 if a==truth else 10
        p^=int(public['toggles'][t]);assert maxeval<=h.CAP,(method,maxeval)
        rows.append(dict(f=f,c=c,j=j,arm=method+'_'+policy,t=t,start=start,obs=o,paid=paid,action=a,end=p,budget=b,loss=loss,prob=pr,fit_evals=maxeval))
    return rows


def main():
    ap=argparse.ArgumentParser();ap.add_argument('family',type=int,choices=range(3));ap.add_argument('out',type=Path);args=ap.parse_args();f=args.family;out=args.out;out.mkdir(parents=True,exist_ok=True)
    path=out/f'h2_{f}.jsonl.gz';assert not path.exists();res={};t0=time.monotonic()
    with gzip.open(path,'xt') as stream:
        for c in range(4):
            for j in range(h.SEEDS):
                for policy in POLICIES:
                    for method in METHODS:
                        for r in run(f,c,j,method,policy):
                            stream.write(json.dumps(r,separators=(',',':'))+'\n')
                            s=res.setdefault(r['arm'],[0,0,0,0,0,0]);s[0]+=r['loss']+2*len(r['paid']);s[1]+=r['loss']>0;s[2]+=r['action']!=0;s[3]+=1;s[4]+=r['fit_evals'];s[5]+=len(r['paid'])
            print('H2 family',f,'cell',c,'elapsed',round(time.monotonic()-t0,1),flush=True)
    result={a:dict(cost=v[0]/(10*v[3]),wrong=v[1]/v[3],coverage=v[2]/v[3],n=v[3],fit_evals=v[4],attempts=v[5]) for a,v in res.items()}
    (out/f'h2_{f}_summary.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))
if __name__=='__main__':main()
