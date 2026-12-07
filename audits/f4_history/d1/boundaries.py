"""Thin-budget and hostile public-wire boundaries for the released history adapters."""
from itertools import product
import json
import subprocess
import audit as a
from history import plan_for_support
from policy import masses
from check_tree import follow

def main():
    fit=a.read(a.D2/"CONTROL_FIT.json")
    counts=a.Counter()
    for override in (dict(prior=[8]),dict(current=[-1]),dict(receipts=[[4,1]]),dict(receipts=[[2,2]]),
                     dict(action=4),dict(family="alien"),dict(rule="unregistered"),dict(truth=3)):
        request=dict(prior=list(a.WORLDS),current=list(a.WORLDS),action=0,moved=False,
                     family="compound",rule="familiar",receipts=[])
        result=subprocess.run([str(a.HISTORY)],input=json.dumps(dict(request,**override))+"\n",
                              capture_output=True,text=True,timeout=15)
        assert result.returncode!=0 and not result.stdout.strip()
        counts["invalid_public_packets_rejected"]+=1
    with a.Oracle([a.TREE,"--audit"]) as g:
        for f,b,mask,menu,E,truth in product(a.FAMILIES,(0,1,2,4,8),(0,15,255),((),(1,2)),(0,1),a.WORLDS):
            pub=a.packet(f,"cross_lock",0,[0,0],-1)
            pub.update(legal=list(menu),erase_cap=E)
            scores=[None]*4
            support=a.powers(mask)
            weights=masses(pub,scores,fit,f,"joint")
            req,tree,ids,backup=plan_for_support(pub,scores,weights,b,support,fit["availability"])
            assert backup==(not support)
            # First slot erases; if a second attempt is allowed that contact then delivers.
            tape=[False,True][:E+1]
            channels=[dict(tape=tape,payload=a.contact(truth,q)) for q in range(4)]
            result=g.ask(dict(public=dict(req,plan=tree,replyCount=1),channels=channels))
            trace,action=follow(result["plan"],req["prices"],lambda q,i:(tape[i],a.contact(truth,q)))
            spend=sum(e[-1] for e in trace)
            assert (result["action"],result["spend"],result["attempts"])==(action,spend,len(trace))
            assert spend<=b and all(e[0] in menu for e in trace) and len(trace)<=E+1
            if truth in ids and (not menu or any(tape)):
                assert pub["losses"][truth][action]+spend<=result["certificate"]
                counts["within_restricted_contract"]+=1
            counts.update(trials=1,empty_support=int(backup),budget_zero=int(b==0),
                          empty_menu=int(not menu),attempts=len(trace),erased=sum(not e[2] for e in trace))
    receipt=dict(status="PASS",counts=counts,source={str(p.relative_to(a.ROOT)):a.sha(p)
                 for p in (a.HISTORY,a.TREE,a.METHOD/"history.py",a.HERE/"boundaries.py")})
    with (a.HERE/"boundaries.json").open("x") as fp: json.dump(receipt,fp,sort_keys=True,indent=2);fp.write("\n")
    print(counts)
if __name__=='__main__': main()
