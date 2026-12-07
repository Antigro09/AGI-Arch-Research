"""Public proposal for a native-verified bounded adaptive inspection tree.

The four inputs to the finite search are the public request, non-negative
world masses, a first-attempt delivery model, and time left in the episode.
All branches are proposed before any channel is opened.
"""
from functools import lru_cache
from math import inf
from pathlib import Path
import sys

D2 = Path(__file__).resolve().parents[1] / "full_f4/d2"
if str(D2) not in sys.path:
    sys.path.insert(0, str(D2))
from policy import masses, pack_request


def original_contract(req, reply_count):
    candidates = tuple(
        w for w, row in enumerate(req["expected"])
        if sum(any(symbol is not None and symbol != row[i] for i, symbol in group)
               for group in req["groups"]) <= req["cap"]
    )
    actions = range(len(req["losses"][0]))

    def minimum(cell):
        return min((max((req["losses"][w][a] for w in cell), default=0), a)
                   for a in actions)

    certificate, fallback = minimum(candidates)
    original = {"act": fallback}
    for q in sorted(set(req["legal"]) & set(range(len(req["prices"])))):
        reserve = (req["erase"] + 1) * req["prices"][q]
        if reserve > req["budget"]:
            continue
        cells = [minimum([w for w in candidates if req["replies"][w][q] == v])
                 for v in range(reply_count + 1)]
        risk = reserve + max(value for value, _ in cells)
        if risk < certificate:
            certificate = risk
            replies = [{"act": a} for _, a in cells]
            original = {"act": fallback}
            for _ in range(req["erase"] + 1):
                original = {"ask": q, "replies": replies, "erased": original}
    return candidates, certificate, original


def allocate_price(budget_after, opportunities_left):
    """Convex scarcity penalty. Reserve two tokens per remaining public tick."""
    target = 2 * opportunities_left
    shortage = max(0, target - budget_after)
    return shortage * shortage / (2 * max(1, target))


def request_tree(req, weights, availability, tick, horizon, variant, reply_count=1):
    """Finite constrained Bayes search; also usable with the D1 public adapter.

    `joint` reproduces the legacy unconstrained planner. `shadow` adds the
    episode continuation penalty. `certified_myopic` and `certified` impose
    the old per-opportunity certificate without changing the physical prices.
    `terminal` keeps the original query/retry structure and optimizes leaves.
    """
    candidates, cert, old = original_contract(req, reply_count)
    if variant == "native":
        return old
    if variant not in ("joint", "shadow", "terminal", "certified_myopic", "certified"):
        raise ValueError(f"unknown public variant {variant}")
    constrained = variant in ("terminal", "certified_myopic", "certified")
    shadow = variant in ("shadow", "certified")
    if len(weights) != len(req["losses"]) or min(weights) < 0 or not 0 <= availability <= 1:
        raise ValueError("invalid public probability model")
    fuel = req["erase"] + 1
    legal = sorted(set(req["legal"]) & set(range(len(req["prices"]))))
    actions = range(len(req["losses"][0]))
    # An out-of-contract observation can remove the true world from the
    # certified set. Positive statistical masses still guide the public action.
    worlds = tuple(range(len(weights)))
    initial_budget = req["budget"]
    left = max(0, horizon - tick - 1)

    forced_nodes = {}
    def force_id(node):
        token = id(node)
        forced_nodes[token] = node
        return token

    @lru_cache(None)
    def search(support, obligated, remaining, budget, counts, forced_id=None):
        forced = forced_nodes[forced_id] if forced_id is not None else None
        mass = sum(weights[w] for w in support)
        room = cert - (initial_budget - budget)
        values = [
            sum(weights[w] * req["losses"][w][a] for w in support) / mass if mass else 0.
            for a in actions
        ]
        feasible = [a for a in actions if not constrained or not obligated
                    or max(req["losses"][w][a] for w in obligated) <= room]
        if feasible:
            action = min(feasible, key=values.__getitem__)
            best, plan = values[action], {"act": action}
        else:
            best, plan = inf, None
        if not remaining or (forced is not None and "act" in forced):
            return best, plan
        checks = [forced["ask"]] if forced is not None else legal
        # Terminal-only variant follows the original tree even when an immediate
        # posterior action appears cheaper.
        if forced is not None:
            best, plan = inf, None
        for q in checks:
            price = req["prices"][q]
            after = budget - price
            if after < 0 or (constrained and obligated and price > room):
                continue
            cells = [tuple(w for w in support if req["replies"][w][q] == v)
                     for v in range(reply_count + 1)]
            if forced is None and sum(bool(c) for c in cells) < 2:
                continue
            next_counts = list(counts)
            next_counts[q] += 1
            next_counts = tuple(next_counts)
            # With at most E+1 total attempts, a query's E+1-th unanswered
            # request must succeed under exactly the original per-query premise.
            mandatory = next_counts[q] >= fuel
            # The historical D2 planner estimates first-attempt availability,
            # even for alternate E in a fixture. D2 always uses E=1. In D1,
            # mandatory receipt is anchored by the same formal premise.
            if variant == "joint" and reply_count == 1 and fuel == 2:
                delivery = 1.0 if counts[q] else availability
            else:
                delivery = 1.0 if mandatory else availability
            value = float(price)
            if shadow:
                value += allocate_price(after, left) - allocate_price(budget, left)
            replies = []
            feasible_query = True
            for v, cell in enumerate(cells):
                required = tuple(w for w in obligated if req["replies"][w][q] == v)
                child_forced = force_id(forced["replies"][v]) if forced is not None else None
                risk, subtree = search(cell, required, remaining-1, after, next_counts, child_forced)
                if subtree is None:
                    feasible_query = False
                    break
                replies.append(subtree)
                if mass:
                    value += delivery * (sum(weights[w] for w in cell) / mass) * risk
            if not feasible_query:
                continue
            erased_required = () if mandatory else obligated
            erased_forced = force_id(forced["erased"]) if forced is not None else None
            risk, erased = search(support, erased_required, remaining-1, after, next_counts, erased_forced)
            if erased is None:
                continue
            value += (1-delivery) * risk
            if value < best - 1e-10:
                best, plan = value, {"ask": q, "erased": erased, "replies": replies}
        return best, plan

    try:
        _, tree = search(worlds, candidates if constrained else (), fuel, initial_budget,
                         (0,)*len(req["prices"]), force_id(old) if variant == "terminal" else None)
    finally:
        search.cache_clear()
    if tree is None:
        raise ValueError("original per-opportunity strategy must remain feasible")
    return tree


def proposal_tree(public, symbols, family, fit, budget, tick=None, variant="certified"):
    public_tick = max(public["sensor_ticks"])
    if tick is not None and tick != public_tick:
        raise ValueError("episode depth disagrees with public sensor clock")
    req = pack_request(public, symbols, budget, "native")
    weights = masses(public, symbols, fit, family, "joint")
    return request_tree(req, weights, fit["availability"], public_tick, fit["horizon"], variant)
