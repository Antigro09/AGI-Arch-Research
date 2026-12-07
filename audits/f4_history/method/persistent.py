"""Development-only F4 full-prefix support. Install as audits/f4_history/method/persistent.py."""
import argparse, gzip, json, hashlib
from pathlib import Path
from collections import defaultdict, Counter
from itertools import product
from history import ROOT,D2,HERE,Memory,candidates,allowed_transition,plan_for_support,pack_request,request_tree,masses
from contender import original_contract
from development import realize
from review import tree_risk,terminal
import analysis
RAW=D2/'official/decisions.jsonl.gz'
ARCH=HERE/'released_v1'
ARMS=('persistent_cert','persistent_bayes','unshielded')
CONTROLS=('joint','single','passive','independent','always','unshielded','history_aligned')
METRICS=('normalized','wrong','coverage')
def rows(p):
    with gzip.open(p,'rt') as f:
        for line in f: yield json.loads(line)
def read(p): return json.loads(p.read_bytes())
def sha(p): return hashlib.sha256(p.read_bytes()).hexdigest()
def save(p,x):
    with p.open('x') as f: json.dump(x,f,sort_keys=True,indent=2,allow_nan=False); f.write('\n')
def physical(pubs,path):
    """Stable lock pairs at a station; equal known destination locks; fixed refill sites."""
    stations,doors,refills={}, {}, {}
    for i,(p,w) in enumerate(zip(pubs,path)):
        pos=tuple(p['position'])
        if stations.setdefault(pos,w%4)!=w%4: return False
        if not i or p['position']==pubs[i-1]['position']: continue
        old,a=path[i-1],p['previous_action']
        if a in (1,2):
            bit=(old>>(a-1))&1
            if doors.setdefault(pos,bit)!=bit: return False
        consumed=pubs[i-1]['rule_card'][0]=='compound' and a==1 and old&1
        if not old&4 or consumed:
            if refills.setdefault(pos,w//4)!=w//4: return False
    return True
class Persistent:
    def __init__(self,fit,timing,arm):
        self.m=Memory(fit,timing,'history_aligned'); self.arm=arm; self.hard=[()]; self.pubs=[]
    def choose(self,p,s):
        old=self.pubs[-1] if self.pubs else None; self.pubs.append(p); cur=candidates(p,s)
        self.hard=[h+(v,) for h in self.hard for v in cur if (old is None or (h and allowed_transition(old,p,h[-1],v))) and physical(self.pubs[-len(h)-1:],h+(v,))]
        support=sorted({h[-1] for h in self.hard}); self.m.choose(p,s)
        paths={h:m for h,m in self.m.paths.items() if physical(self.pubs[-len(h):],h)}
        if paths: self.m.paths=paths
        weights=[sum(m for h,m in self.m.paths.items() if h[-1]==w) for w in range(8)]
        if not any(weights): weights=[1.]*8
        b=self.m.budget; req=pack_request(p,s,b,'native')
        if self.arm=='persistent_cert':
            narrow,tree,_,fallback=plan_for_support(p,s,weights,b,support,self.m.fit['availability'],self.m.fit['horizon']); cert=original_contract(narrow,1)[1]
        else:
            tree=request_tree(req,weights,self.m.fit['availability'],max(p['sensor_ticks']),self.m.fit['horizon'],'joint'); cert,fallback=None,False
        if not self.hard: self.hard=[(w,) for w in cur]
        return req,tree,support,cert,fallback
    def finish(self,paid):
        self.hard=[h for h in self.hard if all(v is None or self.pubs[-1]['replies'][h[-1]][q]==v for q,v,_ in paid)]; self.m.finish(paid)
def independent_support(packets,paid):
    """Cartesian enumeration, movement independently reconstructed from loss tables."""
    domains=[[w for w in range(8) if sum(any(s[i] is not None and s[i]!=p['expected'][w][i] for i in g) for g in p['groups'])<=p['fault_cap']] for p,s in packets]
    out=set(); pos=[p['position'] for p,_ in packets]
    for path in product(*domains):
        if any(p['replies'][w][q]!=v for (p,_),w,rs in zip(packets,path,paid) for q,v,_ in rs if v is not None): continue
        if any(pos[i]==pos[j] and path[i]%4!=path[j]%4 for i in range(len(path)) for j in range(i)): continue
        contacts,arrivals=[],[]; ok=True
        for i in range(1,len(path)):
            old,new=path[i-1:i+1]; p=packets[i-1][0]; a=packets[i][0]['previous_action']; cost=9+p['losses'][old][a]-p['losses'][old][0]; moved=pos[i]!=pos[i-1]
            if moved!=bool(a and cost<17) or (not moved and old!=new): ok=False; break
            if moved:
                if a in (1,2): contacts.append((pos[i],(old>>(a-1))&1))
                consumed=p['rule_card'][0]=='compound' and a==1 and old%2==1
                if old>=4 and not consumed:
                    if new<4: ok=False; break
                else: arrivals.append((pos[i],new//4))
        if ok and all(p!=q or b==c for xs in (contacts,arrivals) for p,b in xs for q,c in xs): out.add(path[-1])
    return sorted(out)
def limit(p,ws,b):
    def worst(xs): return min(max((p['losses'][w][a] for w in xs),default=0) for a in range(4))
    return min([worst(ws)]+[2*p['prices'][q]+max(worst([w for w in ws if p['replies'][w][q]==v]) for v in (0,1)) for q in p['legal'] if 2*p['prices'][q]<=b])
def audit(out,replay):
    assert sha(RAW)=='72118659e8c575cf2d4c6aa3af0adfbb8cd26a198a9f46313a47be93c1c3813c'
    fit=read(D2/'CONTROL_FIT.json'); timing=read(ARCH/'training.json'); historic=iter(z for z in rows(ARCH/'traces.jsonl.gz') if z['arm']=='history_aligned')
    rec=iter(rows(out/'traces.jsonl.gz')) if replay else None; stream=None if replay else gzip.open(out/'traces.jsonl.gz','xt'); blocks=defaultdict(list); counts=Counter(); group=None
    def add(k,a,z): blocks[k[0],k[1],a].append(tuple(z[m] for m in METRICS))
    try:
        for r in rows(RAW):
            if r['mode']!='same' or (r['mechanics'],r['sensors']) not in analysis.PRIMARY: continue
            k=tuple(r[x] for x in ('family','index','mechanics','sensors','tick')); a=r['arm']
            if a in CONTROLS or a=='native': add(k,a,r)
            if a!='native': continue
            h=next(historic); assert tuple(h['key'])==k; add(k,'history_aligned',h); p,s=r['public'],r['learned_symbols']
            if group!=k[:-1]:
                assert k[-1]==0; group=k[:-1]; packets=[]; paid={a:[] for a in ARMS}; balance=dict.fromkeys(ARMS,8)
                if not replay: agents={a:Persistent(fit,timing,a) for a in ARMS[:2]}
            packets.append((p,s))
            for a in ARMS:
                b=balance[a]
                if replay:
                    z=next(rec); assert tuple(z['key'])==k and z['arm']==a and z['budget']==b; tree,support,cert,fallback=(z[x] for x in ('tree','support','cert','fallback'))
                    if a!='unshielded': assert support==independent_support(packets,paid[a]),(k,a,support)
                elif a=='unshielded':
                    req=pack_request(p,s,b,'native'); tree=request_tree(req,masses(p,s,fit,k[0],'joint'),fit['availability'],k[-1],fit['horizon'],'shadow'); support,cert,fallback=list(range(8)),None,False
                else: req,tree,support,cert,fallback=agents[a].choose(p,s)
                ws=support if a=='persistent_cert' else list(range(8)); risk=tree_risk(p,ws,tree,b)
                if a=='persistent_cert':
                    assert r['audit']['truth'] in support and not fallback and not r['violation']; assert cert==limit(p,ws,b) and risk<=cert<=limit(p,candidates(p,s),b)
                if replay:
                    act,rs=terminal(r,tree); spend=sum(x[2] for x in rs); regret=p['losses'][r['audit']['truth']][act]; actual=dict(action=act,receipts=rs,spend=spend,regret=regret,normalized=(spend+regret)/max(map(max,p['losses'])),wrong=int(regret>0),coverage=int(act!=0)); assert all(z[m]==v for m,v in actual.items()) and z['risk']==risk
                else:
                    actual=realize(req,tree,r['audit']); z=dict(key=k,arm=a,budget=b,tree=tree,support=support,cert=cert,fallback=fallback,risk=risk,**actual); stream.write(json.dumps(z,separators=(',',':'))+'\n')
                    if a!='unshielded': agents[a].finish(actual['receipts'])
                if a=='persistent_cert': assert actual['spend']+actual['regret']<=cert
                balance[a]-=actual['spend']; assert balance[a]>=0; paid[a].append(actual['receipts']); add(k,a,actual); counts[a]+=1
                if a!='unshielded': counts[a+'_narrowed']+=len(support)<len(candidates(p,s))
        assert next(historic,None) is None
        if replay: assert next(rec,None) is None
    finally:
        if stream: stream.close()
    levels={}; comparisons={}; analysis.CONTROLS=CONTROLS
    for f in analysis.FAMILIES:
        ids=sorted({k[1] for k in blocks if k[0]==f}); assert len(ids)==100; levels[f]={}
        for a in sorted(set(ARMS)|set(CONTROLS)|{'native'}):
            vs=[blocks[f,i,a] for i in ids]; assert all(len(v)==16 for v in vs); levels[f][a]={m:sum(x[j] for v in vs for x in v)/1600 for j,m in enumerate(METRICS)}
    for a in ARMS[:2]:
        series={(f,c,m):[(1 if m!='coverage' else -1)*(sum(x[j] for x in blocks[f,i,c])-sum(x[j] for x in blocks[f,i,a]))/16 for i in sorted({k[1] for k in blocks if k[0]==f})] for f in analysis.FAMILIES for c in CONTROLS for j,m in enumerate(METRICS)}
        crit,entries=analysis.simultaneous(series); comparisons[a]=dict(critical=crit,entries=entries,cleared=sum(e['joint_gate'] for e in entries))
    result=dict(status='DEVELOPMENT_ONLY',levels=levels,comparisons=comparisons,counts=dict(counts),trace_sha256=sha(out/'traces.jsonl.gz'),inputs={str(p.relative_to(ROOT)):sha(p) for p in (RAW,D2/'CONTROL_FIT.json',ARCH/'training.json',ARCH/'traces.jsonl.gz',Path(__file__).resolve())})
    if replay:
        assert result==read(out/'summary.json'); save(out/'independent.json',dict(status='PASS_DEVELOPMENT_SUPPORT_ACCOUNTING_METRICS',counts=dict(counts),trace_sha256=result['trace_sha256'],summary_sha256=sha(out/'summary.json')))
    else: save(out/'summary.json',result)
    print(json.dumps(dict(levels=levels,cleared={a:x['cleared'] for a,x in comparisons.items()},counts=dict(counts)),indent=2))
if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__); ap.add_argument('action',choices=('run','replay')); ap.add_argument('out',type=Path); args=ap.parse_args()
    if args.action=='run': args.out.mkdir(exist_ok=False,parents=True)
    audit(args.out,args.action=='replay')
