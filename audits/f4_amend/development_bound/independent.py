"""Development-only optimistic cost lower bound for depth-two certified decisions.

This evaluator intentionally uses the recorded truth and all potential contact results.
It cannot be used as a public decision rule. It computes which actions can occur on a
single realized path of a legal tree whose other branches satisfy the old certificate.
Integer arithmetic handles certificate checks; fractions handle cross-tick normalization.
"""
from collections import defaultdict
from fractions import Fraction
from functools import lru_cache
import gzip
import hashlib
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
RELEASE = HERE.parents[1] / "full_f4/d2/official/decisions.jsonl.gz"
EXPECTED_HASH = "72118659e8c575cf2d4c6aa3af0adfbb8cd26a198a9f46313a47be93c1c3813c"
PRIMARY = {(m, s) for m in ("familiar", "changed") for s in ("fresh", "stale")}


def realized_outcomes(row):
    """Return a function mapping a starting budget to all attainable (spend, regret)."""
    public = row["public"]
    truth = row["audit"]["truth"]
    channels = row["audit"]["channels"]
    prices = public["prices"]
    checks = public["legal"]
    losses = public["losses"]
    actions = range(len(losses[0]))
    seats = tuple(w for w, expected in enumerate(public["expected"]) if
                  sum(any(row["symbols"][i] is not None and row["symbols"][i] != expected[i]
                          for i in group) for group in public["groups"]) <= public["fault_cap"])
    assert list(seats) == row["candidates"]
    assert public["erase_cap"] == 1 and all(len(channels[q]["tape"]) == 2 for q in checks)
    assert truth in seats and not row["violation"]
    assert all(channels[q]["payload"] == public["replies"][truth][q] for q in checks)
    assert all(any(channels[q]["tape"]) for q in checks)

    @lru_cache(None)
    def action_risk(worlds, a):
        return max((losses[w][a] for w in worlds), default=0)

    @lru_cache(None)
    def stop_risk(worlds):
        return min(action_risk(worlds, a) for a in actions)

    @lru_cache(None)
    def possible_worlds(worlds, q, outcome, first):
        if outcome == -1:
            # An erased first purchase forces delivery if that contact is tried again.
            return () if first == (q, -1) else worlds
        return tuple(w for w in worlds if public["replies"][w][q] == outcome)

    def actual(q, first):
        slot = int(first is not None and first[0] == q)
        return channels[q]["payload"] if channels[q]["tape"][slot] else -1

    @lru_cache(None)
    def unused_branch_succeeds(worlds, allowance, risk_left, first):
        # After a root purchase a non-realized branch can stop or make one more purchase.
        if not worlds or stop_risk(worlds) <= risk_left:
            return True
        for q in checks:
            if prices[q] > allowance:
                continue
            for result in (-1, 0, 1):
                cell = possible_worlds(worlds, q, result, first)
                if cell and stop_risk(cell) + prices[q] > risk_left:
                    break
            else:
                return True
        return False

    def certificate(budget):
        bound = stop_risk(seats)
        for q in checks:
            reserve = 2 * prices[q]
            if reserve <= budget:
                by_reply = [stop_risk(possible_worlds(seats, q, v, None)) for v in (0, 1)]
                bound = min(bound, reserve + max(by_reply))
        return bound

    assert row["certificate"] == certificate(row["budget"])

    def collect(budget):
        limit = certificate(budget)
        pairs = set()

        def record_leaf(worlds, spend):
            for a in actions:
                if not worlds or spend + action_risk(worlds, a) <= limit:
                    pairs.add((spend, losses[truth][a]))

        record_leaf(seats, 0)
        for first_q in checks:
            price = prices[first_q]
            if price > budget:
                continue
            observed = actual(first_q, None)
            first = (first_q, observed)
            if not all(unused_branch_succeeds(possible_worlds(seats, first_q, other, None),
                                              budget-price, limit-price, (first_q,other))
                       for other in (-1,0,1) if other != observed):
                continue
            live = possible_worlds(seats, first_q, observed, None)
            record_leaf(live, price)
            for second_q in checks:
                spent = price + prices[second_q]
                if spent > budget:
                    continue
                final = actual(second_q, first)
                for other in (-1,0,1):
                    if other == final:
                        continue
                    cell = possible_worlds(live, second_q, other, first)
                    if cell and spent + stop_risk(cell) > limit:
                        break
                else:
                    record_leaf(possible_worlds(live, second_q, final, first), spent)
        assert pairs
        if budget == row["budget"]:
            assert (row["spend"],row["regret"]) in pairs
        return pairs
    return collect


def totals(rows):
    # Each prefix state is the actual available balance. Use exact normalized cost.
    best = {8: Fraction(0)}
    for tick, r in enumerate(sorted(rows, key=lambda v:v["tick"])):
        assert r["tick"] == tick
        possible = realized_outcomes(r)
        next_best = {}
        for b, past in best.items():
            for spend, regret in possible(b):
                new_balance = b - spend
                score = past + Fraction(regret + spend, r["scale"])
                if new_balance not in next_best or score < next_best[new_balance]:
                    next_best[new_balance] = score
        best = next_best
    assert len(rows) == 4
    return min(best.values())


def run():
    assert hashlib.sha256(RELEASE.read_bytes()).hexdigest() == EXPECTED_HASH
    episodes = defaultdict(list)
    other_cost = defaultdict(Fraction)
    with gzip.open(RELEASE, "rt") as src:
        for line in src:
            r = json.loads(line)
            arm, condition = r["arm"], (r["mechanics"], r["sensors"])
            if arm not in ("native","joint") or r["mode"] != "same" or condition not in PRIMARY:
                continue
            key = (r["family"], r["index"], *condition)
            if arm == "native":
                episodes[key].append(r)
            else:
                other_cost[key] += Fraction(r["regret"]+r["spend"], r["scale"])
    assert len(episodes) == 1200 and episodes.keys() == other_cost.keys()
    by_family = defaultdict(Fraction)
    joint_family = defaultdict(Fraction)
    values = []
    for key, rows in sorted(episodes.items()):
        value = totals(rows)
        by_family[key[0]] += value
        joint_family[key[0]] += other_cost[key]
        values.append([*key,str(value)])
    families = {k: dict(min_cost_sum=str(v),min_cost_mean=float(v/1600),
                        joint_mean=float(joint_family[k]/1600),
                        ceiling_mean=float((joint_family[k]-v)/1600)) for k,v in by_family.items()}
    return dict(status="PASS",primary_opportunities=4800,development_receipt=EXPECTED_HASH,
                episodes=values,episode_sum_digest=hashlib.sha256(json.dumps(values,separators=(",",":")).encode()).hexdigest(),
                families=families)


if __name__ == "__main__":
    result=run()
    with (HERE/"verify.json").open("x") as out:
        json.dump(result,out,sort_keys=True,indent=2);out.write("\n")
    print(json.dumps(result["families"],indent=2))
