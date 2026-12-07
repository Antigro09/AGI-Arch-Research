"""Execute/replay all legacy factorized D1 inputs with the amended Lean gate."""
from collections import Counter
from functools import lru_cache
import argparse
import gzip
from itertools import zip_longest
import json
from cohort import HERE, ORIGINAL
from experiment import Gate, SAVE, READ, DIGEST
from contender import request_tree
from check_tree import follow, verify_plan
import sys
sys.path.insert(0,str(ORIGINAL.parent/"d1"))
from grid import cases
import score

@lru_cache(maxsize=4096)
def public(size, budget, header, tick, horizon, variant):
    groups,epoch,goal,cap,erase,menu,clone,*reading=header
    symbols=[None if v==0 else v-1 for v in reading]
    slots=[[0,1]+[0]*clone,[2],[3],[4]][:groups]
    expected=[]
    for w in range(size):
        a,b,k=w%2,(w//2)%2,(w//4)%2
        expected.append([bit^(epoch%2) for bit in (a,a,b,k,a^b)])
    req=dict(expected=expected,losses=[[score.loss(w,goal,a) for a in score.ACTIONS] for w in range(size)],
             replies=[[score.reply(w,q) for q in score.TYPES] for w in range(size)],prices=list(score.PRICE),
             groups=[[[i,symbols[i]] for i in g] for g in slots],cap=cap,erase=erase,budget=budget,
             legal=[i for i in range(8) if menu & (1<<i)],replyCount=3)
    req["plan"]=request_tree(req,[1.0]*size,.5,tick,horizon,variant,reply_count=3)
    return req

def oracle(req,size,budget,header):
    cell,act,passive,_,_,_,cert,q=score.policy(size,budget,header)
    base={"act":act}
    if q>=0:
        moves=[{"act":score.minimax(c,header[2])[1]} for c in score.split(cell,q)]
        for _ in range(header[4]+1): base={"ask":q,"replies":moves,"erased":base}
    return cell,cert,passive,base

def expected(req,cell,cert,passive,old):
    yes,risk,plan=verify_plan(req,req["plan"],cell,cert,old)
    return dict(accepted=yes,treeRisk=risk,plan=plan,certificate=cert,passive=passive,candidates=list(cell))

def process(mode):
    folder=HERE/"d1"
    variant=READ(HERE/"SELECTION.json")["variant"]
    counts=Counter()
    if mode=="run": folder.mkdir(exist_ok=False)
    filepath=folder/"raw.jsonl.gz"
    g=Gate(audit=True) if mode=="run" else None
    with gzip.open(filepath,"xt" if g else "rt",compresslevel=5) as raw:
        source=cases()
        if g:
            records=((case,None) for case in source)
        else:
            records=zip_longest(source,(json.loads(line) for line in raw))
        for (panel,index,size,budget,rows),entry in records:
            remaining=budget; loss=spend=bounded=unflagged=0; accepted=[]
            if entry is not None and entry[:4]!=[panel,index,size,budget]: raise ValueError("receipt ordering")
            steps=[]
            for t,row in enumerate(rows):
                req=public(size,remaining,tuple(row[:12]),t,len(rows),variant)
                cell,cert,passive,base=oracle(req,size,remaining,tuple(row[:12]))
                _,meta=score.replay_step(size,remaining,row)
                if g:
                    channels=[dict(tape=[bool(row[13]&(1<<(3*q+i))) for i in range(req["erase"]+1)],
                                   payload=(row[14]>>(2*q))&3) for q in score.TYPES]
                    result=g.lookup(dict(public=req,channels=channels))
                    runtime={k:result[k] for k in ("action","attempts","spend","queries")}
                    actual={k:v for k,v in result.items() if k not in runtime}
                else:
                    actual=entry[4][t][0]
                    runtime=entry[4][t][-1]
                ref=expected(req,cell,cert,passive,base)
                if actual!=ref: raise ValueError(("contingent certificate",panel,index,t,actual,ref))
                def wire(q,i):
                    return bool(row[13]&(1<<(3*q+i))), (row[14]>>(2*q))&3
                trace,action=follow(actual["plan"],score.PRICE,wire)
                paid=sum(x[-1] for x in trace)
                if runtime!=dict(action=action,attempts=len(trace),spend=paid,queries=[x[0] for x in trace]):
                    raise ValueError("compiled action/log/charges differ from independent execution")
                regret=score.loss(row[12],row[2],action)
                if not (action in score.ACTIONS and len(trace)<=req["erase"]+1 and paid<=remaining
                        and all(x[0] in meta["legal"] for x in trace)):
                    raise ValueError("resource failure")
                flag=bool(meta["reasons"])
                if not flag and paid+regret>cert: raise ValueError("in-contract failure")
                bounded += score.MAX_LOSS if flag else passive
                unflagged+=int(not flag)
                loss+=regret+paid; spend+=paid; remaining-=paid
                details=[actual,trace,action,regret,sorted(meta["reasons"]),runtime]
                if entry is not None and details!=entry[4][t]: raise ValueError("trace/reply divergence")
                steps.append(details)
                counts.update(rounds=1,accepted=int(actual["accepted"]),different_program=int(actual["plan"]!=base),
                              requests=len(trace),erased=sum(not x[2] for x in trace),charged=paid,
                              stale_deliveries=sum(x[2] and x[3]!=score.reply(row[12],x[0]) for x in trace),
                              flagged=int(flag),in_contract=int(not flag))
            if spend>budget or loss>bounded+budget: raise ValueError("mixed episode bound")
            counts.update(episodes=1,mixed=int(0<unflagged<len(rows)))
            if g: raw.write(json.dumps([panel,index,size,budget,steps],separators=(",",":"))+"\n")
    if g: g.close()
    result=dict(status="PASS",counts=counts,raw_sha256=DIGEST(filepath.read_bytes()),variant=variant)
    if mode=="replay" and READ(folder/"run.json")!=result: raise ValueError("summary failure")
    SAVE(folder/(mode+".json"),result)
    print(json.dumps(result))
if __name__=="__main__":
    ap=argparse.ArgumentParser();ap.add_argument("mode",choices=("run","replay"))
    process(ap.parse_args().mode)

