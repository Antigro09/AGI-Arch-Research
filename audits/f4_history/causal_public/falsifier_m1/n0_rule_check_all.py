#!/usr/bin/env python3
"""Falsifier N0, attack 7 extended: independent evaluation (bf_enum.cpp) of optimum,
never, myopic2 and set_rule on all 40 no-passive environments of map.json and on a
chosen subset of the passive ones. bits=relevant cancel=1 throughout (the bits=all,
multiset-key runs are in n0_rule_check.py).
usage: n0_rule_check_all.py BF_ENUM MAP_JSON GRID80_ENV NEW_OUTPUT_JSON [PASSIVE_ENV_NAME ...]
"""
import json, os, subprocess, sys
bf, mp, envf, out = sys.argv[1:5]
passive_names = set(sys.argv[5:])
assert not os.path.exists(out)
m = {e["env"]: e for e in json.load(open(mp))}
rows, worst = [], 0.0
for line in open(envf):
    name, price, rel, erase, passive, p0, p1, p2, p3, cyc = line.split()
    if passive == "1" and name not in passive_names:
        continue
    t = cyc.split(","); sched = ",".join(t[i % len(t)] for i in range(8))
    common = [bf, "sched=" + sched, "R=8", "price=" + price, "rel=" + rel, "erase=" + erase, "passive=" + passive,
              "prior=%s,%s,%s,%s" % (p0, p1, p2, p3), "bits=relevant", "cancel=1"]
    row = {"env": name}
    for key, extra in (("optimum", ["policy=opt"]), ("never", ["policy=never"]), ("myopic2", ["policy=myopic", "tau=0"]), ("set_rule", ["policy=set"])):
        v = json.loads(subprocess.run(common + extra, check=True, capture_output=True, text=True).stdout)["normalized"]
        row[key] = v; row[key + "_minus_map"] = v - m[name][key]; worst = max(worst, abs(v - m[name][key]))
    rows.append(row)
    print(name, " ".join("%s %.2e" % (k, row[k + "_minus_map"]) for k in ("optimum", "never", "myopic2", "set_rule")), flush=True)
json.dump({"environments": len(rows), "largest_absolute_difference": worst, "rows": rows}, open(out, "w"), indent=1)
print("environments", len(rows), "largest absolute difference", worst)
