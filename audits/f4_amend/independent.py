"""Independent replay of an already completed F4 amendment audit and its paired intervals.

Never opens or generates a cohort. Public observations alone select the proposal.
Scoring, tape validation and fixture replay are separate operations.
"""
import argparse
import hashlib
import json
import math
import random
import sys
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path
from statistics import mean, stdev
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
D2 = HERE.parent / "full_f4" / "d2"
sys.path.insert(0, str(D2))
import replay as old
import compare_stats as old_stats
import world
from cohort import make_layout

BASE = ("joint","single","passive","independent","always")
EXTRA = "unshielded"
ARMS = ("native", *BASE, EXTRA, "original","ungrouped","no_source","oracle_symbols","perfect")
TREE = {"native","unshielded","ungrouped","no_source","oracle_symbols"}
FAMILIES = ("compound","fork","inspection")
PRIMARY = {(m,s) for m in ("familiar","changed") for s in ("fresh","stale")}
STRESS = {("familiar","unregistered"),("familiar","alias"),("familiar","anchor"),("double","fresh"),("double","joint")}
FIELDS = ("generator_id","geometry_sha256","asset_alias_sha256","mechanic_instance_sha256")
METRICS = ("normalized","wrong","coverage")
need = old.need
read = old.read_json


def joint_masses(pub, symbols, calibration, family):
    data = calibration["by_family"][family]
    visible = [i for i,s in enumerate(symbols) if s is not None]
    mask = str(sum(1<<i for i in visible))
    size = 2**len(visible)
    pooled = data["patterns"].get(mask,{})
    lag = "delayed" if pub["sensor_ticks"][0] < max(pub["sensor_ticks"]) else "current"
    conditional = data["by_age"][lag]["patterns"].get(mask,{})
    weights = []
    for w,expect in enumerate(pub["expected"]):
        pattern = str(sum(1<<i for i in visible if symbols[i] != expect[i]))
        rate = (1+pooled.get(pattern,0))/(size+sum(pooled.values()))
        weights.append((data["prior"][w]+1)*(conditional.get(pattern,0)+size*rate))
    return weights


def legacy_tree(offer, cap):
    _, fallback, _, _, choice, after, _ = offer
    tree = {"act":fallback}
    if choice is not None:
        for _ in range(cap+1):
            tree = {"ask":choice, "replies":[{"act":a} for a in after], "erased":tree}
    return tree


def optimize(p, weights, offer, budget, tick, horizon, availability, variant):
    """Rebuild the precommitted statistical proposal, enumerating actions and query choices."""
    fallback = legacy_tree(offer,p["erase_cap"])
    if variant == "native":
        return fallback
    need(variant in {"certified","certified_myopic","terminal","joint","shadow"}, "unknown proposal")
    restricted = variant in {"certified","certified_myopic","terminal"}
    scarcity = variant in {"certified","shadow"}
    cap = p["erase_cap"]+1
    left = max(0,horizon-1-tick)
    def penalty(balance):
        target = 2*left
        return max(0,target-balance)**2 / (2*max(target,1)) if scarcity else 0.
    def choose(ws, required, balance, attempts, tried, fixed):
        mass = sum(weights[w] for w in ws)
        spent = budget-balance
        best, tree = math.inf, None
        if fixed is None or "act" in fixed:
            for a in range(4):
                if restricted and any(p["losses"][w][a]+spent>offer[3] for w in required):
                    continue
                risk = sum(p["losses"][w][a]*weights[w] for w in ws)/mass if mass else 0.
                if risk < best:
                    best, tree = risk, {"act":a}
        if not attempts or (fixed is not None and "act" in fixed):
            return best, tree
        checks = sorted(p["legal"]) if fixed is None else [fixed["ask"]]
        for q in checks:
            price = p["prices"][q]
            next_balance = balance-price
            if next_balance<0 or (restricted and required and spent+price>offer[3]):
                continue
            cells = [[w for w in ws if p["replies"][w][q]==v] for v in (0,1)]
            if fixed is None and not all(cells):
                continue
            mandatory = tried.count(q)+1>=cap
            ready = 1. if mandatory else availability
            subtotal = float(price) + penalty(next_balance) - penalty(balance)
            answers = []
            for bit,cell in enumerate(cells):
                must = [w for w in required if p["replies"][w][q]==bit]
                child = None if fixed is None else fixed["replies"][bit]
                value, response = choose(cell,must,next_balance,attempts-1,(*tried,q),child)
                if response is None:
                    break
                answers.append(response)
                if mass:
                    subtotal += ready*(sum(weights[w] for w in cell)/mass)*value
            if len(answers)!=2:
                continue
            child = None if fixed is None else fixed["erased"]
            value, missing = choose(ws, [] if mandatory else required, next_balance, attempts-1, (*tried,q), child)
            if missing is not None:
                subtotal += (1-ready)*value
                if subtotal < best-1e-10:
                    best, tree = subtotal, {"ask":q,"replies":answers,"erased":missing}
        return best, tree
    _, plan = choose(list(range(len(weights))),offer[0] if restricted else [], budget,cap,(),
                     fallback if variant=="terminal" else None)
    need(plan is not None,"empty public strategy")
    return plan


def exhaustive_gate(p, worlds, tree, budget):
    """Check all branches and enumerate all truthful traces for each fixed compatible world."""
    def safe(node,money,fuel):
        if set(node)=={"act"}:
            return type(node["act"]) is int and 0<=node["act"]<4
        if set(node)!={"ask","replies","erased"} or len(node["replies"])!=2:
            return False
        q = node["ask"]
        if type(q) is not int or q not in p["legal"] or not fuel or p["prices"][q]>money:
            return False
        return all(safe(child,money-p["prices"][q],fuel-1) for child in [*node["replies"],node["erased"]])
    def worst(w,node,spend,unanswered,delivered):
        if "act" in node:
            return spend+p["losses"][w][node["act"]]
        q = node["ask"]
        cost = spend+p["prices"][q]
        truthful = node["replies"][p["replies"][w][q]]
        result = worst(w,truthful,cost,unanswered,delivered|{q})
        if q in delivered or unanswered.count(q)<p["erase_cap"]:
            result = max(result,worst(w,node["erased"],cost,(*unanswered,q),delivered))
        return result
    return safe(tree,budget,p["erase_cap"]+1),max((worst(w,tree,0,(),set()) for w in worlds),default=0)


def verifier(fit, selection):
    @lru_cache(32768)
    def model(encoded, symbols, family, budget, variant):
        p = json.loads(encoded)
        offer = old.independent_offer(p,symbols,"native",budget)
        weights = joint_masses(p,symbols,fit,family)
        tree = optimize(p,weights,offer,budget,max(p["sensor_ticks"]),fit["horizon"],fit["availability"],variant)
        safe, risk = exhaustive_gate(p,offer[0],tree,budget)
        accepted = safe and risk<=offer[3]
        return offer,tree,accepted,risk
    def verify(r):
        arm = r["arm"]
        if arm not in TREE:
            view = dict(r,arm="native") if arm=="original" else r
            return old.independent_moves(view,fit)
        p = {k:r["public"][k] for k in ("expected","losses","source_losses","replies","groups","prices",
                                         "legal","fault_cap","erase_cap","sensor_ticks")}
        if arm=="ungrouped":
            p["groups"] = [[i] for i in range(len(r["symbols"]))]
        if arm=="no_source":
            p["losses"] = p["source_losses"]
        variant = selection["unshielded"] if arm=="unshielded" else selection["variant"]
        offer,tree,accepted,risk = model(json.dumps(p,separators=(",",":")),tuple(r["symbols"]),r["family"],
                                         r["budget"],variant)
        need(tree==r["proposal"],("public proposal reoptimization",variant,tree,r["proposal"]))
        need(accepted==r["accepted"] and risk==r["treeRisk"],"all-branch native acceptance or cost")
        plan = tree if accepted or arm=="unshielded" else legacy_tree(offer,p["erase_cap"])
        need(plan==r["selected_plan"],"selected tree/fallback")
        for t in r["requests"]:
            need(plan.get("ask")==t["q"],"actual query")
            plan = plan["replies"][t["payload"]] if t["delivered"] else plan["erased"]
        need(plan=={"act":r["action"]},"actual terminal branch")
        return (*offer[:1], offer[2], offer[3], offer[4], offer[5], offer[1], sum(t["price"] for t in r["requests"]))
    return verify


def known_manifests(pilot):
    known = {k:set() for k in FIELDS}
    def visit(item):
        if isinstance(item, dict):
            for k in FIELDS:
                if isinstance(item.get(k),str):
                    known[k].add(item[k])
            for sub in item.values():
                visit(sub)
        elif isinstance(item,list):
            for sub in item:
                visit(sub)
    for filename in ("encoder_pilot_v1.json","CONTROL_FIT.json"):
        visit(read(D2/filename))
    for folder in ([D2/"public_pilot",D2/"official"] + ([] if pilot else [HERE/"pilot"])):
        for item in old.rows(folder/"layouts.jsonl.gz"):
            visit(item)
    return known


def primary_intervals(clusters):
    # The same independent layout draws produce both max-|t| reference distributions.
    series = {}
    for f in FAMILIES:
        ids = sorted(i for fam,arm,i in clusters if fam==f and arm=="native")
        for arm in (*BASE,EXTRA):
            for j,metric in enumerate(METRICS):
                sign = -1 if metric=="coverage" else 1
                vals = []
                for i in ids:
                    base, opponent = clusters[f,"native",i],clusters[f,arm,i]
                    need(set(base)==PRIMARY and set(opponent)==PRIMARY,"incomplete primary layout")
                    vals.append(mean(sign*(mean(x[j] for x in opponent[cell])-mean(x[j] for x in base[cell]))
                                     for cell in sorted(PRIMARY)))
                m = mean(vals)
                sd = stdev(vals)
                se = sd/math.sqrt(len(vals))
                series[f,arm,metric] = (vals,m,sd,se)
    rng = random.Random(44017)
    samples = {"original45":[], "expanded54":[]}
    for _ in range(2500):
        maxima = [0.,0.]
        for f in FAMILIES:
            n = len(series[f,"joint","normalized"][0])
            draws = [rng.randrange(n) for _ in range(n)]
            for arm in (*BASE,EXTRA):
                for metric in METRICS:
                    vals,m,sd,se = series[f,arm,metric]
                    if se:
                        deviation = abs(sum(vals[i]-m for i in draws)/n)/se
                        maxima[arm==EXTRA] = max(maxima[arm==EXTRA],deviation)
        samples["original45"].append(maxima[0])
        samples["expanded54"].append(max(maxima))
    results = {}
    for name,distribution in samples.items():
        c = sorted(distribution)[math.ceil(.95*len(distribution))-1]
        tables = {}
        for (f,arm,metric),(vals,m,sd,se) in series.items():
            if arm==EXTRA and name=="original45":
                continue
            lower,upper = m-c*se,m+c*se
            floor = .05 if metric=="normalized" else -.01
            tables["|".join((f,arm,metric))] = {"mean":m,"lower":lower,"upper":upper,"se":se,"sd":sd,
                "n":len(vals),"width":upper-lower,"threshold":floor,"clears":lower>floor}
        results[name] = {"critical":c,"coordinates":tables,"all_clear":all(v["clears"] for v in tables.values())}
    return results


def run(phase):
    pilot = phase=="pilot"
    folder = HERE/phase
    info = read(folder/"execution.json")
    need(info["public_pilot"]==pilot,"wrong cohort mode")
    if pilot:
        key = "public-amend-rehearsal-v1"
    else:
        key = read(folder/"opening.json")["seed_hex"]
        need(old.h(bytes.fromhex(key))==read(HERE/"COMMITMENT.json")["sha256"],"commitment mismatch")
        need(info["source_lock"]==old.h((HERE/"LOCK.json").read_bytes()),"execution lock differs")
    must = {"layouts.jsonl.gz","decisions.jsonl.gz","frames.jsonl.gz"}
    need(set(info["digests"])==must,"missing digest or unexpected trace artifact")
    for k in must:
        need(old.h((folder/k).read_bytes())==info["digests"][k],("receipt changed",k))
    manifest = {}
    known = known_manifests(pilot)
    geometry = set()
    for layout in old.rows(folder/"layouts.jsonl.gz"):
        identity = layout["family"],layout["index"]
        need(identity not in manifest,"duplicate manifest")
        need(all(layout[f] not in known[f] for f in FIELDS),"overlap with development data")
        need(layout["geometry_sha256"] not in geometry,"duplicate instance geometry")
        manifest[identity] = layout
        geometry.add(layout["geometry_sha256"])
    indices = range(300,303) if pilot else range(100,200)
    need(set(manifest)=={(f,i) for f in FAMILIES for i in indices},"missing layout")
    sim = old.Reproduce("test",key,manifest)
    sim.w = SimpleNamespace(make_layout=lambda split,family,index,k:make_layout(family,index,k),Episode=world.Episode)
    frames = old.summarize_inputs(old.rows(folder/"frames.jsonl.gz"))
    need(len(frames)==info["frame_count"],"frame count")
    sensor = old.sensor_decoder(read(D2/"encoder_v1.json"),frames)
    move = verifier(read(D2/"CONTROL_FIT.json"),read(HERE/"SELECTION.json"))
    budgets = {}
    clusters = defaultdict(lambda:defaultdict(list))
    counts, decisions = Counter(),Counter()
    last_pair,evidence = None,None
    for i,r in enumerate(old.rows(folder/"decisions.jsonl.gz")):
        grp = tuple(r[k] for k in ("family","index","mode","mechanics","sensors","arm"))
        f,index,mode,m,s,arm = grp
        tick = r["tick"]
        try:
            need(r["episode_seed"]==world.seed("d2-episode-v1",key,f,index),"episode seed")
            need(tick==decisions[grp] and r["budget"]==budgets.get(grp,8),"depth/budget chain")
            decisions[grp]+=1
            budgets[grp]=r["budget_after"]
            p,private = r["public"],r["audit"]
            if mode=="same":
                pair = (*grp[:5],tick)
                if last_pair==pair:
                    need((p,private)==evidence,"same-path arm views differ")
                last_pair,evidence = pair,(p,private)
            sim.step(r)
            syms,conf = sensor(p["rgb_sha256"],p["prev_rgb_sha256"],tuple(p["messages"]),tuple(p["prev_messages"]))
            need(r["learned_symbols"]==syms and len(r["confidence"])==4 and
                 all(old.close(x,y) for x,y in zip(r["confidence"],conf)),"independent perception")
            need(r["symbols"]==(private["oracle_symbols"] if arm=="oracle_symbols" else syms),"observed symbols")
            loss = old.verify_physics(r,"test")
            ws,passive,cert,q,after,fallback,spend = move(r)
            need((ws,passive,cert,q,after,fallback)==tuple(r[k] for k in ("candidates","passive_risk","certificate",
                "choice","afterReply","fallback")),"offer/fallback receipts")
            truth = private["truth"]
            ch = private["channels"]
            excluded = truth not in ws
            corrupt = any(ch[q]["payload"]!=p["replies"][truth][q] for q in p["legal"])
            absent = any(not any(ch[q]["tape"][:1+p["erase_cap"]]) for q in p["legal"])
            violation = excluded or corrupt or absent
            need((excluded,corrupt,absent,violation)==tuple(r[k] for k in
                ("excluded","corrupt_payload","unavailable","violation")),"contract flags")
            scale = max(max(row) for row in p["losses"])
            need(r["scale"]==scale and old.close(r["normalized"],(loss+spend)/scale)
                 and r["absolute"]==loss+9-p["losses"][truth][0],"scores")
            if arm in {"native","original","oracle_symbols","ungrouped"} and not violation:
                need(loss+spend<=cert,"in-contract realized guarantee")
            if arm in TREE:
                counts["reoptimized_trees"]+=1
                counts["accepted_"+arm]+=int(r["accepted"])
                counts["rejected_"+arm]+=int(not r["accepted"])
            counts["decisions"]+=1
            counts["charges"]+=spend
            counts["attempts"]+=len(r["requests"])
            counts["erased_attempts"]+=sum(not req["delivered"] for req in r["requests"])
            if mode=="same" and (m,s) in PRIMARY and arm in {"native",*BASE,EXTRA}:
                clusters[f,arm,index][m,s].append((r["normalized"],r["wrong"],r["coverage"]))
        except Exception as exc:
            raise ValueError(("row",i,grp,tick,str(exc))) from exc
    expected = {(f,i,mode,m,s,arm) for f,i in manifest for mode in ("closed","same")
                for m,s in (PRIMARY|(STRESS if pilot or i<120 else set())) for arm in ARMS}
    need(set(decisions)==expected and all(n==4 for n in decisions.values()),"incomplete arm/condition/episode")
    need(len(expected)==info["counts"]["arm_episodes"] and len(manifest)==info["counts"]["layouts"]
         and counts["decisions"]==info["counts"]["decisions"],"execution counts")
    need(not sim.states and set(frames.values())==set(sim.frame_ids),"incomplete physical replay")
    return {"status":"PASS","phase":phase,"layouts":len(manifest),"frames":len(frames),"episodes":len(expected),
            "counts":dict(counts),"trace_digests":info["digests"],"primary":primary_intervals(clusters)}


def verify_statistics(folder, result, file):
    need(file.resolve()==(folder/"analysis.json").resolve(),"wrong primary report")
    report = read(file)
    means,cells,modes = old_stats.collect(folder)
    tables = (
        ("arm_levels",means,("family","mode","mechanics","sensors","arm"),"mean"),
        ("cell_contrasts",cells,("family","mode","mechanics","sensors","control"),"metrics"),
        ("mode_aggregate_contrasts",modes,("family","mode","control"),"metrics"),
    )
    summary = {}
    for name,expected,fields,column in tables:
        observed = set()
        for record in report[name]:
            key = tuple(record[k] for k in fields)
            need(key not in observed and key in expected,"duplicate/unexpected reported cell")
            observed.add(key)
            old_stats.verify_entry(record[column],expected[key],(name,*key))
        need(observed==set(expected),"missing reported comparison")
        summary[name] = len(observed)*len(old_stats.FIELDS)
    for label,reference in (("original_five","original45"),("all_six","expanded54")):
        independent = result["primary"][reference]
        official = report[label]
        need(old.close(independent["critical"],official["critical"],1e-8),"max-t critical value")
        observed = set()
        count = 0
        for group in official["entries"]:
            passed = []
            for metric in METRICS:
                key = "|".join((group["family"],group["control"],metric))
                need(key not in observed,"duplicate simultaneous coordinate")
                observed.add(key)
                expected = independent["coordinates"][key]
                old_stats.verify_entry(group["metrics"][metric],expected,(label,key))
                passed.append(expected["clears"])
            need(group["joint_gate"]==all(passed),"family/control joint gate")
            count += all(passed)
        need(observed==set(independent["coordinates"]),"missing simultaneous coordinate")
        need(count==official["cleared"] and independent["all_clear"]==official["passed"],"roster gate")
        summary[label] = {"coordinates":len(observed),"cleared":count,"passed":independent["all_clear"]}
    verdict = "REHEARSAL" if result["phase"]=="pilot" else (
        "PASS" if all(group["all_clear"] for group in result["primary"].values()) else "UNMET")
    need(verdict==report["verdict"],"incorrect aggregate verdict")
    return dict(summary,verdict=verdict,analysis_sha256=old.h(file.read_bytes()))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase",choices=("pilot","official"))
    parser.add_argument("--compare",type=Path,required=True)
    args = parser.parse_args()
    folder = HERE/args.phase
    if args.phase=="official":
        files = read(HERE/"LOCK.json")["files"]
        for name,digest in files.items():
            need(old.h((ROOT/name).read_bytes())==digest,("locked file changed",name))
    result = run(args.phase)
    result["statistical_replay"] = verify_statistics(folder,result,args.compare)
    with (folder/"independent.json").open("x") as f:
        json.dump(result,f,sort_keys=True,indent=2,allow_nan=False)
        f.write("\n")
    print(json.dumps({k:result[k] for k in ("status","phase","layouts","episodes","counts","statistical_replay")},
                     sort_keys=True),flush=True)


if __name__=="__main__":
    main()
