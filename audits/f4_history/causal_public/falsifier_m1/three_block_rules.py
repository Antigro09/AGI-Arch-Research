#!/usr/bin/env python3
"""Falsifier N0, direction "more relevant blocks": the N0 rules against the optimum on
three-block M persistent schedules, M law without the passive stream (price 2,
reliability .85, erasure .15, correlated prior, four attempts, horizon eight).
Everything is computed by bf_enum.cpp (bits=relevant, no passive).
usage: three_block_rules.py BF_ENUM_BINARY ROSTER_DIR NEW_OUTPUT_JSON [layout ...]
"""
import json, os, subprocess, sys
bf, roster, out = sys.argv[1:4]
layouts = [int(x) for x in sys.argv[4:]] or [42, 22, 57, 59, 14, 2, 27]
assert not os.path.exists(out)
ro = {x["layout"]: x for x in json.load(open(os.path.join(roster, "roster.json")))["layouts"] if x["family_id"] == 0}
rows = []
for i in layouts:
    s = json.load(open(os.path.join(roster, "f0_l%02d" % i, "summary.json")))
    sched = ",".join("%d:%d" % (x["mask"], x["conj"]) for x in s["schedule"])
    v = {}
    for pol, extra in (("optimum", ["policy=opt"]), ("never", ["policy=never"]), ("myopic2", ["policy=myopic"]), ("myopic2_tau_0.25", ["policy=myopic", "tau=0.25"]), ("set_rule", ["policy=set"])):
        r = json.loads(subprocess.run([bf, "sched=" + sched, "R=8", "bits=relevant", "cancel=1", "passive=0"] + extra, check=True, capture_output=True, text=True).stdout)
        v[pol] = r["normalized"]
    best = min(v["never"], v["myopic2"], v["myopic2_tau_0.25"], v["set_rule"])
    row = {"layout": i, "touched_blocks": s["touched_blocks"], "schedule": sched, **v, "headroom_best_rule_minus_optimum": best - v["optimum"],
           "roster_L_with_passive": ro[i]["L"], "roster_control_1x_with_passive": ro[i]["control_mean"], "roster_gap_1x": ro[i]["B_minus_L"]}
    rows.append(row)
    print("l%02d %s opt %.4f never %.4f myopic %.4f tau.25 %.4f set %.4f headroom %.4f | with passive: L %.4f control1x %.4f gap %.4f" % (
        i, sched, v["optimum"], v["never"], v["myopic2"], v["myopic2_tau_0.25"], v["set_rule"], row["headroom_best_rule_minus_optimum"], ro[i]["L"], ro[i]["control_mean"], ro[i]["B_minus_L"]), flush=True)
json.dump(rows, open(out, "w"), indent=1)
