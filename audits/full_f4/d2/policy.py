"""Public-input policies. The compiled candidate receives no tape or realized world."""
import functools
import json
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
NATIVE = HERE.parents[2] / ".lake/f4/bin/f4policy"
ARMS = ("native", "joint", "single", "passive", "independent", "always",
        "ungrouped", "no_source", "oracle_symbols", "perfect")
MATCHED = ("joint", "single", "passive", "independent", "always")


def pack_request(public, symbols, budget, arm):
    groups = [[i] for i in range(len(symbols))] if arm == "ungrouped" else public["groups"]
    return dict(expected=public["expected"], losses=public["source_losses"] if arm == "no_source" else public["losses"],
                replies=public["replies"], prices=public["prices"],
                groups=[[[i, symbols[i]] for i in group] for group in groups],
                legal=public["legal"], cap=public["fault_cap"], erase=public["erase_cap"], budget=budget)


class Native:
    def __init__(self):
        self.child = subprocess.Popen([str(NATIVE)], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                      text=True, bufsize=1)
        self.cache = {}
        self.input_bytes = self.output_bytes = 0

    def lookup(self, request):
        key = json.dumps(request, separators=(",", ":"))
        answer = self.cache.get(key)
        if answer is None:
            self.child.stdin.write(key + "\n")
            self.child.stdin.flush()
            line = self.child.stdout.readline()
            if not line:
                raise ValueError("native F4 policy terminated before a public decision")
            self.input_bytes += len(key) + 1
            self.output_bytes += len(line)
            answer = self.cache[key] = json.loads(line)
        return answer

    def close(self):
        self.child.stdin.close()
        if self.child.wait(timeout=15) != 0:
            raise ValueError("native F4 policy failed")


def public_minimax(req):
    """Independent finite enumeration to check every cached native branch."""
    worlds = [w for w, predictions in enumerate(req["expected"])
              if sum(any(v is not None and v != predictions[i] for i, v in g)
                     for g in req["groups"]) <= req["cap"]]
    def score(cell):
        risks = [max((req["losses"][w][a] for w in cell), default=0)
                 for a in range(len(req["losses"][0]))]
        return min(risks), risks.index(min(risks))
    passive, act = score(worlds)
    best = dict(choice=None, passive=passive, certificate=passive, fallback=act,
                afterReply=[], candidates=worlds)
    offers = []
    for q, price in enumerate(req["prices"]):
        if q not in req["legal"]:
            continue
        reserve = (req["erase"]+1)*price
        cells = [score([w for w in worlds if req["replies"][w][q] == b]) for b in (0, 1)]
        value = reserve + max(pair[0] for pair in cells)
        if reserve <= req["budget"]:
            offers.append((value, q, [pair[1] for pair in cells]))
    if offers:
        value, q, acts = min(offers)
        if value < passive:
            best.update(choice=q, certificate=value, afterReply=acts)
    return best, offers


def error_pattern(symbols, expectation):
    present = sum(1 << i for i,s in enumerate(symbols) if s is not None)
    errors = sum(1 << i for i,s in enumerate(symbols) if s is not None and s != expectation[i])
    return present, errors


def masses(pub, symbols, fit, family, arm):
    data = fit["by_family"][family]
    out = []
    for w, expected in enumerate(pub["expected"]):
        present, errors = error_pattern(symbols, expected)
        if arm == "joint":
            counts = data["patterns"].get(str(present), {})
            cells = 2**bin(present).count("1")
            pooled = (1 + counts.get(str(errors), 0)) / (cells + sum(counts.values()))
            ticks = pub["sensor_ticks"]
            age = "delayed" if ticks[0] < max(ticks) else "current"
            local = data["by_age"][age]["patterns"].get(str(present), {})
            likelihood = local.get(str(errors),0) + cells*pooled
        else:
            ids = [fit["single_view"]] if arm == "single" else list(range(len(symbols)))
            likelihood = 1.0
            for i in ids:
                if present & (1 << i):
                    err, count = data["marginal"][i]
                    prob = (err+1)/(count+2)
                    likelihood *= prob if errors & (1 << i) else 1-prob
        out.append((1+data["prior"][w])*likelihood)
    return out


class Decision:
    """Synchronous interactive protocol: next action sees purchased replies only."""
    def __init__(self, pub, symbols, family, fit, arm, budget, native):
        self.arm = arm
        self.req = pack_request(pub, symbols, budget, arm)
        self.plan = native.lookup(self.req) if arm in ("native","ungrouped","no_source","oracle_symbols") else None
        self.fuel = pub["erase_cap"] + 1
        self.tried = 0
        self.spent = 0
        self.budget = budget
        self.received = None
        self.erased_queries = 0
        self.base, self.offers = public_minimax(self.req)
        if self.plan is not None and self.base != self.plan:
            raise ValueError("independent minimax and compiled Lean disagree")
        self.worlds = tuple(range(len(pub["losses"])))
        self.weights = masses(pub,symbols,fit,family,arm) if arm in ("joint","single","independent") else None
        self.availability = fit["availability"]
        self.last = None
        self.bayes = functools.lru_cache(None)(self._bayes) if self.weights is not None else None

    def _bayes(self, worlds, fuel, budget, erased_queries):
        weights = self.weights
        total = sum(weights[w] for w in worlds)
        if total == 0:
            return (0.0, ("act",0))
        q = self.req
        direct = [sum(weights[w]*q["losses"][w][a] for w in worlds)/total
                  for a in range(len(q["losses"][0]))]
        best = (min(direct), ("act",direct.index(min(direct))))
        if not fuel:
            return best
        for check in sorted(set(q["legal"])):
            price = q["prices"][check]
            if price > budget:
                continue
            cells = [tuple(w for w in worlds if q["replies"][w][check] == b) for b in (0,1)]
            if not all(cells):
                continue
            remain = budget-price
            expected = sum(sum(weights[w] for w in cell)/total * self.bayes(cell,fuel-1,remain,erased_queries)[0]
                           for cell in cells)
            delivery = 1.0 if erased_queries & (1<<check) else self.availability
            failure = self.bayes(worlds,fuel-1,remain,erased_queries | (1<<check))[0] if delivery < 1 else 0
            cost = price + delivery*expected + (1-delivery)*failure
            if cost < best[0]-1e-10:
                best = cost, ("ask",check)
        return best

    def next(self):
        if self.bayes:
            _, move = self.bayes(self.worlds,self.fuel-self.tried,self.budget-self.spent,self.erased_queries)
        else:
            plan = self.plan or self.base
            query = plan["choice"]
            acts = plan["afterReply"]
            if self.arm == "passive":
                query = None
            if self.arm == "always" and self.offers:
                _,query,acts = min(self.offers)
            if self.received is not None:
                move = ("act",acts[self.received])
            elif query is None or self.tried == self.fuel:
                move = ("act",plan["fallback"])
            else:
                move = ("ask",query)
        self.last = move
        return move

    def deliver(self, reply):
        kind,q = self.last
        if kind != "ask" or q not in self.req["legal"] or self.tried >= self.fuel:
            raise ValueError("unrequested or illegal delivery")
        self.tried += 1
        self.spent += self.req["prices"][q]
        if self.spent > self.budget:
            raise ValueError("overspend")
        if reply is not None:
            self.received = reply
            if self.bayes:
                # A zero-posterior corrupted sequence is handled by blind default.
                self.worlds = tuple(w for w in self.worlds if self.req["replies"][w][q] == reply)
        else:
            self.erased_queries |= 1<<q
