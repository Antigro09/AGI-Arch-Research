"""Reproduce the released D2 development diagnosis. No generator or fresh split access."""
import gzip
import hashlib
import json
import sys
from collections import Counter, defaultdict
from pathlib import Path
from statistics import mean

HERE = Path(__file__).resolve().parent
D2 = HERE.parent / "full_f4" / "d2"
OFFICIAL = D2 / "official"
sys.path.insert(0, str(D2))
from policy import masses


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def load_pairs():
    records = defaultdict(dict)
    with gzip.open(OFFICIAL / "decisions.jsonl.gz", "rt") as stream:
        for line in stream:
            row = json.loads(line)
            if (row["mode"] != "same" or row["arm"] not in ("native", "joint", "perfect")
                    or row["mechanics"] not in ("familiar", "changed") or row["sensors"] not in ("fresh", "stale")):
                continue
            key = tuple(row[k] for k in ("family", "index", "mechanics", "sensors", "tick"))
            assert row["arm"] not in records[key]
            records[key][row["arm"]] = row
    assert len(records) == 4800
    return records


def terminal_action(rule, public, worlds, weights, requests):
    """Receive only purchased replies and public observation-derived candidate states or weights."""
    for req in requests:
        if req["delivered"]:
            worlds = [w for w in worlds if public["replies"][w][req["q"]] == req["payload"]]
    assert worlds
    losses = public["losses"]
    if rule == "minimax":
        risks = [max(losses[w][a] for w in worlds) for a in range(len(losses[0]))]
    else:
        total = sum(weights[w] for w in worlds)
        risks = [sum(weights[w] * losses[w][a] for w in worlds)/total for a in range(len(losses[0]))]
    return risks.index(min(risks))


def summarize(rows):
    total = len(rows)
    if total == 0:
        return {"n": 0}
    return {"n": total, "action_changes": sum(r["action_change"] for r in rows),
            **{k: sum(r[k] for r in rows) for k in
               ("native_wrong", "joint_wrong", "native_commit", "joint_commit", "native_price", "joint_price")},
            **{k: mean(r[k] for r in rows) for k in
               ("native_score", "joint_score", "native_checks_joint_decision", "joint_checks_minimax_decision",
                "decision_contribution", "acquisition_contribution", "normalized_spend_difference",
                "joint_cost_benefit") }}


def ledger_by_arm(rows):
    out = {}
    for arm in ("native", "joint"):
        armrows = [r[arm] for r in rows]
        starts = Counter()
        attempts = Counter()
        options = Counter()
        double = Counter()
        tick_budget = []
        for r in armrows:
            transcript = r["requests"]
            options.update(r["public"]["legal"])
            starts.update([str(transcript[0]["q"]) if transcript else "stop"])
            attempts.update(p["q"] for p in transcript)
            if len(transcript) == 2:
                double["same" if transcript[0]["q"] == transcript[1]["q"] else "switch"] += 1
                double["after_delivery" if transcript[0]["delivered"] else "after_erasure"] += 1
        for t in range(4):
            subset = [r for r in armrows if r["tick"] == t]
            tick_budget.append({
                "tick": t, "opportunities":len(subset), "start_budget_mean":mean(r["budget"] for r in subset),
                "end_budget_mean":mean(r["budget_after"] for r in subset),
                "start_budget_zero":sum(r["budget"] == 0 for r in subset),
                "no_affordable_legal_single_attempt":sum(
                    all(r["public"]["prices"][q] > r["budget"] for q in r["public"]["legal"]) for r in subset),
                "attempts":sum(r["attempts"] for r in subset),"spend":sum(r["spend"] for r in subset)})
        end_budgets = [r["budget_after"] for r in armrows if r["tick"] == 3]
        out[arm] = {"first_check":dict(starts),"attempts_by_check":dict(attempts),
                    "legal_opportunities_by_check":dict(options), "two_attempt_patterns":dict(double),
                    "tick":tick_budget, "end_episode_budget":dict(Counter(end_budgets))}
    return out


def main():
    input_paths = [OFFICIAL/"decisions.jsonl.gz", D2/"CONTROL_FIT.json", D2/"policy.py"]
    hashes = {p.name:digest(p) for p in input_paths}
    lock = json.loads((OFFICIAL/"source_lock.json").read_text())
    for p in input_paths[1:]:
        assert hashes[p.name] == lock["audits/full_f4/d2/" + p.name]
    fit = json.loads((D2/"CONTROL_FIT.json").read_text())
    records = load_pairs()
    groups = defaultdict(list)
    families = defaultdict(list)
    first_joint = Counter()
    base_same = same_budget = equal_selected = 0
    for (family, layout, mechanics, sensors, tick), arms in records.items():
        n, j, perfect = arms["native"], arms["joint"], arms["perfect"]
        assert n["public"] == j["public"] and n["symbols"] == j["symbols"] and n["audit"] == j["audit"]
        assert n["candidates"] == j["candidates"] and n["episode_seed"] == j["episode_seed"] and n["scale"] == j["scale"]
        base_same += 1
        same_budget += n["budget"] == j["budget"]
        first = tuple(str(r["requests"][0]["q"]) if r["requests"] else "stop" for r in (n,j))
        first_joint[first] += 1
        equal_selected += first[0] == first[1]
        pub = n["public"]
        allworlds = list(range(len(pub["losses"])))
        weights = masses(pub, n["symbols"], fit, family, "joint")
        # Rebuild the minimax support directly from public evidence, then check the native receipt.
        candidates = [w for w,predicted in enumerate(pub["expected"])
                      if sum(any(n["symbols"][i] is not None and n["symbols"][i] != predicted[i]
                                 for i in group) for group in pub["groups"]) <= pub["fault_cap"]]
        assert candidates == n["candidates"]
        acts = {}
        for buyer, trace in (("n",n),("j",j)):
            acts[buyer+"n"] = terminal_action("minimax",pub,candidates,None,trace["requests"])
            acts[buyer+"j"] = terminal_action("joint",pub,allworlds,weights,trace["requests"])
        assert acts["nn"] == n["action"] and acts["jj"] == j["action"]
        scores = {k:(pub["losses"][n["audit"]["truth"]][a]+(n if k[0]=="n" else j)["spend"])/n["scale"]
                  for k,a in acts.items()}
        assert scores["nn"] == n["normalized"] and scores["jj"] == j["normalized"]
        assert perfect["normalized"] == 0 and perfect["scale"] == n["scale"]
        decision = ((scores["nn"]-scores["nj"]) + (scores["jn"]-scores["jj"]))/2
        acquire = ((scores["nn"]-scores["jn"]) + (scores["nj"]-scores["jj"]))/2
        benefit = scores["nn"]-scores["jj"]
        assert abs(benefit-decision-acquire)<1e-12
        row = {"native_score":scores["nn"], "joint_score":scores["jj"],
               "native_checks_joint_decision":scores["nj"],"joint_checks_minimax_decision":scores["jn"],
               "decision_contribution":decision,"acquisition_contribution":acquire,
               "action_change":n["action"]!=j["action"],"native_wrong":n["wrong"],"joint_wrong":j["wrong"],
               "native_commit":n["coverage"],"joint_commit":j["coverage"],
               "native_price":n["spend"],"joint_price":j["spend"],
               "normalized_spend_difference":(n["spend"]-j["spend"])/n["scale"],
               "joint_cost_benefit":benefit}
        same = n["requests"] == j["requests"]
        evidence = ("same_paid" if n["requests"] else "same_free") if same else "different"
        for key in ("all","family/"+family,"transcript/"+evidence,"family_transcript/"+family+"/"+evidence,
                    "same_budget/"+str(n["budget"]==j["budget"]), "tick/"+str(tick),
                    "cell/"+family+"/"+mechanics+"/"+sensors):
            groups[key].append(row)
        if same and n["budget"] == j["budget"]:
            groups["identical_budget_and_transcript/"+evidence].append(row)
        families[family].append(arms)
    headroom = {f:mean(r["joint"]["normalized"] for r in rows) for f,rows in families.items()}
    for family, arms_list in families.items():
        balanced = Counter((a["native"]["index"],a["native"]["mechanics"],a["native"]["sensors"])
                           for a in arms_list)
        assert len(balanced) == 400 and set(balanced.values()) == {4}
    out = {"cost_benefit_ceiling_against_joint":headroom,"perfect_observed_zero_scores":len(records),
           "input_sha256":hashes,"pairs_same_base_evidence":base_same,"pairs_same_start_budget":same_budget,
           "pairs_same_first_check_or_stop":equal_selected,
           "first_native_then_joint":{f"{n}->{j}":v for (n,j),v in sorted(first_joint.items())},
           "checks_and_budget":ledger_by_arm(list(records.values())),
           "checks_and_budget_by_family":{f:ledger_by_arm(rows) for f,rows in families.items()},
           "summaries":{k:summarize(rows) for k,rows in sorted(groups.items())}}
    (HERE/"diagnosis.json").write_text(json.dumps(out,sort_keys=True,indent=2)+"\n")


if __name__ == "__main__":
    main()
