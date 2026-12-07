"""Direct public-wire challenge using explicit finite availability tapes."""
import argparse
from collections import Counter
from hashlib import sha256
from itertools import product
import json
from pathlib import Path
import subprocess

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
EXE = ROOT / ".lake/f4tree/bin/f4tree"


def act(a):
    return {"act": a}


def ask(q, miss, zero, one):
    return {"ask": q, "erased": miss, "replies": [zero, one]}


def execute(tree, prices, tapes, payloads):
    cursor = Counter()
    spend = attempts = 0
    events = []
    while "ask" in tree:
        q = tree["ask"]
        slot = cursor[q]
        cursor[q] += 1
        # A missing finite slot incurs zero charge under F4Tree.execute.
        flag = tapes[q][slot] if slot < len(tapes[q]) else None
        if flag is not None:
            spend += prices[q]
            attempts += 1
        events.append([q, slot, flag, payloads[q] if flag else None])
        tree = tree["replies"][payloads[q]] if flag else tree["erased"]
    return tree["act"], spend, attempts, events


def candidates(req):
    def mismatches(w):
        return sum(any(v is not None and req["expected"][w][i] != v for i, v in group)
                   for group in req["groups"])
    return [w for w in range(len(req["expected"])) if mismatches(w) <= req["cap"]]


def enum(req, tree, contract=True):
    """Enumerate finite first E+1 prefix tapes per local physical contact."""
    size = req["erase"]+1
    lengths = [size] if contract else range(size+1)
    flags = [bits for n in lengths for bits in product((False, True), repeat=n)]
    ws = candidates(req) if contract else range(len(req["expected"]))
    maximum = count = 0
    for w in ws:
        if contract:
            payload_options = [req["replies"][w]]
        else:
            payload_options = tuple(product(range(req["replyCount"]+1), repeat=len(req["prices"])))
        for ts in product(flags, repeat=len(req["prices"])):
            if contract and any(not any(ts[q]) for q in req["legal"] if q < len(ts)):
                continue
            for replies in payload_options:
                a, paid, n, events = execute(tree, req["prices"], ts, replies)
                assert n <= size and paid <= req["budget"]
                assert all(q in req["legal"] for q, *_ in events)
                assert 0 <= a < len(req["losses"][w])
                maximum = max(maximum, paid+req["losses"][w][a])
                count += 1
    return maximum, count


def legacy(req):
    ws = candidates(req)
    actions = range(len(req["losses"][0]))

    def minimax(cell):
        return min((max((req["losses"][w][a] for w in cell), default=0), a) for a in actions)
    bound, a = minimax(ws)
    selected = act(a)
    for q in sorted(set(req["legal"]) & set(range(len(req["prices"])))):
        reserve = (req["erase"]+1)*req["prices"][q]
        cs = [minimax([w for w in ws if req["replies"][w][q] == v]) for v in (0, 1)]
        risk = reserve + max(b for b, _ in cs)
        if reserve <= req["budget"] and risk < bound:
            bound = risk
            selected = act(a)
            for _ in range(req["erase"]+1):
                selected = ask(q, selected, act(cs[0][1]), act(cs[1][1]))
    return bound, selected


def fixtures():
    base = dict(expected=[[0],[1]], losses=[[0,10],[10,0]], replies=[[0,0],[1,1]],
                prices=[1,1], groups=[[[0,None]]], legal=[0,1], cap=0, erase=1, budget=2,
                replyCount=1)
    zero, one = act(0), act(1)
    cut = ask(0,zero,zero,one)
    retry = ask(0, cut, zero, one)
    # Changing after independent erasures cannot borrow fairness across cables.
    independent = ask(0, ask(1,zero,zero,one), zero, one)
    # Once a query delivered, a later erasure on that same socket is legal.
    success_then_erased = ask(0, cut, zero, ask(0,zero,one,one))
    alpha = dict(expected=[[w&1] for w in range(4)], replies=[[w&1,w>>1] for w in range(4)],
                 losses=[[8]+[0 if a==w else 8 if (a>>1)==(w>>1) else 12 for a in range(4)]
                         for w in range(4)], prices=[0,0], groups=[], legal=[0,1],
                 cap=0,erase=1,budget=0,replyCount=1)
    both = ask(0, ask(1, zero, act(1), act(3)), ask(1, zero, act(1), act(3)),
               ask(1, zero, act(2), act(4)))
    q10 = ask(1, zero, zero, one)
    rows = [
        ("exact_budget_last_attempt",base,retry,True,2),
        ("zero_attempt_passive",dict(base,budget=0),zero,True,10),
        ("zero_erasure_first_attempt",dict(base,erase=0,budget=1),cut,True,1),
        ("malformed_missing_key",base,{"ask":0,"replies":[zero,one]},False,None),
        ("malformed_wrong_arity",base,{"ask":0,"replies":[zero],"erased":zero},False,None),
        ("malformed_leaf_extra_key",base,dict(act=0, ask=0),False,None),
        ("malformed_non_integer_action",base,{"act":"0"},False,None),
        ("illegal_action",base,act(2),False,None),
        ("query_id_outside_catalog",base,ask(2,zero,zero,one),False,None),
        ("too_many_attempts_on_erasure_only_branch",base,ask(0,retry,zero,one),False,None),
        ("overbudget_only_on_impossible_reply",dict(base,budget=1,groups=[[[0,0]]]),
         ask(0,zero,zero,q10),False,1),
        ("valid_id_outside_legal_menu",dict(base,legal=[0]),q10,False,11),
        ("illegal_zero_cost_query_even_when_risk_within_bound",dict(base,legal=[0],prices=[1,0]),
         ask(1,ask(1,zero,zero,one),zero,one),False,0),
        ("wellformed_but_immediate_action_exceeds_certificate",base,zero,False,10),
        ("two_unanswered_queries_may_both_erase",base,independent,False,12),
        ("postsuccess_erasure_may_still_happen",dict(base,prices=[0,0]),success_then_erased,False,10),
        ("unconstrained_branch_must_fit_even_with_no_worlds",dict(base,groups=[[[0,0]],[[0,1]]],budget=0),
         cut,False,0),
        ("certified_switch_after_success_or_erasure",alpha,both,True,8),
    ]
    return rows


def request(req):
    result = subprocess.run([str(EXE)], input=json.dumps(req)+"\n", text=True,
                            capture_output=True, timeout=8)
    if result.returncode:
        raise ValueError(result.stderr)
    return json.loads(result.stdout)


def run():
    rows = fixtures()
    reports = []
    fresh_scenarios = []
    for name, packet, proposed, accepted, expected_risk in rows:
        reply = request(dict(packet,plan=proposed))
        bound, fallback = legacy(packet)
        assert (reply["accepted"],reply["treeRisk"],reply["certificate"],reply["candidates"]) == (
                    accepted, expected_risk, bound, candidates(packet)), (name,reply)
        selected = proposed if accepted else fallback
        assert reply["plan"] == selected, (name,reply["plan"],selected)
        actual_risk, checked = enum(packet, selected)
        assert actual_risk <= bound
        _, untrusted = enum(packet,selected,False)
        reports.append(dict(case=name,request=dict(packet,plan=proposed),native=reply,
                       correct_fallback_or_accept=True,fair_world_tape_combinations=checked,
                       arbitrary_payload_and_short_tape_resource_combinations=untrusted,
                       enumerated_selected_risk=actual_risk))
        if name == "exact_budget_last_attempt":
            expected = [
                # tuple: title, availability, delivered values, action, spend, attempts, entire premise
                ("exact_full_retry",[[False,True],[False,True]],[1,1],1,2,2,True),
                ("corrupted_purchased_reply",[[True,True],[True,True]],[0,1],0,1,1,False),
                ("corrupted_unpurchased_reply",[[True,True],[True,True]],[1,0],1,1,1,False),
                ("all_explicit_erased",[[False,False],[True,True]],[1,1],0,2,2,False),
                ("empty_tape", [[],[True,True]],[1,1],0,0,0,False),
                ("one_explicit_erasure_then_empty",[[False],[True,True]],[1,1],0,1,1,False),
            ]
            for case,tapes,payloads,a,s,n,premise in expected:
                result=execute(reply["plan"],packet["prices"],tapes,payloads)
                contract=all(any(tapes[q][:packet["erase"]+1]) and payloads[q] == packet["replies"][1][q]
                             for q in packet["legal"])
                assert (result[:3],contract)==((a,s,n),premise)
                fresh_scenarios.append(dict(case=case,world=1,tapes=tapes,payloads=payloads,trace=result[3],
                    action=a,spend=s,attempts=n,contract=contract,regret=packet["losses"][1][a],
                    accepted_tree_case=name))
        if name == "certified_switch_after_success_or_erasure":
            for case,tapes,payloads,a in [
                ("switch_after_delivered",[[True,False],[True,False]],[1,1],4),
                ("switch_after_erased",[[False,True],[True,False]],[1,1],3),
                ("separate_erased_contacts",[[False,True],[False,True]],[1,1],0),
            ]:
                action,spend,n,events=execute(reply["plan"],packet["prices"],tapes,payloads)
                assert (action,spend,n,[x[0] for x in events]) == (a,0,2,[0,1])
                fresh_scenarios.append(dict(case=case,world=3,tapes=tapes,payloads=payloads,trace=events,
                    action=action,spend=spend,attempts=n,contract=True,regret=packet["losses"][3][a],
                    accepted_tree_case=name))
    # A malformed public model cannot define its hypotheses or reference bound.
    packet=rows[0][1]
    invalid = [("invalid_world_count",dict(packet,expected=[])),
               ("missing_required_public_field",{k:v for k,v in packet.items() if k!="prices"}),
               ("private_field_on_public_request",dict(packet,truth=1,prospective_tape=[True,True])),
               ("reply_outside_alphabet",dict(packet,replies=[[2,0],[1,1]]))]
    refused = []
    for name, p in invalid:
        result=subprocess.run([str(EXE)],input=json.dumps(dict(p,plan=act(0)))+"\n",text=True,capture_output=True,timeout=8)
        assert result.returncode != 0 and result.stdout == ""
        refused.append(dict(case=name,exit_code=result.returncode,stderr=result.stderr.strip(),no_executable_returned=True))
    return dict(source_sha256=sha256(Path(__file__).read_bytes()).hexdigest(),
                executable_sha256=sha256(EXE.read_bytes()).hexdigest(), wire_cases=reports,
                malformed_public_models=refused,selected_tree_channel_replays=fresh_scenarios,
                repeated_after_success="first-success obligation is discharged; enumeration permits later paid erasures",
                scopes="Native checked and rendered every program; Python executed returned trees on explicit independent tapes. Malformed public models ran in isolated processes.",
                status="PASS")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output",type=Path)
    args=parser.parse_args()
    result=run()
    if args.output:
        with args.output.open("x") as f:
            json.dump(result,f,sort_keys=True,indent=2)
            f.write("\n")
    print(json.dumps({k:len(result[k]) for k in ("wire_cases","malformed_public_models","selected_tree_channel_replays")}|{"status":result["status"],"executable":result["executable_sha256"]}))
