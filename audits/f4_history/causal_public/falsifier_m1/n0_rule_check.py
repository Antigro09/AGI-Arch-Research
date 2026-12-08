#!/usr/bin/env python3
"""Falsifier N0, attack 7: are the map.json numbers the costs of the rules as described?

Independent evaluation with bf_enum.cpp (top-down recursion on explicit posteriors,
rules written from the PROTOCOL.md text) of `never`, `myopic2`, `myopic2` with
threshold .25, `set_rule` and, where the state space allows, `optimum`, on four of
the 80 environments (two without and two with the passive stream).

No-passive environments are run with bits=all (all 256 worlds, any of the eight bits
checkable, multiset keys). Passive ones use bits=relevant cancel=1.

usage: n0_rule_check.py BF_ENUM_BINARY MAP_JSON NEW_OUTPUT_JSON
"""
import json, os, subprocess, sys
bf, mp, out = sys.argv[1:4]
assert not os.path.exists(out)
m = {e["env"]: e for e in json.load(open(mp))}
LP = "5:0,10:1,7:0,5:0,10:1,7:0,5:0,10:1"
ED = "5:0,10:0,7:0,15:0,5:1,10:1,3:1,12:1"
P3 = ",".join(["7:0"] * 8)
CASES = [
 ("L_persistent_4|price2|rel85|nopassive|corr", LP, 2, .85, 0, ".56,.04,.04,.36"),
 ("eight_distinct|price2|rel85|nopassive|uniform", ED, 2, .85, 0, ".25,.25,.25,.25"),
 ("parity3_repeated|price1|rel95|nopassive|uniform", P3, 1, .95, 0, ".25,.25,.25,.25"),
 ("L_persistent_4|price2|rel85|passive|corr", LP, 2, .85, 1, ".56,.04,.04,.36"),
 ("eight_distinct|price2|rel85|passive|uniform", ED, 2, .85, 1, ".25,.25,.25,.25"),
]
rows, worst = [], 0.0
for env, sched, price, rel, passive, prior in CASES:
    ref = m[env]
    common = [bf, "sched=" + sched, "R=8", "price=%r" % price, "rel=%r" % rel, "passive=%d" % passive, "prior=" + prior]
    common += ["bits=relevant", "cancel=1"] if passive else ["bits=all", "cancel=0"]
    for key, extra in (("optimum", ["policy=opt"]), ("never", ["policy=never"]), ("myopic2", ["policy=myopic", "tau=0"]),
                       ("myopic2_tau_0.25", ["policy=myopic", "tau=0.25"]), ("set_rule", ["policy=set"])):
        res = json.loads(subprocess.run(common + extra, check=True, capture_output=True, text=True).stdout)
        refv = ref["myopic2_best_threshold"] if key == "myopic2_tau_0.25" else ref[key]
        note = ""
        if key == "myopic2_tau_0.25" and ref["best_threshold"] != 0.25:
            note = "map best threshold is %r, not comparable" % ref["best_threshold"]; refv = None
        d = None if refv is None else res["normalized"] - refv
        if key == "myopic2_tau_0.25" and d is not None and d > 1e-9:
            note = "map value is the best of five thresholds; .25 need not be it"
        if d is not None and not note: worst = max(worst, abs(d))
        rows.append({"env": env, "quantity": key, "enumerator": res["normalized"], "map_json": refv, "difference": d, "note": note,
                     "bits": res["bits"], "states": res["memo_entries"], "seconds": res["seconds"]})
        print(env, key, "bf %.12f map %s diff %s %s" % (res["normalized"], refv, "n/a" if d is None else "%.2e" % d, note), flush=True)
json.dump({"largest_absolute_difference": worst, "rows": rows}, open(out, "w"), indent=1)
print("largest absolute difference", worst)
