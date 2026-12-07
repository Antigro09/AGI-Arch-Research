"""Certificate-constrained retrospective lower bound on the first released D2 split."""
import argparse
from collections import defaultdict
from fractions import Fraction
from functools import lru_cache
import gzip
import hashlib
import json
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
AMEND = HERE.parent
ROOT = AMEND.parents[1]
sys.path.insert(0, str(AMEND))
from contender import original_contract
from policy import pack_request

RELEASE = ROOT / "audits/full_f4/d2/official/decisions.jsonl.gz"
SELECTION = AMEND / "development_v1/traces.jsonl.gz"
GATE = ROOT / ".lake/f4tree/bin/f4tree"

def rows(path):
    with gzip.open(path, "rt") as stream:
        for line in stream:
            yield json.loads(line)

def possible_costs(row, balance):
    """Map realized spend to least regret and a complete, certifiable witness tree."""
    req = pack_request(row["public"], row["symbols"], balance, "native")
    worlds, limit, _ = original_contract(req, 1)
    audit = row["audit"]
    prices, replies, losses = req["prices"], req["replies"], req["losses"]
    assert req["erase"] == 1 and not row["violation"]
    assert audit["truth"] in worlds

    def explore(cell, history, paid):
        results = {}
        def keep(spend, regret, tree):
            if spend not in results or regret < results[spend][0]:
                results[spend] = regret, tree
        for action in range(len(losses[0])):
            if all(paid + losses[w][action] <= limit for w in cell):
                keep(paid, losses[audit["truth"]][action], {"act":action})
        if len(history) == 2:
            return results
        for q in req["legal"]:
            charge = paid + prices[q]
            if charge > balance or (cell and charge > limit):
                continue
            prior = [outcome for port, outcome in history if port == q]
            # E=1. The same port cannot erase twice before its first success.
            erased_cell = () if prior == [None] else cell
            child_cells = (erased_cell, *(tuple(w for w in cell if replies[w][q] == v)
                                         for v in (0, 1)))
            children = [explore(ws, history + ((q, v),), charge)
                        for ws, v in zip(child_cells, (None, 0, 1))]
            if not all(children):
                continue
            # Every off-path branch must have a legal certified completion.
            defaults = [next(iter(options.values()))[1] for options in children]
            wire = audit["channels"][q]
            observed = 1 + wire["payload"] if wire["tape"][len(prior)] else 0
            for spend, (regret, path) in children[observed].items():
                branches = defaults.copy()
                branches[observed] = path
                keep(spend, regret, {"ask":q,"erased":branches[0],"replies":branches[1:]})
        return results
    return explore(worlds, (), 0)

def optimal_episode(episode):
    @lru_cache(None)
    def best(tick, balance):
        if tick == 4:
            return Fraction(0), ()
        row = episode[tick]
        optimal = None
        for spend, (regret, tree) in possible_costs(row, balance).items():
            future, suffix = best(tick+1, balance-spend)
            priced = Fraction(regret+spend, row["scale"]) + future
            if optimal is None or priced < optimal[0]:
                optimal = priced, ((spend,regret,tree), *suffix)
        if optimal is None:
            raise ValueError("missing original feasible plan")
        return optimal
    return best(0, 8)

def check_native(proc, row, budget, spend, regret, tree):
    req = pack_request(row["public"], row["symbols"], budget, "native")
    channels = [{"tape":c["tape"], "payload":c["payload"]} for c in row["audit"]["channels"]]
    packet = dict(public=dict(req,replyCount=1,plan=tree),channels=channels)
    proc.stdin.write(json.dumps(packet, separators=(",",":"))+"\n")
    proc.stdin.flush()
    native = json.loads(proc.stdout.readline())
    _, limit, _ = original_contract(req, 1)
    assert native["accepted"] and native["plan"] == tree and native["certificate"] == limit
    assert native["spend"] == spend and native["treeRisk"] <= limit
    assert row["public"]["losses"][row["audit"]["truth"]][native["action"]] == regret

def main(output):
    episodes = defaultdict(dict)
    for row in rows(RELEASE):
        if (row["mode"] == "same" and row["arm"] == "native" and
            row["mechanics"] in ("familiar","changed") and row["sensors"] in ("fresh","stale")):
            key = (row["family"],row["index"],row["mechanics"],row["sensors"])
            assert row["tick"] not in episodes[key]
            episodes[key][row["tick"]] = row
    assert len(episodes) == 1200
    totals = defaultdict(lambda: defaultdict(Fraction))
    controls = defaultdict(lambda: defaultdict(Fraction))
    for row in rows(SELECTION):
        family, index, mechanics, sensors, tick = row["id"]
        key = (family,index,mechanics,sensors)
        scale = episodes[key][tick]["scale"]
        controls[key][row["arm"]] += Fraction(row["regret"]+row["spend"],scale)

    evidence = []
    with subprocess.Popen([str(GATE),"--audit"], stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE, text=True, bufsize=1) as proc:
        for key, episode in sorted(episodes.items()):
            assert set(episode)==set(range(4))
            floor, path = optimal_episode(episode)
            assert floor <= controls[key]["certified_myopic"]
            balance = 8
            for tick, (spend, regret, tree) in enumerate(path):
                check_native(proc, episode[tick], balance, spend, regret, tree)
                balance -= spend
            assert balance >= 0
            evidence.append([*key,floor.numerator,floor.denominator])
            family = key[0]
            totals[family]["certified_floor"] += floor
            for arm in ("certified_myopic","native","joint"):
                totals[family][arm] += controls[key][arm]
        proc.stdin.close()
        if proc.wait(timeout=30):
            raise RuntimeError("native execution failed")
    summaries = {}
    for family, sums in totals.items():
        count = 4 * sum(key[0]==family for key in episodes)
        assert count == 1600
        means = {k:v/count for k,v in sums.items()}
        means["max_benefit_over_joint"] = means["joint"]-means["certified_floor"]
        means["contender_minus_floor"] = means["certified_myopic"]-means["certified_floor"]
        summaries[family] = {k:float(v) for k,v in means.items()}
    receipt=dict(episodes=len(episodes),native_witnesses=4800,summary=summaries,
                 inputs={str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest()
                         for p in (RELEASE,SELECTION,GATE)},episode_floor_sums=evidence)
    with output.open("x") as f:
        json.dump(receipt,f,sort_keys=True,indent=2); f.write("\n")
    print(json.dumps(summaries,sort_keys=True))

if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("output",type=Path)
    main(ap.parse_args().output)

