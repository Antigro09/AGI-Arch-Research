"""Score gate G0 from results/phase1/protocol/*.json. Prints a markdown table and the verdict.
Pass rule (README.md): 3-seed mean of derpp and er_ace within 2.0 points of X-DER Table I
at buffers 500 and 2000. sgd within 2.0 and joint within 3.0 are sanity checks."""
import glob
import json
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
d = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "results", "phase1", "protocol")
runs = {}
for p in sorted(glob.glob(os.path.join(d, "*.json"))):
    r = json.load(open(p))
    if r["smoke"] or r["role"] != "protocol" or r.get("tag") or r["cosine_head"]:
        continue
    runs.setdefault((r["method"], r["buffer_examples"]), []).append(r)
GATE = [("derpp", 500), ("derpp", 2000), ("er_ace", 500), ("er_ace", 2000)]
TOL = {"sgd": 2.0, "joint": 3.0}
print("| Method | Buffer | Seeds | Mean FAA | Per seed | Published | Diff | Within tolerance |")
print("|---|---|---|---|---|---|---|---|")
ok_gate, complete = True, True
for key in GATE + [("sgd", 0), ("joint", 0)]:
    rs = sorted(runs.get(key, []), key=lambda r: r["seed"])
    need = 3 if key in GATE else 1
    if len(rs) < need:
        complete = False
    if not rs:
        print(f"| {key[0]} | {key[1]} | 0 | | | | | not run |")
        continue
    f = [r["faa_cil"] for r in rs]
    pub = rs[0]["published_faa"]
    diff = float(np.mean(f)) - pub
    tol = TOL.get(key[0], 2.0)
    ok = abs(diff) <= tol
    if key in GATE and not ok:
        ok_gate = False
    print(f"| {key[0]} | {key[1]} | {','.join(str(r['seed']) for r in rs)} | {np.mean(f):.2f} | "
          f"{', '.join(f'{x:.2f}' for x in f)} | {pub:.2f} | {diff:+.2f} | {'yes' if ok else 'NO'} (tol {tol}) |")
print()
print("G0:", ("PASS" if ok_gate else "FAIL") if complete else ("INCOMPLETE" + ("" if ok_gate else ", and a completed gate cell is outside tolerance")))
