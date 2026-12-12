"""Track A dev: floors of the from-scratch audited arms from saved outcomes. Markdown."""
import glob
import json
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import floors  # noqa: E402

d = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "results", "phase1", "dev")
print("| Method | Budget (bytes) | Audit per task | Audit share | Buffer examples | FAA (val) | Old-task acc | F1 | Min floor | Final floors above reference |")
print("|---|---|---|---|---|---|---|---|---|---|")
rows = []
for p in sorted(glob.glob(os.path.join(d, "*_B*_a*_s*.json"))):
    r = json.load(open(p))
    a, B = r["audit_per_task"], r["budget_bytes"]
    acc = np.array(r["acc_cil"])
    old = 100 * np.mean(acc[9][:9])
    if a:
        z = np.load(p[:-5] + "_correct.npz")
        s = floors.score({k: z[k] for k in z.files}, r["seed"], a, 10)
        f1, mn, v = f"{s['F1']:.2f}", f"{s['min_final_floor']:.2f}", str(s["final_violations_vs_reference"])
    else:
        f1 = mn = v = ""
    rows.append((r["method"], B, a, f"| {r['method']} | {B:,} | {a} | {100*a*10*3073/B:.0f}% | {r['buffer_examples']} | {r['faa_cil']:.2f} | {old:.2f} | {f1} | {mn} | {v} |"))
for _, _, _, line in sorted(rows):
    print(line)
