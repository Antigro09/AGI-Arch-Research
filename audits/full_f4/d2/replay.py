"""Independent replay of stored decision and contact transcripts.

This evaluator does not import the policy, encoder, primary scorer or statistical
analysis. Optional seeded generator replay uses the frozen world implementation
to compare source-produced frames and contacts against the transcript.
"""
import argparse
import base64
import gzip
import hashlib
import json
import math
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

HERE = Path(__file__).resolve().parent
FAMILIES = ("fork", "compound", "inspection")


def read_json(path):
    return json.loads(path.read_bytes())


def rows(path):
    with gzip.open(path, "rt") as handle:
        for line in handle:
            yield json.loads(line)


def need(ok, why):
    if not ok:
        raise ValueError(why)


def close(a, b, tol=1e-10):
    return abs(a-b) <= tol


def h(blob):
    return hashlib.sha256(blob).hexdigest()


def loss_table(family, mechanics, distances):
    table = []
    for w in range(8):
        a,b,k = [(w >> j) & 1 for j in range(3)]
        if mechanics in ("double","changed"):
            a = 1-a
        if mechanics in ("cross_lock","cross_lock_key_reversal"):
            a = a^b
        if mechanics in ("double","cross_lock_key_reversal"):
            k = 1-k
        if family == "fork":
            allowed = [a==0, k==1 or b==0, True]
        elif family == "compound":
            allowed = [a==0 or k==1, b==0 and (a==1 or k==1), b==0 or k==0]
        else:
            allowed = [a==0 and k==0, b==0, a==b or k==1]
        physical = [9]+[min(6,d)+bias+(0 if ok else 17)
                        for d,bias,ok in zip(distances, (0,1,4), allowed)]
        table.append([value-min(physical) for value in physical])
    return table


def sensor_decoder(weights, frames):
    @lru_cache(maxsize=8192)
    def image(key):
        raster = frames[key]
        return tuple(raster[(24*y+x)*3+c]/127.5-1
                     for y in range(2,24,4) for x in range(2,24,4) for c in range(3))

    @lru_cache(maxsize=32768)
    def infer(rgb,old_rgb,messages,previous):
        old = image(old_rgb)
        inp = [(1,*image(rgb),*(.15*(old[i]+old[i+1]+old[i+2])/3 for i in range(0,len(old),3)))]
        for s in (1,2,3):
            inp.append((1,*(messages[s] == j for j in (0,1,None)),
                        *(.15*(previous[s] == j) for j in (0,1,None))))
        labels,confidence = [],[]
        for k,x in enumerate(inp):
            z = [sum(u*v for u,v in zip(a,x)) for a in weights["weights"][k]]
            pred = max(range(len(z)),key=z.__getitem__)
            prob = 1/sum(math.exp((v-z[pred])/weights["temperature"][k]) for v in z)
            labels.append(pred if pred != 2 and prob >= weights["threshold"][k] else None)
            confidence.append(prob)
        return labels,confidence
    return infer


def independent_offer(pub,symbols,arm,budget):
    groups = [[0],[1],[2],[3]] if arm=="ungrouped" else pub["groups"]
    worlds = []
    for w,expected in enumerate(pub["expected"]):
        incorrect = {g for g,ids in enumerate(groups)
                     for i in ids if symbols[i] is not None and symbols[i] != expected[i]}
        if len(incorrect) <= pub["fault_cap"]:
            worlds.append(w)
    losses = pub["source_losses"] if arm=="no_source" else pub["losses"]

    def act(ws):
        return min((max([0]+[losses[w][a] for w in ws]),a) for a in range(4))

    risk,fallback = act(worlds)
    offers=[]
    for q in sorted(set(pub["legal"])):
        reserve = pub["prices"][q]*(pub["erase_cap"]+1)
        if reserve > budget:
            continue
        cells = [act([w for w in worlds if pub["replies"][w][q]==v]) for v in (0,1)]
        offers.append((reserve+max(c[0] for c in cells),q,[c[1] for c in cells]))
    choice = min(offers,default=None)
    if choice is not None and choice[0]<risk:
        certificate,q,after = choice
    else:
        certificate,q,after = risk,None,[]
    return worlds,fallback,risk,certificate,q,after,choice


def make_bayes(pub,syms,fit,family,kind):
    by = fit["by_family"][family]
    prior = []
    for w,seen in enumerate(pub["expected"]):
        indices = [i for i in range(4) if syms[i] is not None]
        if kind=="joint":
            support = sum(2**i for i in indices)
            errs = sum(2**i for i in indices if syms[i] != seen[i])
            total_patterns=2**len(indices)
            hist=by["patterns"].get(str(support),{})
            pooled=(1+hist.get(str(errs),0))/(total_patterns+sum(hist.values()))
            age="delayed" if pub["sensor_ticks"][0]<max(pub["sensor_ticks"]) else "current"
            local=by["by_age"][age]["patterns"].get(str(support),{})
            weight=local.get(str(errs),0)+total_patterns*pooled
        else:
            weight = 1.
            for i in indices:
                if kind=="single" and i != fit["single_view"]:
                    continue
                e,n = by["marginal"][i]
                err = (1+e)/(2+n)
                weight *= err if syms[i]!=seen[i] else 1-err
        prior.append(weight*(1+by["prior"][w]))
    probability = fit["availability"]

    @lru_cache(None)
    def solve(cell,remaining,attempts,erased):
        mass = sum(prior[w] for w in cell)
        if mass==0:
            return 0.,("act",0)
        cost,a = min((sum(prior[w]*pub["losses"][w][a] for w in cell)/mass,a) for a in range(4))
        move = ("act",a)
        if attempts==0:
            return cost,move
        for q in sorted(set(pub["legal"])):
            charge = pub["prices"][q]
            if remaining<charge:
                continue
            subsets = [tuple(w for w in cell if pub["replies"][w][q]==v) for v in (0,1)]
            if not all(subsets):
                continue
            # Local delivery partitions only on the purchased bit. Erasure leaves evidence fixed.
            paid_value = sum(sum(prior[w] for w in sub)/mass * solve(sub,remaining-charge,attempts-1,erased)[0]
                             for sub in subsets)
            p_ready=1. if q in erased else probability
            next_erased=erased | frozenset([q])
            bad=solve(cell,remaining-charge,attempts-1,next_erased)[0] if p_ready<1 else 0.
            with_loss = charge + p_ready*paid_value + (1-p_ready)*bad
            if with_loss < cost-1e-10:
                cost,move = with_loss,("ask",q)
        return cost,move
    return solve


def independent_moves(r,fit):
    p=r["public"]
    ws, fallback, passive, cert, choice, after, best = independent_offer(p,r["symbols"],r["arm"],r["budget"])
    arm = r["arm"]
    truth = r["audit"]["truth"]
    checks = r["requests"]
    premium = sum(x["price"] for x in checks)
    if arm=="perfect":
        cost=p["losses"][truth]
        decision=cost.index(min(cost))
        need(not checks,"perfect oracle charged")
    elif arm in ("joint","single","independent"):
        bayes = make_bayes(p,r["symbols"],fit,r["family"],arm)
        cell=tuple(range(len(p["losses"])))
        erased=frozenset()
        available=r["budget"]
        for j,v in enumerate(checks):
            need(bayes(cell,available,p["erase_cap"]+1-j,erased)[1]==("ask",v["q"]),("wrong contingent check",arm,j,v))
            available -= v["price"]
            if v["delivered"]:
                cell=tuple(w for w in cell if p["replies"][w][v["q"]]==v["payload"])
            else:
                erased=erased | frozenset([v["q"]])
        kind,decision=bayes(cell,available,p["erase_cap"]+1-len(checks),erased)[1]
        need(kind=="act","premature contingent commitment")
    else:
        decision=fallback
        chosen=choice
        response_actions=after
        if arm=="passive":
            chosen=None
        elif arm=="always" and best is not None:
            _,chosen,response_actions=best
        if chosen is None:
            need(not checks,"policy asked with no offer")
        else:
            need(bool(checks),"missing check")
            need(all(t["q"]==chosen for t in checks),"changed one-type offer")
            need(not any(t["delivered"] for t in checks[:-1]),"asked after delivery")
            last=checks[-1]
            need(last["delivered"] or len(checks)==p["erase_cap"]+1,"abandoned retry early")
            if last["delivered"]:
                decision=response_actions[last["payload"]]
    need(decision==r["action"],("wrong terminal action",arm,decision,r["action"]))
    return ws,passive,cert,choice,after,fallback,premium


@lru_cache(65536)
def saved_loss_table(family,mechanics,distances):
    return loss_table(family,mechanics,distances)


def verify_physics(row,split):
    """Controls and scorer must use the same publicly modeled mechanism."""
    p,audit=row["public"],row["audit"]
    f,mech=row["family"],row["mechanics"]
    effective=({"changed":"cross_lock","double":"cross_lock_key_reversal"}.get(mech,mech)
               if split=="test" else mech)
    need(p["rule_card"]==[f,effective],"declared rule card")
    table = saved_loss_table(f,effective,tuple(p["route_lengths"]))
    source = saved_loss_table(f,"familiar",tuple(p["route_lengths"]))
    need(p["losses"]==table and p["source_losses"]==source,"incorrect route regret table")
    w=audit["truth"]
    wires=tuple((w>>j)&1 for j in range(3))+(1,)
    need(list(wires)==audit["actual_contacts"],"world encoding mismatch")
    need(p["expected"]==[[v^m for v,m in zip(((i&1),(i&1),(i>>1)&1,(i>>2)&1),p["aliases"])] for i in range(8)],"encoding alias")
    need(p["replies"]==[[i&1,(i>>1)&1,(i>>2)&1,1] for i in range(8)],"incorrect query partitions")
    need(p["groups"]==[[0,1],[2],[3]],"source register")
    contacts=audit["channels"]
    mult=Counter()
    paid=0
    for req in row["requests"]:
        q=req["q"]
        need(q in p["legal"],"illegal local contact")
        j=mult[q]
        mult[q]+=1
        need(req["slot"]==j,"out-of-order per-query tape")
        ch=contacts[q]
        ok=ch["tape"][j] if j<len(ch["tape"]) else False
        payload=ch["payload"] if ok else None
        need(req["payload"]==payload and req["delivered"]==ok and req["price"]==p["prices"][q],"contact wire/charge")
        paid+=req["price"]
        need(paid<=row["budget"],"overspend")
    need(row["attempts"]==len(row["requests"])<=p["erase_cap"]+1,"attempt count or cap")
    need(row["spend"]==paid and row["budget_after"]==row["budget"]-paid,"remaining budget")
    act=row["action"]
    need(type(act)==int and 0<=act<4,"illegal action")
    damage=table[w][act]
    need(row["regret"]==damage,"true action regret")
    need(row["coverage"]==int(act!=0) and row["wrong"]==int(damage>0) and row["wrong_commitment"]==int(act!=0 and damage>0),"coverage/wrong")
    return damage


class Reproduce:
    """Render the frozen source independently from its recorded opening, then
    compare all returned public/private fields and the physical transition."""
    def __init__(self,split,key,manifest):
        import world
        self.w=world
        self.split,self.key,self.manifest=split,key,manifest
        self.layouts={}
        self.states={}
        self.frame_ids={}

    def step(self,r):
        lkey=(r["family"],r["index"])
        if lkey not in self.layouts:
            layout=self.w.make_layout(self.split,lkey[0],lkey[1],self.key)
            self.layouts[lkey]=layout
            need(layout.manifest()==self.manifest[lkey],"generated layout manifest")
        layout=self.layouts[lkey]
        key=(*lkey,r["mode"],r["mechanics"],r["sensors"],r["arm"])
        if key not in self.states:
            self.states[key]=self.w.Episode(layout,r["episode_seed"],r["mechanics"],r["sensors"])
        env=self.states[key]
        need(env.tick==r["tick"],"nonsequential opportunity")
        public, private=env.observe()
        need(private==r["audit"],"simulator ground-truth/contact transcript")
        exposed=public.copy()
        for name in ("rgb","prev_rgb"):
            raster=exposed.pop(name)
            if raster not in self.frame_ids:
                self.frame_ids[raster]=h(raster)
            exposed[name+"_sha256"]=self.frame_ids[raster]
        need(exposed==r["public"],"simulator public receipt")
        advance=(1+(r["tick"]+r["index"])%3) if r["mode"]=="same" else r["action"]
        need(advance==r["advance"],"trajectory assignment")
        env.step(advance)
        need(list(env.here)==r["position_after"],"physical transition")
        if env.tick==4:
            del self.states[key]


def summarize_inputs(stream):
    files={}
    for x in stream:
        marker=x["sha256"]
        data=base64.b64decode(x["data"],validate=True)
        need(h(data)==marker and len(data)==3*24*24,"bad raster identity/length")
        need(marker not in files,"duplicate raster")
        files[marker]=data
    return files


def diff_stats(summaries):
    """Recompute 45 simultaneous studentized bootstrap intervals by layout."""
    import random
    from statistics import mean,stdev
    controls=("joint","single","passive","independent","always")
    out={}
    mat=defaultdict(dict)
    means,scales={},{}
    for key,items in summaries.items():
        family,arm,i=key
        mat[family,arm][i]=[sum(v[j] for v in items)/len(items) for j in range(3)]
    for fam in sorted(FAMILIES):
        ids=sorted(mat[fam,"native"])
        for arm in controls:
            need(ids==sorted(mat[fam,arm]),"unpaired bootstrap layouts")
            for j,metric in enumerate(("normalized","wrong","coverage")):
                k=(fam,arm,metric)
                sign=-1 if j==2 else 1
                vals=[sign*(mat[fam,arm][i][j]-mat[fam,"native"][i][j]) for i in ids]
                out[k]=vals
                means[k]=mean(vals)
                scales[k]=stdev(vals)/math.sqrt(len(vals)) if len(vals)>1 else 0
    rng=random.Random(44017)
    samples=[]
    for _ in range(2500):
        far=0.
        for family in sorted(FAMILIES):
            n=len(mat[family,"native"])
            # One resampling index repeated across all comparisons in this family.
            if n==0:
                continue
            indexes=[rng.randrange(n) for _ in range(n)]
            for arm in controls:
                for metric in ("normalized","wrong","coverage"):
                    key=family,arm,metric
                    s=scales[key]
                    if s:
                        vals=out[key]
                        sample=sum(vals[i] for i in indexes)/n
                        far=max(far,abs(sample-means[key])/s)
        samples.append(far)
    critical=sorted(samples)[math.ceil(.95*len(samples))-1]
    intervals={"|".join(k):{"mean":v,"low":v-scales[k]*critical,"high":v+scales[k]*critical}
               for k,v in means.items()}
    return {"critical":critical,"intervals":intervals}


def verify(directory, expected_official=False):
    from world import CAL_KEY, seed
    runtime=read_json(directory/"execution.json")
    pilot=runtime["public_pilot"]
    need(expected_official != pilot,"wrong replay mode")
    if pilot:
        split,key="cal",CAL_KEY
    else:
        released=read_json(directory/"opening.json")["seed_hex"]
        commitment=read_json(HERE/"COMMITMENT.json")
        need(h(bytes.fromhex(released))==commitment["seed_sha256"],"opening commitment")
        need(h((HERE.parent/"PROTOCOL_DRAFT.md").read_bytes())==commitment["protocol_draft_sha256"],"initial protocol commitment")
        for name,sha in read_json(directory/"source_lock.json").items():
            need(h((HERE.parents[2]/name).read_bytes())==sha,("locked source changed",name))
        split,key="test",released
    for name,sha in runtime["digests"].items():
        need(h((directory/name).read_bytes())==sha,("changed receipt",name))
    manifest={}
    for x in rows(directory/"layouts.jsonl.gz"):
        lk=x["family"],x["index"]
        need(lk not in manifest,"duplicate layout")
        manifest[lk]=x
    ids=range(16,24) if pilot else range(100)
    need(set(manifest)=={(f,i) for f in FAMILIES for i in ids},"incomplete panel")
    need(len({v["geometry_sha256"] for v in manifest.values()})==len(manifest),"duplicate canonical geometry")
    if not pilot:
        split_fields=("generator_id","geometry_sha256","asset_alias_sha256","mechanic_instance_sha256")
        known={k:set() for k in split_fields}
        def collect(v):
            if isinstance(v,dict):
                for fld in split_fields:
                    if fld in v and isinstance(v[fld],str):
                        known[fld].add(v[fld])
                for elem in v.values():
                    collect(elem)
            elif isinstance(v,list):
                for elem in v:
                    collect(elem)
        collect(read_json(HERE/"encoder_pilot_v1.json"))
        collect(read_json(HERE/"CONTROL_FIT.json"))
        collect(list(rows(HERE/"public_pilot"/"layouts.jsonl.gz")))
        for fld in split_fields:
            need(known[fld].isdisjoint({v[fld] for v in manifest.values()}),("split leakage",fld))
    sim=Reproduce(split,key,manifest)
    frames=summarize_inputs(rows(directory/"frames.jsonl.gz"))
    need(len(frames)==runtime["frame_count"],"frame count")
    predict=sensor_decoder(read_json(HERE/"encoder_v1.json"),frames)
    fit=read_json(HERE/"CONTROL_FIT.json")
    counts=Counter()
    budgets={}
    present=defaultdict(int)
    previous_pair,previous_evidence=None,None
    primary=defaultdict(list)
    strata=defaultdict(lambda:[0]*8)
    for n,r in enumerate(rows(directory/"decisions.jsonl.gz")):
        try:
            grp=(r["family"],r["index"],r["mode"],r["mechanics"],r["sensors"],r["arm"])
            need(r["episode_seed"]==seed("d2-episode-v1",key,grp[0],grp[1]),"episode opening")
            need(r["tick"]==present[grp],"missing/duplicated tick")
            present[grp]+=1
            need(r["budget"]==budgets.get(grp,8),"budget chain")
            budgets[grp]=r["budget_after"]
            p,audit=r["public"],r["audit"]
            if r["mode"]=="same":
                pair=(*grp[:5],r["tick"])
                if pair==previous_pair:
                    need(previous_evidence==(p,audit),"unequal same-context evidence")
                else:
                    previous_pair,previous_evidence=pair,(p,audit)
            sim.step(r)
            labels,conf=predict(p["rgb_sha256"],p["prev_rgb_sha256"],tuple(p["messages"]),tuple(p["prev_messages"]))
            need(r["learned_symbols"]==labels,"independent RGB/history decoding")
            need(all(close(a,b) for a,b in zip(r["confidence"],conf)) and len(r["confidence"])==4,"sensor confidence")
            need(r["symbols"]==(audit["oracle_symbols"] if r["arm"]=="oracle_symbols" else labels),"arm sensor access")
            damage=verify_physics(r,split)
            ws,passive,cert,q,after,fallback,spend=independent_moves(r,fit)
            need((ws,passive,cert,q,after,fallback)==(r["candidates"],r["passive_risk"],r["certificate"],r["choice"],r["afterReply"],r["fallback"]),"native certificate/plan")
            truth=audit["truth"]
            excluded=truth not in ws
            corrupt=any(audit["channels"][j]["payload"]!=p["replies"][truth][j] for j in p["legal"])
            unavailable=any(not any(audit["channels"][j]["tape"][:p["erase_cap"]+1]) for j in p["legal"])
            need((excluded,corrupt,unavailable,excluded or corrupt or unavailable)==(r["excluded"],r["corrupt_payload"],r["unavailable"],r["violation"]),"contract flags")
            scale=max(max(row) for row in p["losses"])
            need(r["scale"]==scale and close(r["normalized"],(damage+spend)/scale) and r["absolute"]==damage+9-p["losses"][truth][0],"regret/score")
            if r["arm"] in ("native","ungrouped","oracle_symbols") and not r["violation"]:
                need(damage+spend<=cert,"failed conditional certificate")
            if r["arm"]=="native":
                counts["in_contract_decisions"]+=int(not r["violation"])
                counts["violating_decisions"]+=int(r["violation"])
            counts["decisions"]+=1
            counts["attempts"]+=len(r["requests"])
            counts["erased_attempts"]+=sum(not ch["delivered"] for ch in r["requests"])
            counts["charged"]+=spend
            counts["regret"]+=damage
            k=(r["family"],r["mode"],r["mechanics"],r["sensors"],r["arm"])
            metrics=(1,r["normalized"],r["wrong"],r["coverage"],spend,damage,int(excluded),int(r["violation"]))
            for j,v in enumerate(metrics):
                strata[k][j]+=v
            if r["mode"]=="same" and r["mechanics"] in ("familiar","changed") and r["sensors"] in ("fresh","stale"):
                primary[r["family"],r["arm"],r["index"]].append((r["normalized"],r["wrong"],r["coverage"]))
        except Exception as e:
            raise RuntimeError(("decision",n,grp,r["tick"],str(e))) from e
    need(all(v==4 for v in present.values()) and not sim.states,"incomplete episodes")
    arms=("native","joint","single","passive","independent","always","ungrouped","no_source","oracle_symbols","perfect")
    stress={("familiar","unregistered"),("familiar","alias"),("familiar","anchor"),("double","fresh"),("double","joint")}
    primary_cells={(m,s) for m in (("familiar",) if pilot else ("familiar","changed")) for s in ("fresh","stale")}
    expected={(f,i,mode,m,s,arm) for f,i in manifest for mode in ("same","closed")
              for m,s in (primary_cells | (stress if i<20 and not pilot else set())) for arm in arms}
    need(expected==set(present),"missing episode cell/arm")
    need(counts["decisions"]==runtime["counts"]["decisions"] and len(present)==runtime["counts"]["arm_episodes"],"runtime counts")
    need(set(frames.values())==set(sim.frame_ids),"unreferenced or unrecorded renderer frames")
    return {"status":"PASS","split":split,"layouts":len(manifest),"episodes":len(present),"frames":len(frames),
            "counts":dict(counts),"cell_sum_order":["decisions","normalized","wrong","coverage","spend","regret","excluded","violation"],
            "cell_sums":{"|".join(k):v for k,v in strata.items()},
            "primary":diff_stats(primary)}


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory",type=Path)
    parser.add_argument("--released-official",action="store_true")
    parser.add_argument("--output",type=Path,required=True)
    args=parser.parse_args()
    result=verify(args.directory,args.released_official)
    with args.output.open("x") as f:
        json.dump(result,f,sort_keys=True,indent=2,allow_nan=False)
        f.write("\n")
    print(json.dumps({k:result[k] for k in ("status","split","layouts","episodes","frames","counts")},sort_keys=True))


if __name__=="__main__":
    main()
