"""Evaluate policy proposals on released fixed-path primary development traces only."""
from argparse import ArgumentParser
from collections import Counter, defaultdict
import gzip
import hashlib
import json
from pathlib import Path
from math import fsum
import subprocess

from contender import D2, original_contract, proposal_tree
from policy import MATCHED, pack_request

HERE = Path(__file__).resolve().parent
VARIANTS = ("native", "joint", "terminal", "shadow", "certified_myopic", "certified")
ELIGIBLE = ("terminal", "certified_myopic", "certified")
PRIMARY = (("familiar", "fresh"), ("familiar", "stale"), ("changed", "fresh"), ("changed", "stale"))
METRICS = ("normalized", "wrong", "coverage")


def fmean(values):
    values = list(values)
    return fsum(values)/len(values)


class NativeVerifier:
    def __init__(self):
        binary = HERE.parents[1] / ".lake/f4tree/bin/f4tree"
        self.child = subprocess.Popen([str(binary)], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                      text=True, bufsize=1)
        self.cache = {}

    def check(self, req, tree, risk, bound):
        wire = canonical(dict(req, plan=tree, replyCount=1)).decode()
        if wire not in self.cache:
            self.child.stdin.write(wire+"\n")
            self.child.stdin.flush()
            answer = json.loads(self.child.stdout.readline())
            if not answer["accepted"] or answer["plan"] != tree or answer["certificate"] != bound or answer["treeRisk"] != risk:
                raise ValueError(("native refinement check failed", answer, risk, bound))
            self.cache[wire] = True

    def close(self):
        self.child.stdin.close()
        if self.child.wait(timeout=15):
            raise ValueError("native verifier failed")


def sha(data):
    return hashlib.sha256(data).hexdigest()


def canonical(obj):
    return json.dumps(obj, sort_keys=True, separators=(",", ":")).encode()


def measure_tree(req, tree, oblig):
    """Independent scorer for full branch legality and honest/per-query fair risk."""
    fuel = req["erase"] + 1
    actions = len(req["losses"][0])
    def visit(t, cell, used, spend, erased):
        if "act" in t:
            if not 0 <= t["act"] < actions:
                raise ValueError("invalid action")
            return max((spend + req["losses"][w][t["act"]] for w in cell), default=-1)
        q = t["ask"]
        if q not in req["legal"] or used >= fuel or spend + req["prices"][q] > req["budget"]:
            raise ValueError("tree resource violation")
        cost = spend + req["prices"][q]
        next_erased = erased.copy()
        next_erased[q] += 1
        erased_worlds = cell if next_erased[q] < fuel else ()
        risks = [visit(t["erased"], erased_worlds, used+1, cost, next_erased)]
        for v, branch in enumerate(t["replies"]):
            cells = tuple(w for w in cell if req["replies"][w][q] == v)
            risks.append(visit(branch, cells, used+1, cost, erased))
        return max(risks)
    return max(0, visit(tree, oblig, 0, 0, Counter()))


def realize(req, tree, audit):
    receipts = []
    slots = Counter()
    while "ask" in tree:
        q = tree["ask"]
        wire = audit["channels"][q]
        delivery = wire["tape"][slots[q]]
        slots[q] += 1
        payload = wire["payload"] if delivery else None
        receipts.append([q, payload, req["prices"][q]])
        tree = tree["replies"][payload] if delivery else tree["erased"]
    action = tree["act"]
    spend = sum(t[2] for t in receipts)
    regret = req["losses"][audit["truth"]][action]
    scale = max(map(max, req["losses"]))
    return dict(action=action, receipts=receipts, spend=spend, regret=regret,
                normalized=(regret+spend)/scale, wrong=int(regret>0), coverage=int(action!=0))


def signed_comparison(arm, ref):
    return dict(normalized=ref["normalized"]-arm["normalized"], wrong=ref["wrong"]-arm["wrong"],
                coverage=arm["coverage"]-ref["coverage"])


def source_rows():
    released = D2 / "official/decisions.jsonl.gz"
    with gzip.open(released, "rt") as f:
        for line in f:
            row = json.loads(line)
            if row["mode"] == "same" and (row["mechanics"], row["sensors"]) in PRIMARY:
                yield row


def evaluate(outdir):
    outdir.mkdir(exist_ok=False, parents=True)
    fit = json.loads((D2 / "CONTROL_FIT.json").read_bytes())
    levels = defaultdict(list)
    reported = {}
    resources = defaultdict(Counter)
    distinct = defaultdict(Counter)
    balances = {}
    records = []
    verifier = NativeVerifier()
    for r in source_rows():
        group = (r["family"], r["index"], r["mechanics"], r["sensors"])
        opportunity = (*group, r["tick"])
        if r["arm"] in (*MATCHED, "perfect", "native"):
            reported[(*opportunity, r["arm"])] = r["action"], r["requests"], r["budget"], r["spend"], r["regret"]
            if r["arm"] not in ("native", "joint"):
                levels[group[0], r["arm"]].append({k:r[k] for k in METRICS})
        if r["arm"] != "native":
            continue
        observed = r["learned_symbols"]
        pub = r["public"]
        family, tick = group[0], r["tick"]
        old = None
        for name in VARIANTS:
            key = (*group, name)
            balance = balances.get(key, 8)
            req = pack_request(pub, observed, balance, "native")
            worlds, bound, _ = original_contract(req, 1)
            tree = proposal_tree(pub, observed, family, fit, balance, tick, variant=name)
            risk = measure_tree(req, tree, worlds)
            if name in (*ELIGIBLE, "native") and risk > bound:
                raise ValueError(("missed original certificate", name, opportunity, risk, bound))
            if name in (*ELIGIBLE, "native"):
                verifier.check(req, tree, risk, bound)
            metrics = realize(req, tree, r["audit"])
            balances[key] = balance-metrics["spend"]
            if name == "native":
                old = tree
            counts = resources[family, name]
            counts["opportunities"] += 1
            counts["certified_at_own_budget"] += int(risk <= bound)
            counts["asked_first"] += int("ask" in tree)
            counts["spent"] += metrics["spend"]
            counts["attempts"] += len(metrics["receipts"])
            counts["erased"] += sum(t[1] is None for t in metrics["receipts"])
            counts["asks_second_distinct_type"] += int(len(set(t[0] for t in metrics["receipts"])) > 1)
            counts["different_tree_from_native_at_native_budget"] += int(tree != old)
            for q, _, _ in metrics["receipts"]:
                counts[f"check_{q}"] += 1
            distinct[family, name][sha(canonical(tree))] += 1
            levels[family, name].append({k:metrics[k] for k in METRICS})
            records.append(dict(id=opportunity, arm=name, budget=balance, tree=tree, bound=bound, risk=risk, **metrics))
    verifier.close()
    for r in records:
        if r["arm"] in ("joint", "native"):
            a, requests, budget, spend, regret = reported[(*r["id"], r["arm"])]
            receipts = [[v["q"], v["payload"], v["price"]] for v in requests]
            if (a, receipts, budget, spend, regret) != (r["action"], r["receipts"], r["budget"], r["spend"], r["regret"]):
                raise ValueError(("archived reference mismatch", r))
    means = {}
    families = sorted({family for family, _ in levels})
    for family in families:
        means[family] = {}
        for (f, name), values in levels.items():
            if f == family:
                if len(values) != 1600:
                    raise ValueError("unbalanced released primary strata")
                means[f][name] = {k:fmean(v[k] for v in values) for k in METRICS}
    comparisons = {}
    for name in ELIGIBLE:
        comparisons[name] = {
            family:{arm: signed_comparison(means[family][name], means[family][arm])
                    for arm in (*MATCHED,"shadow","native")} for family in families
        }
    # Primary selection uses signed shortfalls from the three frozen thresholds
    # at point-estimate level. Ties use normalized cost first, then order below.
    def rank(name):
        margins = [v[k] - t for family in comparisons[name].values()
                   for arm, v in family.items() if arm != "native"
                   for k, t in zip(METRICS, (.05,-.01,-.01))]
        return min(margins), -fmean(means[f][name]["normalized"] for f in families)
    ranking = sorted(ELIGIBLE,key=rank,reverse=True)
    obj = dict(
        split="released D2 only, 100 layouts/family, 4 primary cells × 4 fixed depths per layout",
        sources={p.name:sha(p.read_bytes()) for p in (Path(__file__), HERE/"contender.py",
                 D2/"official/decisions.jsonl.gz",D2/"policy.py",D2/"CONTROL_FIT.json")},
        public_inputs="original learned symbols, public packet/losses/groups/replies/prices/clock, original fitted masses and delivery probability, own remaining balance",
        normalized_free_perfect_ceiling_against_joint={f:means[f]["joint"]["normalized"] for f in families},
        selected=ranking[0], ranking=[dict(variant=s, worst_signed_margin=rank(s)[0],
                    equal_family_normalized_cost=-rank(s)[1]) for s in ranking],
        levels=means, contrasts=comparisons, matched_controls=[*MATCHED,"shadow"],
        counts={f:{s:dict(resources[f,s],distinct_trees=len(distinct[f,s])) for s in VARIANTS} for f in families},
        records=len(records), distinct_native_certification_requests=len(verifier.cache),
    )
    with (outdir/"traces.jsonl.gz").open("xb") as raw:
        with gzip.GzipFile(filename="", fileobj=raw, mode="wb", mtime=0, compresslevel=6) as dest:
            for r in records:
                dest.write(canonical(r)+b"\n")
    obj["traces_sha256"] = sha((outdir/"traces.jsonl.gz").read_bytes())
    with (outdir/"selection.json").open("x") as dest:
        json.dump(obj, dest, indent=2, sort_keys=True)
        dest.write("\n")
    print(json.dumps({k:obj[k] for k in ("selected","ranking","normalized_free_perfect_ceiling_against_joint","records")}))


if __name__ == "__main__":
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("output",type=Path)
    evaluate(parser.parse_args().output)
