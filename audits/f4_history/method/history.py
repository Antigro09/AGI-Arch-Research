"""Causal policies: the decision interface takes only public packets and paid replies."""
from collections import defaultdict
from functools import lru_cache
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
AUDITS = HERE.parents[1]
D2 = AUDITS / "full_f4" / "d2"
AMEND = AUDITS / "f4_amend"
ROOT = AUDITS.parent
sys.path.insert(0, str(AUDITS / "f4_amend"))
sys.path.insert(0, str(D2))
from contender import original_contract, request_tree
from policy import pack_request, masses
from world import access, bits

METHODS = ("aligned_static", "motion_joint", "history_aligned", "history_no_paid_memory",
           "history_support_only", "history_certified")

def candidates(pub, symbols):
    return tuple(w for w, expected in enumerate(pub["expected"])
                 if sum(any(symbols[i] is not None and symbols[i] != expected[i] for i in group)
                        for group in pub["groups"]) <= pub["fault_cap"])

def allowed_transition(before, after, w, v):
    old_locks, old_key = w % 4, w // 4
    moved = tuple(before["position"]) != tuple(after["position"])
    act = after["previous_action"]
    family, rule = before["rule_card"]
    opens = bool(act and access(family, rule, bits(w))[act-1])
    if opens != moved:
        return False
    if not moved:
        return w == v
    consumed = family == "compound" and act == 1 and (old_locks & 1)
    return not old_key or consumed or v//4 == 1

def plan_for_support(pub, symbols, weights, budget, support, availability=.78, horizon=4):
    """Return public native request, tree, original world IDs in row order, fallback flag."""
    original = pack_request(pub,symbols,budget,"native")
    ids = tuple(sorted(set(support)))
    if not ids:
        return original, original_contract(original,1)[2], tuple(range(len(weights))), True
    request = dict(original)
    for key in ("expected","losses","replies"):
        request[key] = [original[key][w] for w in ids]
    tick = max(pub["sensor_ticks"])
    local = [weights[w] for w in ids]
    if not any(local):
        local = [1.0]*len(ids)
    tree = request_tree(request, local, availability, tick, horizon, "certified_myopic")
    return request, tree, ids, False

def read_masked(symbols, expected):
    mask = sum(1<<i for i,(s,e) in enumerate(zip(symbols,expected)) if s is not None and e is not None)
    residual = sum(1<<i for i,(s,e) in enumerate(zip(symbols,expected)) if mask&(1<<i) and s!=e)
    return mask,residual

def align(tick, times, packets, path):
    # At tick zero the renderer may report a prior exposure from before the episode.
    # If the public prefix has no indexed frame, remove that slot from the likelihood.
    start = tick + 1 - len(path)
    return [packets[i-start]["expected"][path[i-start]][j] if start<=i<=tick else None
            for j,i in enumerate(times)]

@lru_cache(maxsize=2048)
def subset_codes(mask):
    return tuple(code for code in range(16) if code & mask == code)

class Memory:
    def __init__(self, fit, timing_fit, method):
        self.method = method
        self.fit = fit
        self.timing = timing_fit
        self.packets = []
        self.hard = tuple(range(8))
        self.paths = {}
        self.budget = fit["initial_budget"]

    def predict(self, pub):
        t = len(self.packets)
        prior = self.fit["by_family"][pub["rule_card"][0]]["prior"]
        if not t or self.method == "aligned_static":
            return {(w,): (1+n)/(8+sum(prior)) for w,n in enumerate(prior)}
        old = self.packets[-1]
        moved = old["position"] != pub["position"]
        family = pub["rule_card"][0]
        out = {}
        for path, prob in self.paths.items():
            w = path[-1]
            revisit = next((i for i,p in enumerate(self.packets[-len(path):])
                            if p["position"]==pub["position"]), None)
            allowed = [v for v in range(8) if allowed_transition(old,pub,w,v) and
                       (revisit is None or path[revisit]%4==v%4)]
            if not allowed:
                continue
            if not moved:
                out[(*path,w)] = prob
                continue
            locks = len({v%4 for v in allowed})
            uncertain = {v//4 for v in allowed} == {0,1}
            refill = self.timing["refill"][family]["probability"]
            for v in allowed:
                keyprob = (refill if v//4 else 1-refill) if uncertain else 1.0
                out[(*path,v)] = prob*keyprob/locks
        if not out:
            # An externally inconsistent prefix gets a fresh statistical prior.
            return {(w,): (1+n)/(8+sum(prior)) for w,n in enumerate(prior)}
        return out

    def choose(self, pub, symbols):
        tick = max(pub["sensor_ticks"])
        assert tick == len(self.packets) and tick < self.fit["horizon"]
        family = pub["rule_card"][0]
        current = candidates(pub,symbols)
        supported = current if not tick else tuple(
            v for v in current if any(allowed_transition(self.packets[-1],pub,w,v) for w in self.hard))
        self.hard = supported or current
        self.support = supported
        paths = self.predict(pub)
        raw_masses = masses(pub,symbols,self.fit,family,"joint")
        static_prior = self.fit["by_family"][family]["prior"]
        seq = [*self.packets,pub]
        age = "current" if pub["sensor_ticks"][0] == tick else "delayed"
        weights = [0.0]*8
        self.paths = {}
        for path, prior in paths.items():
            w = path[-1]
            if self.method == "motion_joint":
                emission = raw_masses[w]/(1+static_prior[w])
            else:
                expected = align(tick,pub["sensor_ticks"],seq[-len(path):],path)
                mask,error = read_masked(symbols,expected)
                counts = self.timing["emission"][age][str(mask)]
                n = len(subset_codes(mask))
                emission = (counts.get(str(error),0)+1/n)/(sum(counts.values())+1)
            mass = prior * emission
            weights[w] += mass
            self.paths[path] = mass
        total = sum(weights)
        if total:
            self.paths = {p:m/total for p,m in self.paths.items()}
        self.packets.append(pub)
        if self.method in ("history_certified","history_support_only"):
            if self.method == "history_support_only":
                weights = raw_masses
            return plan_for_support(pub,symbols,weights,self.budget,supported,
                                    self.fit["availability"],self.fit["horizon"])
        request = pack_request(pub,symbols,self.budget,"native")
        plan = request_tree(request,weights,self.fit["availability"],tick,self.fit["horizon"],"joint")
        return request,plan,tuple(range(8)),False

    def finish(self, replies):
        pub = self.packets[-1]
        self.budget -= sum(price for _,_,price in replies)
        assert self.budget >= 0
        if self.method != "history_no_paid_memory":
            for q,v,_ in replies:
                if v is not None:
                    self.paths = {p:m for p,m in self.paths.items() if pub["replies"][p[-1]][q]==v}
                    self.hard = tuple(w for w in self.hard if pub["replies"][w][q]==v)

