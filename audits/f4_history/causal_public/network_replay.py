#!/usr/bin/env python3
"""Public C pilot independent generator, GF(2) posterior/scoring replay and statistics.
No import from the C++ implementation. The relaxed graph enumeration is checked
separately by network_bound_replay.cpp. No D1/D2 or new holdout.
"""
import argparse, csv, hashlib, itertools, json, math, random
from collections import Counter, defaultdict
from pathlib import Path

N,T,E,B=18,24,54,8
ARMS=('joint','single','independent','passive','always','greedy','beam','candidate','no_probe','masked')
FAMILIES=('persistent','transfer','switch')
MASK=(1<<64)-1

def source(seed):
    s=seed
    while True:
        s=(s+0x9e3779b97f4a7c15)&MASK
        a=((s^(s>>30))*0xbf58476d1ce4e5b9)&MASK
        b=((a^(a>>27))*0x94d049bb133111eb)&MASK
        yield b^(b>>31)

def layout(f,c,j):
    r=source(0x13f4c3a05+1000003*f+1009*c+17*j)
    def pick(n):return next(r)%n
    def pair():return tuple(sorted((pick(N),pick(N))))
    edges={tuple(sorted((k,(k+1)%N))) for k in range(N)}
    while len(edges)<E:
        a,b=pair()
        if a!=b:edges.add((a,b))
    cat=[]
    while len(cat)<16:
        a,b=pair()
        if a!=b and (a,b) not in cat:cat.append((a,b))
    bank,last=pick(2),pick(2); law=next(r)&((1<<N)-1)
    rows=[]
    for t in range(T):
        off=8 if f==1 and t>=12 else 0
        task=(cat[off+pick(8)],cat[off+pick(8)])
        flip=pick(2); nu=pick(4); erased=tuple(pick(4)==0 for _ in range(E))
        rows.append((task,flip,law,nu,erased))
        sw=pick(12); fresh=next(r)&((1<<N)-1)
        if f==2 and sw==0:law=fresh
    return sorted(edges),cat,bank,last,rows

def bit(law,pair):return ((law>>pair[0])^(law>>pair[1]))&1

def form(pair):return (1<<pair[0])^(1<<pair[1])

# Independently implemented GF(2) row-echelon equations, not graph union-find.
# Each component is a uniform affine law conditional on a hypothesized reset.
def reduce_row(basis,x,y=0):
    for row,rhs in basis:
        if x&(1<<(row.bit_length()-1)):x^=row;y^=rhs
    return x,y

def extend(basis,x,y):
    x,y=reduce_row(basis,x,y)
    if not x:return (basis,1.) if y==0 else (basis,0.)
    pivot=1<<(x.bit_length()-1)
    # Canonical reduced row-echelon form to merge equivalent components.
    rows=[(row^x,rhs^y) if row&pivot else (row,rhs) for row,rhs in basis]
    rows.append((x,y));rows.sort(reverse=True)
    return tuple(rows),.5

def posterior(bel,pair,y):
    new=defaultdict(float)
    for basis,m in bel.items():
        k,p=extend(basis,form(pair),y)
        if p:new[k]+=m*p
    total=sum(new.values());assert total>0
    return {k:v/total for k,v in new.items()}

def signed(bel,pair):
    value=0.
    for basis,m in bel.items():
        x,y=reduce_row(basis,form(pair))
        if not x:value+=m*(1 if y==0 else -1)
    return value

def tick_mix(bel,f):
    if f!=2:return bel
    new={k:v*11/12 for k,v in bel.items()};new[()]=new.get((),0)+1/12
    return new

def approx(a,b,tol=2e-9):assert abs(a-b)<tol,(a,b)

def mean(a):return sum(a)/len(a)

def small_exact_reference():
    """Exact stable three-tick Bellman with erasures, paid bank flips and no feedback.
    Compare belief-state recursion with brute-force state enumerated Bayes recursion.
    Independent of C++ approximate full-horizon search; not a comparison on the main suite.
    """
    from functools import lru_cache
    edges=((0,1),(1,2),(2,3),(0,3))
    targets=(((0,2),(1,3)),((0,1),(2,3)),((0,3),(0,2)))
    flips=(1,0,1)
    @lru_cache(None)
    def values(t,p,b,n,seen,support):
        if t==3:return 0.
        q=targets[t][p];counts=[sum(bit(w,q)==y for w in support) for y in (0,1)]
        best=10*min(counts)/len(support)+values(t+1,p^flips[t],b,0,-1,support)
        if b<2 or n==2:return best
        for i,e in enumerate(edges):
            er=0 if i==seen else .25
            v=2+er*values(t,p^1,b-2,n+1,i,support)
            for y in (0,1):
                cell=tuple(w for w in support if bit(w,e)==y)
                if cell:v+=(1-er)*len(cell)/len(support)*values(t,p^1,b-2,n+1,i,cell)
            best=min(best,v)
        return best
    @lru_cache(None)
    def linear(t,p,b,n,seen,basis):
        if t==3:return 0.
        risk=0 if reduce_row(basis,form(targets[t][p]))[0]==0 else 5
        best=risk+linear(t+1,p^flips[t],b,0,-1,basis)
        if b<2 or n==2:return best
        for i,e in enumerate(edges):
            er=0 if i==seen else .25
            v=2+er*linear(t,p^1,b-2,n+1,i,basis)
            for y in (0,1):
                nex,prob=extend(basis,form(e),y)
                if prob:v+=(1-er)*prob*linear(t,p^1,b-2,n+1,i,nex)
            best=min(best,v)
        return best
    tests=[]
    for p in (0,1):
        for b in (0,2,4):
            a=values(0,p,b,0,-1,tuple(range(16)));v=linear(0,p,b,0,-1,())
            approx(a,v);tests.append(dict(bank=p,budget=b,cost=a,normalized=a/30))
    return dict(status='PASS_EXACT_SMALL_REFERENCE',cases=tests,enumerated_states=values.cache_info().currsize,linear_states=linear.cache_info().currsize)

def hash_file(p):return hashlib.sha256(p.read_bytes()).hexdigest()

def load(path):
    with path.open() as f:return [tuple(line.rstrip().split('\t')) for line in f]

def run(root):
    all_blocks=[];families={};digests={};counts=Counter()
    for f,fname in enumerate(FAMILIES):
        paths=[root/f'{s}_{f}.tsv' for s in ('traces','episodes','bounds')]
        digests.update({p.name:hash_file(p) for p in paths})
        trace,episode,bounds=map(load,paths)
        assert len(trace)==4*16*len(ARMS)*T and len(episode)==4*16*len(ARMS) and len(bounds)==4*16
        stats=defaultdict(list);bi=0;ti=0;ei=0;floors=[];relaxed_cov=[];pairfloors=[]
        for c in range(4):
            for j in range(16):
                edges,cat,initial_bank,initial_last,rows=layout(f,c,j)
                assert len(edges)==54 and len(set(cat))==16
                ff,cc,jj,lower,cov,pfloor=map(int,bounds[bi]);bi+=1;assert (ff,cc,jj)==(f,c,j)
                freq=Counter()
                for task,*_ in rows:freq.update(set(task))
                assert pfloor==5*max(0,24-sum(sorted(freq.values(),reverse=True)[:10]))
                assert pfloor<=lower<=120 and 0<=cov<=24 and lower>=5*(24-cov)
                floors.append(lower/240);relaxed_cov.append(cov);pairfloors.append(pfloor/240)
                probe_source=[]
                for ai,arm in enumerate(ARMS):
                    bank,last,bal=initial_bank,initial_last,8;bel={():1.};paid=loss=wrong=coverage=proposals=attempts=erasures=0;conditional=0.
                    for t,(tasks,flip,law,nu,erased) in enumerate(rows):
                        z=trace[ti];ti+=1
                        ff,cc,jj,aa,tt,start,g,h,q0,q1,a,end,remaining,regret=map(int,z[:14]);expected=float(z[14]);pc=int(z[15]);proposals+=pc
                        assert (ff,cc,jj,aa,tt,start)==(f,c,j,ai,t,bank)
                        mode=(c+t)%4
                        if mode==0:
                            gg=bank if nu<3 else 1-bank
                            if t>=12 and c==3:gg^=1
                            hh=gg
                        elif mode==1:gg=hh=last
                        elif mode==2:gg=nu%2;hh=1-gg
                        else:gg=hh=-1
                        assert (g,h)==(gg,hh)
                        if g>=0:last=g
                        assert q0>=0 or q1<0
                        codes=[q for q in (q0,q1) if q>=0]
                        if arm=='candidate':probe_source.append(codes)
                        if arm=='masked':assert codes==probe_source[t]
                        seen=set();tick_spend=0
                        for code in codes:
                            q,y=divmod(code,3);assert 0<=q<54 and bal>=2
                            er=q not in seen and erased[q];assert y==(2 if er else bit(law,edges[q]))
                            bal-=2;paid+=2;tick_spend+=2;bank^=1;seen.add(q);attempts+=1;erasures+=er
                            if y!=2 and arm!='masked':bel=posterior(bel,edges[q],y)
                        target=tasks[bank];conf=signed(bel,target)
                        want=0 if arm in ('always','passive') and abs(conf)<1-1e-10 else 1 if conf>=0 else 2
                        # In floating-point ties, either commitment has identical expected risk.
                        assert a==want or (a in (1,2) and want in (1,2) and abs(conf)<1e-10),(f,c,j,arm,t,a,want,conf)
                        assert a in (0,1,2)
                        real=5 if a==0 else 0 if a==1+bit(law,target) else 10
                        exp=5 if a==0 else 5*(1+(-1 if a==1 else 1)*conf)
                        approx(expected,exp);conditional+=exp+tick_spend
                        loss+=real;wrong+=real>0;coverage+=a!=0;bank^=flip
                        assert (end,remaining,regret)==(bank,bal,real)
                        if arm in ('passive','no_probe'):assert not codes
                        if arm in ('joint','single','independent','always','no_probe','masked','passive'):assert pc==0
                        if arm in ('greedy','beam','candidate'):
                            cap={'greedy':600,'beam':1800,'candidate':1200}[arm]
                            assert 0<=pc<=2*cap
                        if f==1:
                            assert all(e in cat[0:8] if t<12 else e in cat[8:16] for e in tasks)
                            counts['transfer_decisions']+=1
                        counts['decisions']+=1;counts['attempts']+=len(codes);counts['posterior_terminal_checks']+=1;counts['erasures']+=sum(q%3==2 for q in codes);counts['paid']+=tick_spend
                        bel=tick_mix(bel,f)
                    e=episode[ei];ei+=1
                    assert tuple(map(int,e[:8]))==(f,c,j,ai,paid,loss,wrong,coverage)
                    approx(float(e[8]),conditional);assert tuple(map(int,e[9:]))==(proposals,attempts,erasures)
                    assert paid<=B and attempts<=4
                    stats[arm].append(dict(c=c,j=j,cost=(loss+paid)/240,conditional=conditional/240,quality=wrong/24,coverage=coverage/24,paid=paid,proposals=proposals,attempts=attempts,erasures=erasures))
        counts['episodes']+=len(episode)
        means={a:{m:mean([v[m] for v in vs]) for m in ('cost','conditional','quality','coverage','paid','proposals','attempts','erasures')} for a,vs in stats.items()}
        strongest=min(('joint','greedy','beam'),key=lambda a:means[a]['cost'])
        strongest_expected=min(('joint','greedy','beam'),key=lambda a:means[a]['conditional'])
        families[fname]=dict(arms=means,oracle_floor=0.,pair_frequency_expected_floor=mean(pairfloors),graph_relaxed_expected_floor=mean(floors),graph_relaxed_max_covered_ticks=mean(relaxed_cov),strongest_empirical_control=strongest,strongest_conditional_expected_control=strongest_expected,oracle_headroom=means[strongest]['cost'],relaxed_expected_headroom=means[strongest_expected]['conditional']-mean(floors))
        all_blocks.append(stats)
    controls=('joint','single','independent','passive','always','greedy','beam','no_probe')
    rng=random.Random(9910317); n=64; keys=[];delta=[];mu=[];se=[]
    for f,s in enumerate(all_blocks):
        for a in controls:
            for metric in ('cost','quality','coverage'):
                v=[(x[metric]-y[metric])*(-1 if metric=='coverage' else 1) for x,y in zip(s[a],s['candidate'])]
                keys.append((f,a,metric));delta.append(v);m=mean(v);mu.append(m);se.append(math.sqrt(sum((x-m)**2 for x in v)/(n*(n-1))))
    # Public descriptive paired cluster bootstrap. Each independent (cell,layout) is a cluster.
    maxima=[]
    for _ in range(2500):
        # stratified resampling: preserve 16 distinct layout clusters per sensor cell
        draws=[[16*c+rng.randrange(16) for c in range(4) for _ in range(16)] for f in range(3)]
        maxima.append(max(abs(mean([v[i] for i in draws[f]])-m)/s for (f,a,k),v,m,s in zip(keys,delta,mu,se) if s>1e-15))
    critical=sorted(maxima)[math.ceil(.95*len(maxima))-1];entries={}
    for (f,a,m),v,s in zip(keys,mu,se):
        k=(FAMILIES[f],a);entries.setdefault(k,dict(family=k[0],control=a,metrics={}))['metrics'][m]=dict(benefit=v,lower=v-critical*s,upper=v+critical*s)
    for x in entries.values():x['clears']=all(x['metrics'][m]['lower']>v for m,v in [('cost',.05),('quality',-.01),('coverage',-.01)])
    out=dict(status='PASS_PUBLIC_ACCOUNTING_AND_POSTERIOR_REPLAY',families=families,counts=dict(counts),small_exact_reference=small_exact_reference(),comparisons=dict(critical=critical,entries=list(entries.values()),cleared=sum(v['clears'] for v in entries.values()),total=len(entries),scope='descriptive public intervals only; not a confirmatory 95% claim'),input_sha256=digests,limitations=['No independent reoptimization of all large-graph search proposals; replay verifies legal dynamics, scoring and posterior action/conditional risk.','Graph bound arithmetic checked here, independent subset enumeration separate.','Public control-role and compute equivalence for CG5 not established.'])
    return out

if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('run',type=Path);ap.add_argument('output',type=Path);a=ap.parse_args()
    out=run(a.run)
    with a.output.open('x') as f:json.dump(out,f,indent=2,sort_keys=True,allow_nan=False);f.write('\n')
    print(json.dumps({'status':out['status'],'counts':out['counts'],'small_exact_reference':out['small_exact_reference'],'cleared':out['comparisons']['cleared'],'total':out['comparisons']['total']},indent=2))
