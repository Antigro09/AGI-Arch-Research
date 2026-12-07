"""Finite native temporal filter and history-policy audit on synthetic D1 fixtures."""
from collections import Counter
from functools import lru_cache
from itertools import product
from pathlib import Path
import argparse
import gzip
import hashlib
import json
import subprocess
import sys

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[2]
METHOD=HERE.parent/"method"
AMEND=ROOT/"audits/f4_amend"
D2=ROOT/"audits/full_f4/d2"
sys.path.insert(0,str(METHOD))
from history import Memory, candidates
from policy import pack_request, public_minimax
from world import access, bits, losses, bound_symbols, REPLIES
from check_tree import verify_plan, follow
from contender import original_contract
FAMILIES=("compound","fork","inspection")
RULES=("familiar","changed","double","cross_lock","cross_lock_key_reversal")
WORLDS=tuple(range(8))
CONTACTS=tuple(product(range(4),(None,0,1)))
HISTORY=ROOT/".lake/f4history/bin/f4history"
TREE=ROOT/".lake/f4tree/bin/f4tree"

def read(path): return json.loads(path.read_bytes())
def sha(path): return hashlib.sha256(path.read_bytes()).hexdigest()
def canon(value): return json.dumps(value,separators=(",",":"),sort_keys=True)

class Oracle:
    def __init__(self,args):
        self.proc=subprocess.Popen(list(map(str,args)),stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True,bufsize=1)
    def __enter__(self): return self
    def __exit__(self,*exc):
        self.proc.stdin.close()
        if self.proc.wait(timeout=30): raise ValueError("native child failed")
    def ask(self,data):
        self.proc.stdin.write(canon(data)+"\n")
        self.proc.stdin.flush()
        return json.loads(self.proc.stdout.readline())

def physical(w,f,r,a,x,y,refill):
    lock0,lock1,key=bits(w)
    moved=bool(a and access(f,r,(lock0,lock1,key))[a-1])
    if not moved:
        return False,w
    next_key=int(bool(refill) or (key and not (f=="compound" and a==1 and lock0)))
    return True,x+2*y+4*next_key

def contact(w,q):
    return 1 if q==3 else (w>>q)&1

@lru_cache(None)
def destinations(f,r,a,w,moved):
    return frozenset(v for x,y,refill in product(range(2),repeat=3)
                     for actual,v in [physical(w,f,r,a,x,y,refill)] if actual==moved)

def expected_filter(p):
    surviving=[w for w in p['prior'] if all(v is None or contact(w,q)==v for q,v in p['receipts'])]
    possible=set().union(*(destinations(p['family'],p['rule'],p['action'],w,p['moved']) for w in surviving))
    return sorted(possible.intersection(p['current']))

def powers(mask):
    return [w for w in WORLDS if mask & (1<<w)]

def support_cases():
    # Each answer checks all eight next-world memberships against all hidden arrival locks/refills.
    for f,r,a,m,w in product(FAMILIES,RULES,range(4),(False,True),WORLDS):
        yield "physics",dict(family=f,rule=r,action=a,moved=m,prior=[w],receipts=[],current=list(WORLDS))
    # All prefix transcripts of length zero to two, including stale/erased/repeated contacts.
    sequences=[(),*((x,) for x in CONTACTS),*product(CONTACTS,repeat=2)]
    for w,seq in product(WORLDS,sequences):
        yield "receipts",dict(family="compound",rule="cross_lock",action=0,moved=False,
                              prior=[w],receipts=seq,current=list(WORLDS))
    for left,right in product(range(256),repeat=2):
        yield "sets",dict(family="fork",rule="familiar",action=0,moved=False,
                          prior=powers(left),receipts=[],current=powers(right))
    yield "duplicates",dict(family="inspection",rule="familiar",action=0,moved=False,
                            prior=[3,3,1,2],receipts=[[3,1],[3,1]],current=[3,2,3,2])
    yield "impossible_move",dict(family="inspection",rule="familiar",action=0,moved=True,
                                 prior=list(WORLDS),receipts=[],current=list(WORLDS))

def packet(f,r,t,pos,prev):
    lengths=(1,2,4)
    return dict(expected=[bound_symbols(bits(w),(0,0,0,0)) for w in WORLDS],groups=[[0,1],[2],[3]],
                losses=losses(f,r,lengths),source_losses=losses(f,"familiar",lengths),replies=REPLIES,
                prices=[1,2,1,2],legal=[0,1,2,3],fault_cap=1,erase_cap=1,aliases=[0]*4,
                epoch=0,position=pos,previous_action=prev,rule_card=[f,r],route_lengths=lengths,
                sensor_ticks=[t]*4)

def cases():
    for f,r,w,advance,mask,mode in product(FAMILIES,RULES,WORLDS,range(4),(0,7),
            ("honest","first_erased","all_erased","stale_then_honest","contradictory_packet")):
        yield f,r,w,advance,mask,mode

def check_episode(case,hist,gate,fit,training,counts,witness):
    f,r,w,reference,mask,mode=case
    initial=w
    mem=Memory(fit,training,"history_certified")
    pos=[0,0]; before=None; left=8; prefix_good=True
    terminal=[]; regret_total=spent_total=mixed_risk=0
    poisoned=False
    for t in range(2):
        pub=packet(f,r,t,pos,reference if t else -1)
        syms=([contact(w,q) if mask & (1<<q) else None for q in (0,0,1,2)] if t==0 else [None]*4)
        if t==1 and mode=="contradictory_packet":
            # Three present groups all oppose the real state. Current direction can disagree with prior evidence.
            syms=[1-(w&1),1-(w&1),1-((w>>1)&1),1-((w>>2)&1)]
        current=list(candidates(pub,syms))
        if t:
            hp=dict(family=f,rule=r,action=reference,moved=before["position"]!=pos,
                    prior=prior,receipts=receipts,current=current)
            support=hist.ask(hp)["support"]
            assert support==expected_filter(hp)
        else:
            support=current
        req,submitted,ids,fallback=mem.choose(pub,syms)
        assert list(mem.support)==support and fallback==(not support)
        assert list(ids)==(list(WORLDS) if fallback else support)
        assert mem.budget==left
        original=pack_request(pub,syms,left,"native")
        old,_=public_minimax(original)
        model,_=public_minimax(req)
        assert model["certificate"]<=old["certificate"]
        flags=[False,False] if mode=="all_erased" and not t else (
              [False,True] if mode=="first_erased" else [True,True])
        payloads=[contact(w,q)^(mode=="stale_then_honest" and t==0 and q<3) for q in range(4)]
        channels=[dict(tape=flags,payload=p) for p in payloads]
        request=dict(req,replyCount=1)
        out=gate.ask(dict(public=dict(request,plan=submitted),channels=channels))
        assert out["candidates"]==model["candidates"] and out["certificate"]==model["certificate"]
        _,_,base=original_contract(req,1)
        yes,risk,selected=verify_plan(request,submitted,out["candidates"],out["certificate"],base)
        assert (yes,risk,selected)==(out['accepted'],out['treeRisk'],out['plan'])
        trace,action=follow(selected,pub['prices'],lambda q,i:(flags[i],payloads[q]))
        spend=sum(e[-1] for e in trace);queries=[e[0] for e in trace]
        assert (action,len(trace),spend,queries)==(out['action'],out['attempts'],out['spend'],out['queries'])
        assert all(q in pub['legal'] for q in queries) and len(queries)<=2 and spend<=left and action in range(4)
        regret=pub["losses"][w][action]
        local_good=w in current and any(flags) and all(payloads[q]==contact(w,q) for q in pub["legal"])
        frame_good=prefix_good and local_good
        if frame_good:
            assert w in support and w in ids and regret+spend<=out["certificate"]<=old["certificate"]
        if not prefix_good and local_good:
            counts["locally_valid_after_invalid_prefix"]+=1
        if poisoned and local_good and w not in support:
            counts["paid_stale_excludes_truth_on_clean_next"]+=1
            if regret+spend>out['certificate']:
                counts["locally_valid_but_narrowed_bound_exceeded"]+=1
        mixed_risk+=old["passive"] if frame_good else max(max(v) for v in pub["losses"])
        receipt=[[q,payload] for q,_,_,payload,_ in trace]
        counts.update(steps=1,requests=len(trace),charged=spend,trusted=int(frame_good),
                      flagged=int(not frame_good),fallback=int(fallback),strict_support=int(len(support)<len(current)))
        terminal.append(dict(tick=t,truth=w,history_support=support,current=current,local_good=local_good,
                             prefix_good=frame_good,backup=fallback,paid=receipt,action=action,
                             regret=regret,spend=spend,certificate=out["certificate"],full_certificate=old["certificate"]))
        poisoned=poisoned or any(p is not None and p!=contact(w,q) for q,p in receipt)
        mem.finish([(q,p,pub["prices"][q]) for q,p in receipt])
        receipts=receipt; prior=support if support else current
        before=pub;left-=spend;spent_total+=spend;regret_total+=regret
        prefix_good=frame_good
        if t==0:
            moved,w=physical(w,f,r,reference,initial&1,(initial>>1)&1,(initial+reference)%2)
            pos=[1,0] if moved else [0,0]
    assert spent_total<=8 and regret_total+spent_total<=mixed_risk+8 and mem.budget==left
    did_exclude=poisoned and terminal[-1]['local_good'] and terminal[-1]['truth'] not in terminal[-1]['history_support']
    severity=terminal[-1]['regret']+terminal[-1]['spend']-terminal[-1]['certificate']
    if did_exclude and (not witness or severity>witness['severity']):
        witness.clear();witness.update(case=list(case),severity=severity,steps=terminal,
                                        loss_plus_spend=regret_total+spent_total,flagged_cap_plus_budget=mixed_risk+8)
    return terminal

def run(replay=False):
    counts=Counter()
    fit=read(D2/"CONTROL_FIT.json")
    train_path=METHOD/"released_v1/training.json"
    training=read(train_path)
    raw=HERE/"receipts.jsonl.gz"
    witness={}
    source_paths=[HISTORY,TREE,ROOT/"src/F4History.lean",ROOT/"src/F4Tree.lean",METHOD/"history.py",
                  HERE/"audit.py",D2/"world.py",D2/"CONTROL_FIT.json",train_path,AMEND/"check_tree.py",
                  AMEND/"contender.py",D2/"policy.py"]
    pinned={str(p.relative_to(ROOT)):sha(p) for p in source_paths}
    hasher=hashlib.sha256()
    with Oracle([HISTORY]) as hist, Oracle([TREE,"--audit"]) as gate:
        for label,pub in support_cases():
            expected=expected_filter(pub)
            actual=hist.ask(pub)["support"]
            assert actual==expected,(pub,actual,expected)
            counts["filter_"+label]+=1
            hasher.update((canon([label,pub,actual])+"\n").encode())
        with gzip.open(raw,'rt' if replay else 'xt',compresslevel=3) as f:
            for case in cases():
                terminals=check_episode(case,hist,gate,fit,training,counts,witness)
                row=[list(case),terminals]
                if replay: assert json.loads(next(f))==row
                else: f.write(canon(row)+"\n")
                counts['episodes']+=1
            if replay: assert next(f,None) is None
    assert witness and counts['fallback']>0 and counts["locally_valid_but_narrowed_bound_exceeded"]>0
    assert pinned=={str(p.relative_to(ROOT)):sha(p) for p in source_paths},"source changed during audit"
    result=dict(status="PASS",counts=counts,poison_witness=witness,input_output_filter_digest=hasher.hexdigest(),
                source=pinned,episode_receipt_sha256=sha(raw))
    if replay:
        assert result==read(HERE/"results.json")
        result=dict(status="PASS",episode_receipt_sha256=sha(raw),results_sha256=sha(HERE/"results.json"),
                    filter_digest=hasher.hexdigest(),episodes=counts['episodes'])
    name="replay.json" if replay else "results.json"
    with (HERE/name).open("x") as f: json.dump(result,f,indent=2,sort_keys=True);f.write("\n")
    print(name,counts,flush=True)

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument("mode",choices=("run","replay"))
    run(ap.parse_args().mode=="replay")
