#!/usr/bin/env python3
"""Falsifier M1, attack 1: persistent layout 4, free reveal of the world at tick R,
R = 1..8, legal view and raw view (contradictory groups readable).
Enumerator: bf_enum.cpp (bits=all for R <= 3: 256 worlds, any of eight bits checkable,
multiset keys; bits=relevant cancel=1 for R >= 4).
Reference: unmodified cycle_m1/m1_bound.cpp and the variant written by
cycle_m1/build_universal_variant.py, both with passive cap 8 (exact).
usage: bf_p4_reveals.py BF_ENUM M1_BOUND M1_BOUND_UNIVERSAL NEW_OUTPUT_DIR
"""
import json, os, subprocess, sys
bf, m1, m1u, out = sys.argv[1:5]
os.mkdir(out)
sched = "68:0,136:1,76:0,68:0,136:1,76:0,68:0,136:1"
ref = {}
for tag, binary in (("legal", m1), ("raw", m1u)):
    d = os.path.join(out, "solver_" + tag)
    subprocess.run([binary, "0", "4", "8", "0", "2", "1", "0", d], check=True, stdout=subprocess.DEVNULL)
    ref[tag] = json.load(open(os.path.join(d, "summary.json")))["bound_raw_by_reveal_tick"]
rows, worst = [], 0.0
for view in ("legal", "raw"):
    for R in range(1, 9):
        args = [bf, "sched=" + sched, "R=%d" % R, "view=" + view] + (["bits=all", "cancel=0"] if R <= 3 else ["bits=relevant", "cancel=1"])
        res = json.loads(subprocess.run(args, check=True, capture_output=True, text=True).stdout)
        d = res["raw_expected_cost"] - ref[view][str(R)]
        worst = max(worst, abs(d))
        rows.append({"view": view, "reveal_tick": R, "command": " ".join(args[1:]), "enumerator_raw": res["raw_expected_cost"],
                     "solver_raw": ref[view][str(R)], "difference": d, "enumerator_normalized": res["normalized"],
                     "worlds_in_loss_sum": res["worlds_in_loss_sum"], "states": res["memo_entries"], "seconds": res["seconds"],
                     "packet_views": res["packet_views"], "hazards": res["hazards"]})
        print(view, R, "%.15f %.15f %.2e" % (res["raw_expected_cost"], ref[view][str(R)], d), flush=True)
json.dump({"largest_absolute_difference_raw": worst, "rows": rows}, open(os.path.join(out, "reveals.json"), "w"), indent=1)
print("largest absolute difference (raw cost units)", worst)
