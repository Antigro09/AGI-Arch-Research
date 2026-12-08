#!/usr/bin/env python3
"""Falsifier N0: exact reproduction of three environments just outside the 80 in which
the best of the four N0 rules is more than 0.05 from the optimum. Each is computed
twice: by n0_probe (the parameterised copy of n0_map.cpp) and by bf_enum.cpp (own code).

 A  schedule only changed: `a&d`, `b^c^d` alternating; price 1, reliability .95, uniform
    prior, no passive stream, erasure .15, four attempts, horizon 8 (all in-grid values).
 B  as A at price 2.
 C  horizon only changed: N0's own `eight_distinct` schedule cut to four decisions
    (a^c, b^d, a^b^c, a^b^c^d); price 2, reliability .95, uniform prior, passive stream ON.
 D  as C without the passive stream.

usage: n0_counterexamples.py N0_PROBE_T8 N0_PROBE_T4 BF_ENUM NEW_OUTPUT_JSON
"""
import json, os, subprocess, sys, tempfile
p8, p4, bf, out = sys.argv[1:5]
assert not os.path.exists(out)
UNI = ".25 .25 .25 .25"
CASES = [
 ("A", p8, "9:1,14:0", 8, 1.0, .95, 0),
 ("B", p8, "9:1,14:0", 8, 2.0, .95, 0),
 ("C", p4, "5:0,10:0,7:0,15:0", 4, 2.0, .95, 1),
 ("D", p4, "5:0,10:0,7:0,15:0", 4, 2.0, .95, 0),
]
rows = []
for tag, probe, cyc, T, price, rel, passive in CASES:
    with tempfile.NamedTemporaryFile("w", suffix=".env", delete=False) as fh:
        fh.write("%s %r %r 0.15 %d %s %s\n" % (tag, price, rel, passive, UNI, cyc)); envp = fh.name
    pr = json.loads(subprocess.run([probe, "1", envp], check=True, capture_output=True, text=True).stdout); os.remove(envp)
    targets = cyc.split(","); sched = ",".join(targets[t % len(targets)] for t in range(T))
    mine = {}
    for key, extra in (("optimum", ["policy=opt"]), ("never", ["policy=never"]), ("myopic2", ["policy=myopic"]), ("set_rule", ["policy=set"])):
        args = [bf, "sched=" + sched, "R=%d" % T, "passive=%d" % passive, "price=%r" % price, "rel=%r" % rel, "prior=.25,.25,.25,.25"]
        args += ["bits=relevant", "cancel=1"] if passive else ["bits=all", "cancel=0"]
        mine[key] = json.loads(subprocess.run(args + extra, check=True, capture_output=True, text=True).stdout)["normalized"]
    row = {"case": tag, "schedule": sched, "horizon": T, "price": price, "reliability": rel, "erasure": .15, "attempts": 4, "passive": passive, "prior": "uniform",
           "probe": {k: pr[k] for k in ("optimum", "never", "myopic2", "myopic2_best_threshold", "best_threshold", "set_rule", "certainty_equivalent_replanning", "headroom")},
           "enumerator": mine,
           "enumerator_headroom_never_myopic2_set": min(mine["never"], mine["myopic2"], mine["set_rule"]) - mine["optimum"],
           "largest_probe_minus_enumerator": max(abs(pr[k] - mine[k]) for k in mine)}
    rows.append(row)
    print(tag, sched, "probe headroom %.6f | enumerator: opt %.9f never %.9f myopic2 %.9f set %.9f -> %.6f | max diff %.1e" % (
        pr["headroom"], mine["optimum"], mine["never"], mine["myopic2"], mine["set_rule"], row["enumerator_headroom_never_myopic2_set"], row["largest_probe_minus_enumerator"]), flush=True)
json.dump(rows, open(out, "w"), indent=1)
