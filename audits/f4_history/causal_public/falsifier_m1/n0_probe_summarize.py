#!/usr/bin/env python3
"""Compact summary of every n0_probe scan in n0_probe_runs/ (reads .jsonl or .jsonl.gz):
count, how many environments exceed 0.0151 / 0.03 / 0.05, the largest headroom, the
largest certainty-equivalent gap, and the fifteen largest rows in full.
usage: n0_probe_summarize.py RUN_DIR OUTPUT_JSON
"""
import glob, gzip, json, os, sys
d, out = sys.argv[1:3]
N0S = ("5:0,10:1,7:0", "15:0", "7:0", "15:0,5:1,10:0,10:1", "5:0,10:0,7:0,15:0,5:1,10:1,3:1,12:1")
res = {}
for p in sorted(glob.glob(os.path.join(d, "*.jsonl")) + glob.glob(os.path.join(d, "*.jsonl.gz"))):
    op = gzip.open if p.endswith(".gz") else open
    with op(p, "rt") as fh:
        rows = [json.loads(l) for l in fh if l.strip()]
    if not rows:
        continue
    name = os.path.basename(p).replace(".jsonl.gz", "").replace(".jsonl", "")
    n0 = [r for r in rows if r["schedule"] in N0S]
    res[name] = {
        "environments": len(rows), "horizon": rows[0]["T"], "attempts": rows[0]["attempts"],
        "above_0.0151": sum(r["headroom"] > 0.0151 for r in rows), "above_0.03": sum(r["headroom"] > 0.03 for r in rows),
        "above_0.05": sum(r["headroom"] > 0.05 for r in rows), "largest_headroom": max(r["headroom"] for r in rows),
        "largest_certainty_equivalent_gap": max(r["certainty_equivalent_replanning"] - r["optimum"] for r in rows),
        "distinct_schedules": len(set(r["schedule"] for r in rows)),
        "distinct_schedules_above_0.05": len(set(r["schedule"] for r in rows if r["headroom"] > 0.05)),
        "five_N0_schedules": {"environments": len(n0), "above_0.05": sum(r["headroom"] > 0.05 for r in n0),
                              "largest_headroom": max(r["headroom"] for r in n0) if n0 else None},
        "top15": sorted(rows, key=lambda r: -r["headroom"])[:15],
    }
    print("%-44s n %6d T %2d att %d  >0.0151 %5d  >0.05 %4d  max %.4f  max CE gap %.5f" % (name, len(rows), rows[0]["T"], rows[0]["attempts"],
          res[name]["above_0.0151"], res[name]["above_0.05"], res[name]["largest_headroom"], res[name]["largest_certainty_equivalent_gap"]))
json.dump(res, open(out, "w"), indent=1)
