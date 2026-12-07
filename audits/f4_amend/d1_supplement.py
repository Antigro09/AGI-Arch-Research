"""Check method-specific D1 witnesses and independent finite strategy benchmarks from saved receipts."""
import gzip
import hashlib
import json
import sys
from collections import Counter
from functools import lru_cache
from itertools import product, zip_longest
from pathlib import Path

HERE = Path(__file__).resolve().parent
D1 = HERE.parent / "full_f4" / "d1"
sys.path.insert(0,str(D1))
from grid import cases
import score


def need(value,why):
    if not value:
        raise ValueError(why)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def exact_selected(tree, worlds, goal, legal, erase):
    # Enumerate every legal instrument's complete fair E+1 prefix independently.
    # Each world's modeled payload stays fixed through all contacts.
    prefixes = [bits for bits in product([False,True],repeat=erase+1) if any(bits)]
    worst = combinations = 0
    for assigned in product(prefixes,repeat=len(legal)):
        tape = dict(zip(legal,assigned))
        for w in worlds:
            n,charge,node = Counter(),0,tree
            while "ask" in node:
                q = node["ask"]
                delivered = tape[q][n[q]]
                n[q]+=1
                charge+=score.PRICE[q]
                node = node["replies"][score.reply(w,q)] if delivered else node["erased"]
            worst = max(worst,charge+score.loss(w,goal,node["act"]))
            combinations+=1
    return worst, combinations


@lru_cache(8192)
def capped_oracle(worlds,goal,legal,budget,erase):
    # Exact minimax for the actual per-round cap. Success frees the first-delivery
    # obligation for that instrument. Other instruments retain their own prefix.
    @lru_cache(None)
    def choose(cell,money,left,credits):
        if not cell:
            return 0
        best = min(max(score.loss(w,goal,a) for w in cell) for a in score.ACTIONS)
        if not left:
            return best
        for q in legal:
            price = score.PRICE[q]
            if price>money:
                continue
            nextmoney = money-price
            credit = list(credits)
            credit[q] = -1
            answered = tuple(credit)
            branches = [choose(tuple(w for w in cell if score.reply(w,q)==v), nextmoney,left-1,answered)
                        for v in sorted({score.reply(w,q) for w in cell})]
            if credits[q]!=0:
                credit[q] = credits[q]-1 if credits[q]>0 else -1
                branches.append(choose(cell,nextmoney,left-1,tuple(credit)))
            best = min(best,price+max(branches))
        return best
    return choose(worlds,budget,erase+1,(erase,)*len(score.TYPES))


def main():
    folder = HERE/"d1"
    raw = folder/"raw.jsonl.gz"
    receipt = json.loads((folder/"run.json").read_text())
    replay = json.loads((folder/"replay.json").read_text())
    need(receipt==replay and receipt["status"]=="PASS" and receipt["raw_sha256"]==digest(raw),
         "missing or mismatched completed run/replay")
    counts, flags, panel_counts = Counter(),Counter(),Counter()
    witnesses, tree_rows = {},[]
    prev_dup = None
    with gzip.open(raw,"rt") as f:
        for case,saved in zip_longest(cases(),(json.loads(line) for line in f)):
            need(case is not None and saved is not None,"receipt/grid length differs")
            panel,idx,size,budget,steps = case
            need(saved[:4]==[panel,idx,size,budget] and len(saved[4])==len(steps),"episode identity/length mismatch")
            panel_counts[panel]+=1
            money,spent,net,baseline,cert_total = budget,0,0,0,0
            round_flags = []
            for t,(row,step) in enumerate(zip(steps,saved[4])):
                decision,trace,act,regret,reasons,native = step
                head,goal,erase,truth = tuple(row[:12]),row[2],row[4],row[12]
                cell,fallback,passive,legal,_,_,cert,_ = score.policy(size,money,head)
                _,meta = score.replay_step(size,money,row)
                need(sorted(meta["reasons"])==reasons and cert==decision["certificate"]
                     and passive==decision["passive"] and list(cell)==decision["candidates"],"candidate/flag mismatch")
                node,used,paid = decision["plan"],Counter(),0
                for q,n,ok,bit,charge in trace:
                    need(node["ask"]==q and q in legal and n==used[q] and charge==score.PRICE[q],"contact")
                    ready = bool(row[13] & (1<<(3*q+n)))
                    payload = (row[14]>>(2*q))&3
                    need(ready==ok and bit==(payload if ready else None),"delivery")
                    if not ok and charge:
                        counts["positive_price_erased_attempts"]+=1
                    if ok and bit!=score.reply(truth,q):
                        counts["delivered_stale_replies"]+=1
                        witnesses.setdefault("selected_stale_reply",{"case":[panel,idx,t],"truth":truth,
                            "q":q,"delivered":bit,"modeled_payload":score.reply(truth,q),"flags":reasons,
                            "price":charge,"action":act,"realized_regret":regret})
                    paid+=charge
                    used[q]+=1
                    node = node["replies"][bit] if ok else node["erased"]
                need(node=={"act":act} and len(trace)<=erase+1 and paid<=money and regret==score.loss(truth,goal,act)
                     and native==dict(action=act,spend=paid,attempts=len(trace),queries=[x[0] for x in trace]),"terminal/charge")
                flagged = bool(reasons)
                need(cert<=passive and (flagged or paid+regret<=cert),"one-step guarantee")
                round_flags.append(flagged)
                flags.update(reasons)
                counts["empty_candidate_rounds"]+=not cell
                counts["admitted_multiple_fault_groups"]+=not flagged and meta["errors"]>=2
                cert_total+=cert
                baseline+=score.MAX_LOSS if flagged else passive
                spent+=paid
                net+=paid+regret
                description = {"case":[panel,idx,t],"worlds":size,"budget_before":money,
                    "public_header":list(head),"truth":truth,"candidates":list(cell),"passive_risk":passive,
                    "original_certificate":cert,"selected_tree":decision["plan"],"paid":paid,
                    "action":act,"regret":regret,"same_world_passive_regret":score.loss(truth,goal,fallback),"trace":trace}
                if (panel=="sensors" and (size,money)==(8,3) and head[:7]==(4,0,0,0,0,15,0)
                        and not any(head[7:]) and truth in (0,1) and not flagged and paid and cert<passive):
                    witnesses.setdefault("paid_world_"+str(truth),description)
                if (panel=="channels" and len(cell)==8 and head[5]==129 and goal==0 and money==9
                        and legal==(0,) and not flagged and cert==passive==12 and not trace):
                    witnesses.setdefault("nonseparating_only",description)
                if panel=="trees":
                    worst,n_tapes = exact_selected(decision["plan"],cell,goal,legal,erase)
                    optimum = capped_oracle(cell,goal,legal,money,erase)
                    historical = score.tree_minimum(cell,goal,legal,money,erase)
                    need(optimum<=worst<=cert,"selected worst-case and feasible optimum")
                    need(not decision["accepted"] or decision["treeRisk"]==worst,"accepted risk versus exhaustive tapes")
                    tree_rows.append({"index":idx,"public_header":list(head),"budget":money,"attempt_cap":erase+1,
                        "compatible_worlds":len(cell),"fair_world_tape_combinations":n_tapes,
                        "paid_candidate_realized_cost":paid+regret,"accepted":decision["accepted"],
                        "submitted_tree_risk":decision["treeRisk"],"executed_tree_exact_risk":worst,
                        "original_one_type_certificate":cert,"original_grouped_retry_oracle":historical,
                        "same_total_attempt_cap_oracle":optimum,"candidate_gap_same_cap":worst-optimum,
                        "legacy_one_type_minus_grouped_oracle":cert-historical,"selected_minus_grouped_oracle":worst-historical})
                money-=paid
                counts["rounds"]+=1
            if panel=="duplicates":
                # The 0/2 clone count alone changes. Compare the whole policy including
                # every counterfactual subtree, the realized transcript and all flags.
                other = [tuple((*s[:6],*s[7:])) for s in steps]
                if idx%2==0:
                    need(all(r[6]==0 for r in steps),"even duplicate fixture")
                    prev_dup = (idx,size,budget,other,saved[4])
                else:
                    need(all(r[6]==2 for r in steps) and prev_dup==(idx-1,size,budget,other,saved[4]),"cloning changed result")
                    counts["identical_duplicate_pairs"]+=1
                    prev_dup = None
            need(spent<=budget and net<=baseline+budget,"mixed bound")
            if not any(round_flags):
                need(net<=cert_total<=baseline,"fully in-contract episode bound")
                counts["fully_in_contract_episodes"]+=1
            if any(round_flags) and not all(round_flags):
                counts["mixed_episodes"]+=1
                if spent>0:
                    witnesses.setdefault("mixed_with_positive_spend",{"case":[panel,idx],"round_flagged":round_flags,
                        "total_priced_loss":net,"total_spend":spent,"sum_flagged_cap_or_unflagged_passive":baseline,
                        "initial_budget":budget,"mixed_upper_bound":baseline+budget})
            counts["episodes"]+=1
    need(counts["rounds"]==72126 and counts["episodes"]==70626 and counts["identical_duplicate_pairs"]==1458
         and len(tree_rows)==144 and prev_dup is None,"incomplete D1 panels")
    pair = [witnesses["paid_world_"+str(w)] for w in (0,1)]
    need(pair[0]["public_header"]==pair[1]["public_header"] and pair[0]["selected_tree"]==pair[1]["selected_tree"]
         and pair[0]["action"]!=pair[1]["action"] and all(w["paid"]>0 and w["regret"]==0 for w in pair)
         and any(w["same_world_passive_regret"]>w["paid"]+w["regret"] for w in pair),"strict paid witness")
    need(all(w in witnesses for w in ("nonseparating_only","selected_stale_reply","mixed_with_positive_spend"))
         and counts["admitted_multiple_fault_groups"]>0 and counts["empty_candidate_rounds"]>0
         and flags["unseen_truth"]>0 and counts["positive_price_erased_attempts"]>0,"missing protocol witnesses")
    report = {"status":"PASS","variant":receipt["variant"],"raw_sha256":receipt["raw_sha256"],
        "generator_sha256":digest(D1/"grid.py"),"legacy_oracle_sha256":digest(D1/"score.py"),
        "panel_episodes":dict(panel_counts),"counts":dict(counts),"flags_overlap":dict(flags),"witnesses":witnesses,
        "tree_models":{"candidate":"The selected tree is exhaustively scored over complete fair per-query E+1 flag prefixes, truthful fixed-world payloads and all compatible worlds; the candidate has at most E+1 total attempts.",
        "same_cap":"Adaptive minimax over exactly that candidate action, legal query, total attempt, budget, truthful reply and per-instrument fairness class.",
        "original_oracle":"Original D1 minimax may buy a new retry group after each successful query. It reserves E+1 attempts separately per new type, can use more than E+1 attempts over the complete tree, and waits for the first success of each group.",
        "reported_gaps":"The same-cap gap is an optimality gap. The cross-model difference compares distinct feasible strategy classes."},
        "tree_row_counts":{"rows":len(tree_rows),"equal_to_same_cap":sum(r["candidate_gap_same_cap"]==0 for r in tree_rows),
        "positive_same_cap_gap":sum(r["candidate_gap_same_cap"]>0 for r in tree_rows),
        "max_same_cap_gap":max(r["candidate_gap_same_cap"] for r in tree_rows),
        "total_world_tape_combinations":sum(r["fair_world_tape_combinations"] for r in tree_rows)},
        "tree_rows":tree_rows}
    with (folder/"supplement.json").open("x") as out:
        json.dump(report,out,sort_keys=True,indent=2,allow_nan=False)
        out.write("\n")
    print(json.dumps({k:report[k] for k in ("status","counts","tree_row_counts")},sort_keys=True))


if __name__=="__main__":
    main()
