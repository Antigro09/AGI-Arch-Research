"""CG H public sparse actuator screen; requires NumPy and SciPy."""
import argparse,gzip,itertools,json,math,time
from pathlib import Path
import numpy as np
from scipy.special import ndtr
D,K,H,Q,R=64,5,16,4,12
A=1/math.sqrt(K);CAP=32000;SEEDS=8
FAMILIES=('persistent','transfer','switch');MODES=('fresh','stale','conflict','missing')
CONTROLS=('ridge','omp','beam','exchange','early','single0','single2','independent','passive','always')
NEW=('candidate','no_probe','masked','reset')
def seed(f,c,j):return 972313+f*1000003+c*10007+j*131
def generator(f,c,j):
    rng=np.random.default_rng(seed(f,c,j))
    def law():
        w=np.zeros(D);w[rng.choice(D,K,replace=False)]=A*rng.choice([-1,1],K);return w
    xs=rng.normal(size=(H,2,D));probes=rng.normal(size=(H,Q,R,D))
    if f==1:xs[:H//2,:,D//2:]*=.35;xs[H//2:,:,:D//2]*=.35
    toggles=rng.integers(0,2,H);bank=int(rng.integers(0,2));ww=[];switches=[];w=law()
    for t in range(H):
        changed=t>0 and f==2 and rng.random()<.125
        if changed:w=law()
        ww.append(w.copy());switches.append(bool(changed))
    return dict(xs=xs,probes=probes,toggles=toggles,bank=bank,w=np.array(ww),switches=switches,shared=rng.normal(size=H),ind=rng.normal(size=H),conf=rng.normal(size=(H,2)),erasure=rng.random((H,Q)),noise=rng.normal(size=(H,Q,R)))
def observations(g,t,p,c,last):
    m=MODES[(t+c)%4];y=g['xs'][t,p]@g['w'][t]
    if m=='fresh':s=float(y+1.4*g['shared'][t]+(2.5 if c==3 and t>=8 else 0));o=[s,s,float(y+2*g['ind'][t])];last=s
    elif m=='stale':o=[last,last,float(y+2*g['ind'][t])]
    elif m=='conflict':o=[float(g['conf'][t,0]),float(g['conf'][t,1]),float(y+2*g['ind'][t])]
    else:o=[None,None,None]
    return m,o,last
class Inference:
    def __init__(self,f,arm):self.f=f;self.arm=arm;self.rows=[];self.warm=[];self.evals=0
    def add(self,t,x,y,s):self.rows.append((t,np.atleast_2d(x).copy(),np.atleast_1d(y).copy(),s))
    def reset(self):self.rows=[];self.warm=[]
    def packet(self,t,x,m,o):
        if m=='fresh' and self.arm!='single2':
            s=1.4*(1+max(0,abs(o[0]-o[2])-3)/3) if self.arm!='single0' else 1.4;self.add(t,x,o[0],s)
            if self.arm=='independent':self.add(t,x,o[1],s)
        if m!='missing' and self.arm!='single0':self.add(t,x,o[2],2.)
    def fit(self,t):
        self.evals=0
        if self.rows:
            scale=lambda ti,s:(.70**((t-ti)/2) if self.f==2 else 1)/s
            X=np.concatenate([x*scale(ti,s) for ti,x,y,s in self.rows]);Y=np.concatenate([y*scale(ti,s) for ti,x,y,s in self.rows]);G=X.T@X;h=X.T@Y
        else:G=np.zeros((D,D));h=np.zeros(D)
        self.C=np.linalg.inv(G+D*np.eye(D));self.mu=self.C@h;self.models=None
        if self.arm in ('ridge','passive','always'):return
        idx=np.arange(2*D)//2;sg=2*(np.arange(2*D)%2)-1;self.M=(G*A*A)[idx[:,None],idx[None,:]]*sg[:,None]*sg[None,:];self.u=np.diag(self.M)-2*h[idx]*A*sg
        if self.arm=='omp':
            active=[];v=np.zeros(D)
            for _ in range(K):
                corr=h-G@v;corr[active]=0;q=int(np.argmax(abs(corr)));active.append(q);v[active]=np.linalg.solve(G[np.ix_(active,active)]+.001*np.eye(len(active)),h[active])
            self.set_models([[2*i+int(v[i]>=0) for i in active]]);return
        mode='candidate' if self.arm in NEW else self.arm
        initial=self.beam(36 if mode=='beam' else 12)
        pool=sorted(set([tuple(sorted(x)) for x in initial]+self.warm),key=self.score)
        if mode in ('exchange','candidate'):
            for state in pool[:12 if mode=='exchange' else 6]:
                cur=np.array(state,dtype=int)
                for _ in range(3):
                    if self.evals+K*2*D>CAP:break
                    z=self.single(cur);pool.append(tuple(sorted(z)))
                    if self.score(z)+1e-9<self.score(cur):cur=z;continue
                    if mode=='candidate' and self.evals+10*(2*D+12*12)<=CAP:
                        z=self.double(cur);pool.append(tuple(sorted(z)))
                        if self.score(z)+1e-9<self.score(cur):cur=z;continue
                    break
        pool=sorted(set(pool),key=self.score)[:36];self.warm=pool[:12];self.set_models(pool)
    def score(self,ids):
        z=np.asarray(ids,dtype=int);return float(self.u[z].sum()+2*np.triu(self.M[np.ix_(z,z)],1).sum())
    def beam(self,width):
        B=np.empty((1,0),dtype=int);costs=np.zeros(1)
        for depth in range(K):
            val=costs[:,None]+self.u[None,:]
            if depth:
                val+=2*self.M[B].sum(axis=1)
                for k in range(depth):
                    ix=2*(B[:,k]//2);val[np.arange(len(B)),ix]=np.inf;val[np.arange(len(B)),ix+1]=np.inf
            self.evals+=val.size;flat=val.ravel();n=min(len(flat),width*max(4,depth+1));best=np.argpartition(flat,n-1)[:n];best=best[np.argsort(flat[best],kind='stable')];out=[];cs=[];seen=set()
            for b in best:
                i,q=divmod(int(b),2*D);st=tuple(sorted([*B[i],q]))
                if not np.isfinite(flat[b]) or st in seen:continue
                out.append(st);cs.append(flat[b]);seen.add(st)
                if len(out)>=width:break
            B=np.array(out,dtype=int);costs=np.array(cs)
        return B
    def single(self,cur):
        best=self.score(cur);out=cur
        for i in range(K):
            left=np.delete(cur,i);v=self.u+2*self.M[left].sum(axis=0);self.evals+=len(v);v[2*(left//2)]=np.inf;v[2*(left//2)+1]=np.inf;q=int(np.argmin(v));z=np.append(left,q);s=self.score(z)
            if s<best:best=s;out=z
        return out
    def double(self,cur):
        best=self.score(cur);out=cur
        for i,j in itertools.combinations(range(K),2):
            left=np.delete(cur,[i,j]);v=self.u+2*self.M[left].sum(axis=0);v[2*(left//2)]=np.inf;v[2*(left//2)+1]=np.inf;top=np.argpartition(v,11)[:12];s=v[top,None]+v[None,top]+2*self.M[np.ix_(top,top)];s[(top[:,None]//2)==(top[None,:]//2)]=np.inf;self.evals+=len(v)+s.size;a,b=np.unravel_index(np.argmin(s),s.shape);z=np.r_[left,top[a],top[b]];sc=self.score(z)
            if sc<best:best=sc;out=z
        return out
    def set_models(self,states):
        Z=np.array(states,dtype=int);V=np.zeros((len(Z),D));V[np.arange(len(Z))[:,None],Z//2]=A*(2*(Z%2)-1);scores=np.array([self.score(z) for z in Z]);w=np.exp(-.5*np.minimum(scores-scores.min(),100));self.models=(V,w/w.sum())
    def probabilities(self,X):
        X=np.atleast_2d(X);mu=X@self.mu;v=np.einsum('ij,jk,ik->i',X,self.C,X);p=ndtr(mu/np.sqrt(np.maximum(v,1e-12)))
        if self.models is not None:
            V,w=self.models;p=.9*((X@V.T>=0)@w)+.1*p
        return p
def plan(inf,p,b,t,xs,probes,toggles,seen,arm):
    if b<2 or arm in ('passive','no_probe'):return None
    if arm in ('early','always'):return 0 if t<4 and 0 not in seen else None
    h=min(H,t+8);bank=p;paths=[];flipped=[]
    for s in range(t,h):paths.append(xs[s,bank]);flipped.append(xs[s,1-bank]);bank^=int(toggles[s])
    X=np.array(paths);Z=np.array(flipped);risk=lambda P:np.minimum(P,1-P);curr=risk(inf.probabilities(X));alt=risk(inf.probabilities(Z));v=np.einsum('ij,jk,ik->i',Z,inf.C,Z);discount=(.875 if inf.f==2 else .94)**np.arange(h-t);best=(-1,None)
    for q in range(Q):
        P=probes[t,q];C=inf.C;U=C@P.T;C2=C-U@np.linalg.solve(.04*np.eye(R)+P@U,U.T);v2=np.einsum('ij,jk,ik->i',Z,C2,Z);red=np.clip(1-np.sqrt(np.maximum(v2,0)/np.maximum(v,1e-12)),0,1);fail=0 if q in seen else .25;score=float(discount@(curr-alt+(1-fail)*alt*red))-.2
        if inf.f==2 and b<=4 and H-t>6:score-=.12
        if score>best[0]:best=(score,q)
    return best[1] if best[0]>0 else None
def run(f,c,j,arm,forced=None):
    g=generator(f,c,j);p=g['bank'];b=8;last=0.;inf=Inference(f,arm);records=[]
    for t in range(H):
        if arm=='reset' and g['switches'][t]:inf.reset()
        start=p;m,o,last=observations(g,t,p,c,last);inf.packet(t,g['xs'][t,p],m,o);inf.fit(t);seen=set();paid=[];maxeval=inf.evals
        while len(paid)<2:
            q=(forced[t][len(paid)] if len(paid)<len(forced[t]) else None) if forced is not None else plan(inf,p,b,t,g['xs'],g['probes'],g['toggles'],seen,arm)
            if q is None:break
            assert 0<=q<Q and b>=2;erased=q not in seen and g['erasure'][t,q]<.25;seen.add(q);b-=2;p^=1;reply=None if erased else (g['probes'][t,q]@g['w'][t]+.2*g['noise'][t,q]).tolist();paid.append([q,reply])
            if reply is not None and arm!='masked':inf.add(t,g['probes'][t,q],reply,.2);inf.fit(t);maxeval=max(maxeval,inf.evals)
        pr=float(inf.probabilities(g['xs'][t,p])[0]);a=0 if arm in ('passive','always') else (1 if pr>=.5 else 2);truth=1 if g['xs'][t,p]@g['w'][t]>=0 else 2;loss=0 if a==truth else 5 if a==0 else 10;p^=int(g['toggles'][t]);assert maxeval<=CAP,(arm,maxeval)
        records.append(dict(f=f,c=c,j=j,arm=arm,t=t,start=start,obs=o,paid=paid,action=a,end=p,budget=b,loss=loss,prob=pr,fit_evals=maxeval))
    return records
def family(f,out,stage):
    names=CONTROLS if stage=='controls' else NEW;path=Path(out)/f'{stage}_{f}.jsonl.gz';results={};t0=time.monotonic()
    with gzip.open(path,'xt') as stream:
        for c in range(4):
            for j in range(SEEDS):
                candidate=None
                for a in names:
                    forced=[[q for q,_ in z['paid']] for z in candidate] if a=='masked' else None;rows=run(f,c,j,a,forced)
                    if a=='candidate':candidate=rows
                    for r in rows:stream.write(json.dumps(r,separators=(',',':'))+'\n')
                    s=results.setdefault(a,[0,0,0,0,0]);s[0]+=sum(r['loss']+2*len(r['paid']) for r in rows);s[1]+=sum(r['loss']>0 for r in rows);s[2]+=sum(r['action']!=0 for r in rows);s[3]+=len(rows);s[4]+=sum(r['fit_evals'] for r in rows)
            print('family',f,stage,'cell',c,'elapsed',round(time.monotonic()-t0,1),flush=True)
    result={a:dict(cost=v[0]/(10*v[3]),wrong=v[1]/v[3],coverage=v[2]/v[3],n=v[3],fit_evals=v[4]) for a,v in results.items()};(Path(out)/f'{stage}_{f}_summary.json').write_text(json.dumps(result,indent=2)+'\n');return result
if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('stage',choices=['controls','candidate']);ap.add_argument('output',type=Path);ap.add_argument('family',type=int,choices=range(3));a=ap.parse_args();a.output.mkdir(parents=True,exist_ok=True);assert not (a.output/f'{a.stage}_{a.family}.jsonl.gz').exists();print(json.dumps(family(a.family,a.output,a.stage),indent=2))
