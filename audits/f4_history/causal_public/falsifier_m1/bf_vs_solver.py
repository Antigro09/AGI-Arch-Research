#!/usr/bin/env python3
"""Falsifier M1, attack 1 extended: brute-force enumerator against the M1 solver on
several public schedules (two, three and four touched blocks; parity and conjunction
targets), with a free reveal at ticks 1, 2, 3 (and 4 for the three-block ones).

The solver is the unmodified cycle_m1/m1_bound.cpp, run with a passive cap equal to
the largest reveal tick compared (exact there: at most R informative groups exist
before tick R). The enumerator is bf_enum.cpp with bits=all (all 256 worlds, all
eight bits checkable) for R <= 3 and bits=relevant cancel=1 for R = 4.

usage: bf_vs_solver.py M1_BOUND_BINARY BF_ENUM_BINARY ROSTER_DIR NEW_OUTPUT_DIR
"""
import json, os, subprocess, sys
m1, bf, roster, out = sys.argv[1:5]
os.mkdir(out)
CASES = [(0, 4), (0, 42), (0, 54), (0, 31), (0, 11), (0, 22), (1, 17), (1, 13), (1, 0), (1, 40)]
rows, worst = [], 0.0
for f, i in CASES:
    s = json.load(open(os.path.join(roster, "f%d_l%02d" % (f, i), "summary.json")))
    sched = ",".join("%d:%d" % (x["mask"], x["conj"]) for x in s["schedule"])
    nblk = s["touched_blocks"]
    rmax = 4 if nblk <= 3 else 3
    d = os.path.join(out, "solver_f%d_l%02d_M%d" % (f, i, rmax))
    subprocess.run([m1, str(f), str(i), str(rmax), "0", "3", "1", "0", d], check=True, stdout=subprocess.DEVNULL)
    sol = json.load(open(os.path.join(d, "summary.json")))["bound_raw_by_reveal_tick"]
    for r in range(1, rmax + 1):
        args = [bf, "sched=" + sched, "R=%d" % r] + (["bits=all"] if r <= 3 else ["bits=relevant", "cancel=1"])
        txt = subprocess.run(args, check=True, capture_output=True, text=True).stdout
        res = json.loads(txt)
        diff = res["raw_expected_cost"] - sol[str(r)]
        worst = max(worst, abs(diff))
        rows.append({"family": f, "layout": i, "touched_blocks": nblk, "schedule": sched, "reveal_tick": r,
                     "enumerator_bits": res["bits"], "worlds_in_loss_sum": res["worlds_in_loss_sum"],
                     "enumerator_raw": res["raw_expected_cost"], "solver_raw": sol[str(r)], "difference": diff,
                     "enumerator_states": res["memo_entries"], "enumerator_seconds": res["seconds"]})
        print("f%d l%02d blocks %d R %d bf %.15f solver %.15f diff %.2e (%s, %.1fs)" % (
            f, i, nblk, r, res["raw_expected_cost"], sol[str(r)], diff, res["bits"], res["seconds"]), flush=True)
json.dump({"largest_absolute_difference_raw": worst, "rows": rows}, open(os.path.join(out, "comparison.json"), "w"), indent=1)
print("largest absolute difference (raw cost units)", worst)
