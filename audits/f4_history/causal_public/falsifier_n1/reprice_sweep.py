#!/usr/bin/env python3
"""Falsifier N1: how do C1/C2 move when the work price list is made stricter?

usage: python3 -B -I reprice_sweep.py N1_REPRICE_BINARY SHORTLIST_TSV OUT_DIR SUMMARY_TSV

Runs the derived program (build_reprice.py) on the 1,526-row shortlist under several
price lists, for the declared control and the post hoc tie-break control. Existing
outputs in OUT_DIR are reused, never overwritten.
"""
import json
import os
import subprocess
import sys

binary, shortlist, outdir, summary = sys.argv[1:5]
os.makedirs(outdir, exist_ok=True)

F1 = {"X_TICK": "80", "X_CLEAR": "3", "X_DEDUP": "10", "X_DISTINCT": "30", "X_CUR2": "62"}
CONFIGS = [("P0", {})]
CONFIGS.append(("F1", dict(F1)))
CONFIGS.append(("F1_node30", dict(F1, X_NODE="30")))
CONFIGS.append(("tick80_only", {"X_TICK": "80"}))
CONFIGS.append(("cur2_only", {"X_CUR2": "62"}))
CONFIGS.append(("clear_only", {"X_CLEAR": "3"}))
for s in ("1.01", "1.02", "1.05", "1.10", "1.15", "1.20", "1.25", "1.50", "2.00"):
    CONFIGS.append(("scale" + s, {"X_SCALE": s}))
CONFIGS.append(("iterative_deepening", {"X_CUM": "1"}))

rows_out = []
hdr = ["config", "control", "tick0_depth<3_at_x1", "tick0_depth<4_at_x2", "tick0_depth<4_at_x4",
       "H_x1>0.05", "max_H_x1", "row", "H_x2>0.05", "H_x2>0.0115", "max_H_x2", "row", "H_x4>0.05", "H_x4>0.0115", "max_H_x4", "row"]
for name, env in CONFIGS:
    for mode in ("list", "list_tiebreak"):
        ctl = "declared" if mode == "list" else "tiebreak"
        out = os.path.join(outdir, "%s_%s.json" % (name, ctl))
        if not os.path.exists(out):
            e = dict(os.environ)
            e.update(env)
            r = subprocess.run([binary, mode, out, "8", shortlist], env=e, capture_output=True, text=True)
            if r.returncode not in (0, 1):
                sys.exit("run failed: %s %s\n%s" % (name, mode, r.stderr))
        d = json.load(open(out))
        E = d["environments"]
        assert len(E) == 1526
        for k, v in env.items():
            assert str(d["falsifier_knobs"][k]) in (v, v.rstrip("0").rstrip("."), str(float(v)).rstrip("0").rstrip(".")), (k, v, d["falsifier_knobs"][k])

        def arg(key):
            return max(E, key=lambda x: x[key])

        a1, a2, a4 = arg("H_x1"), arg("H_x2"), arg("H_x4")
        rows_out.append([name, ctl,
                         sum(x["depth_first_tick_x1"] < 3 for x in E), sum(x["depth_first_tick_x2"] < 4 for x in E), sum(x["depth_first_tick_x4"] < 4 for x in E),
                         sum(x["H_x1"] > 0.05 for x in E), "%.4f" % a1["H_x1"], a1["row"],
                         sum(x["H_x2"] > 0.05 for x in E), sum(x["H_x2"] > 0.0115 for x in E), "%.4f" % a2["H_x2"], a2["row"],
                         sum(x["H_x4"] > 0.05 for x in E), sum(x["H_x4"] > 0.0115 for x in E), "%.4f" % a4["H_x4"], a4["row"]])
with open(summary, "x") as f:
    f.write("\t".join(hdr) + "\n")
    for r in rows_out:
        f.write("\t".join(str(x) for x in r) + "\n")
print("\t".join(hdr))
for r in rows_out:
    print("\t".join(str(x) for x in r))
