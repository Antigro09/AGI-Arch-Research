"""Summarise the track B dev grid: mean over dev seeds per configuration.
Usage: summarize_trackb.py <encoder> [results dir]. Prints markdown."""
import glob
import json
import os
import sys
from collections import defaultdict

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
enc = sys.argv[1]
d = sys.argv[2] if len(sys.argv) > 2 else os.path.join(HERE, "..", "results", "phase1", "trackB_dev")
G = defaultdict(list)
for p in glob.glob(os.path.join(d, f"{enc}_*.json")):
    r = json.load(open(p))
    if "_lr" in os.path.basename(p):
        continue
    G[(r["budget_bytes"], r["method"], r["quant"], r["audit_share"], r["audit_store"])].append(r)


def row(k, rs):
    f = [r["floors"] for r in rs]
    has = f[0] is not None
    return {
        "key": k, "n": len(rs), "faa": np.mean([r["faa_heldout"] for r in rs]),
        "old": np.mean([r["old_task_acc_heldout"] for r in rs]),
        "a": rs[0]["audit_per_task"], "cap": rs[0]["buffer_items"],
        "F1": np.mean([x["F1"] for x in f]) if has else float("nan"),
        "minf": np.mean([x["min_final_floor"] for x in f]) if has else float("nan"),
        "viol": sum(x["final_violations_vs_reference"] for x in f) if has else 0,
        "viol_any": sum(x["any_violation_vs_reference"] for x in f) if has else 0,
    }


rows = [row(k, v) for k, v in G.items()]
print(f"# Track B dev grid, encoder `{enc}`: {sum(r['n'] for r in rows)} runs, {len(rows)} configurations\n")
for B in sorted({r["key"][0] for r in rows}):
    print(f"## Budget {B:,} bytes\n")
    print("Accuracy without audit (FAA on the dev validation split, mean of seeds):\n")
    print("| Method | fp32 | int8 | int4 | bit1 | buffer items (fp32 / int8 / int4 / bit1) |")
    print("|---|---|---|---|---|---|")
    for m in ("ncm", "er", "derpp", "er_ace"):
        cells, caps = [], []
        for q in ("fp32", "int8", "int4", "bit1"):
            r = next((x for x in rows if x["key"] == (B, m, q, 0.0, "code")), None)
            cells.append(f"{r['faa']:.2f}" if r else "")
            caps.append(str(r["cap"]) if r else "")
        print(f"| {m} | " + " | ".join(cells) + " | " + " / ".join(caps) + " |")
    print("\nBest audited configurations by F1 (mean final floor over old tasks):\n")
    print("| Method | Quant | Share | Audit stored as | a per task | Buffer items | FAA | Old-task acc | F1 | Min floor | Floors above reference (final / any), 3 seeds |")
    print("|---|---|---|---|---|---|---|---|---|---|---|")
    aud = sorted([r for r in rows if r["key"][0] == B and r["key"][3] > 0], key=lambda r: -r["F1"])
    for r in aud[:12]:
        _, m, q, sh, st = r["key"]
        print(f"| {m} | {q} | {sh:.2f} | {st} | {r['a']} | {r['cap']} | {r['faa']:.2f} | {r['old']:.2f} | {r['F1']:.2f} | {r['minf']:.2f} | {r['viol']} / {r['viol_any']} |")
    print("\nStorage lever, same method, quantiser and share: audit stored as codes against float32:\n")
    print("| Method | Quant | Share | a (code) | a (fp32) | F1 (code) | F1 (fp32) | Difference |")
    print("|---|---|---|---|---|---|---|---|")
    for m in ("ncm", "er_ace"):
        for q in ("int8", "int4", "bit1"):
            for sh in (0.1, 0.25, 0.5):
                c = next((x for x in rows if x["key"] == (B, m, q, sh, "code")), None)
                f = next((x for x in rows if x["key"] == (B, m, q, sh, "fp32")), None)
                if c and f:
                    print(f"| {m} | {q} | {sh:.2f} | {c['a']} | {f['a']} | {c['F1']:.2f} | {f['F1']:.2f} | {c['F1'] - f['F1']:+.2f} |")
    print()
