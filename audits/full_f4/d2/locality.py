"""Public counterfactual test. No test split or official seed is accepted."""
from collections import Counter, defaultdict
from copy import copy
from pathlib import Path
import json

from policy import pack_request
from world import CAL_KEY, FAMILIES, Episode, bits, make_layout, route_menu

REQUEST_FIELDS = {"expected","losses","replies","prices","groups","legal","cap","erase","budget"}
COUNTERFACTUALS = (0,1)
STRESS = ("fresh", "stale", "anchor")


def run():
    counts = Counter()
    attempted = Counter()
    sizes = defaultdict(set)
    for family in FAMILIES:
        for ix in range(4):
            layout = make_layout("cal", family, ix, CAL_KEY)
            for trial in range(8):
                for sensor in STRESS:
                    base = Episode(layout, 31000+trial, "changed", sensor)
                    menu = route_menu(layout, base.here)
                    visible = defaultdict(set)
                    prerequest = set()
                    for world in range(8):
                        for flip in COUNTERFACTUALS:
                            ep = copy(base)
                            a,b,ep.key = bits(world)
                            locks = [v ^ flip for v in ep.locked]
                            locks[menu[0][1]],locks[menu[1][1]] = a,b
                            ep.locked = tuple(locks)
                            public,private = ep.observe()
                            assert private["truth"] == world
                            # Clamp the entire declared policy sensor evidence. All other
                            # fields it sees must then be invariant across hidden worlds.
                            req = pack_request(public, [None]*4, 5, "native")
                            assert set(req) == REQUEST_FIELDS
                            prerequest.add(json.dumps(req,sort_keys=True))
                            for q in range(4):
                                legal = q in public["legal"]
                                assert legal == (q >= 2 or menu[q][0] <= 3)
                                d = menu[q][0] if q < 2 else 0
                                price = 1 + (layout.settling_ms[q]+16*d)//120
                                assert public["prices"][q] == price
                                actual = (a,b,ep.key,1)[q]
                                ch = private["channels"][q]
                                expected = ep.past_states[-1][q] if sensor == "anchor" and q < 3 else actual
                                assert ch["payload"] == expected
                                assert ch["origin_tick"] == ep.tick-int(sensor == "anchor" and q < 3)
                                if not legal:
                                    assert ch["tape"] == [False,False]
                                    continue
                                assert len(ch["tape"]) == 2 and ch["tape"][-1] is True
                                wire = tuple(ch["payload"] if delivered else None for delivered in ch["tape"])
                                assert all(type(reply) is int and reply in (0,1) or reply is None for reply in wire)
                                record = (tuple(ch["tape"]), wire, price, layout.settling_ms[q], d)
                                visible[q,expected].add(record)
                                sizes[q,expected].add(world)
                                attempted[q] += 1
                                counts["erasure_attempts"] += sum(v is None for v in wire)
                                counts["successful_attempts"] += sum(v is not None for v in wire)
                                if sensor == "anchor" and expected != actual:
                                    counts["stale_successes"] += sum(v is not None for v in wire)
                                counts["legal_world_contacts"] += 1
                            counts["private_world_variants"] += 1
                    assert len(prerequest) == 1
                    assert all(len(v) == 1 for v in visible.values())
                    counts["position_tape_mechanic_strata"] += 1
                    counts["fixed_contact_fibers"] += len(visible)
    assert len(sizes[3,1]) == 8 and (3,0) not in sizes
    assert all(len(sizes[q,v]) >= 4 for q in range(3) for v in (0,1))
    assert len(attempted) == 4 and counts["erasure_attempts"] and counts["stale_successes"]
    return {"result":"PASS","source_split":"public calibration","counts":dict(counts),
            "legal_by_query":dict(attempted),"constant_query_worlds":len(sizes[3,1]),
            "scope":"Local sensor, delivery flags, declared price and timing, static public catalog/requests with common sensor evidence."}


if __name__ == "__main__":
    print(json.dumps(run(),sort_keys=True,indent=2))
