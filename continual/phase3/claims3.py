"""Phase 3 dev scoring and the threshold rule (PREREG_PHASE3_DRAFT.md, section 6), fixed before
any dev run of C1, E0 or E1.

  t1 = max(0, floor(mean dev diff - max(4.0, 3 x sd)))   diff = F1(C1) - F1(C0 at delta 0.05), paired by seed
  K1 is claimed only if the dev mean diff is above 4.0; otherwise it becomes a reported comparison.
  t4[B] = max(0, floor(mean dev F1(E1, B) - max(4.0, 3 x sd)))
  sd = sample standard deviation (ddof 1) across the 5 dev seeds, as in Phase 2.
K2 (price <= 2.0) and K3 (validity <= 3 of 20) are fixed and not set from dev.

Usage (CoP2L environment, which has their bound function):
  python continual/phase3/claims3.py --code .local-cop2l/code > continual/results/phase3/DEV_SUMMARY.md
"""
from __future__ import annotations

import argparse
import json
import math
import os
import statistics as st
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common3  # noqa: E402

RES = os.path.join(HERE, "..", "results", "phase3")
K1_CLAIM_ABOVE = 4.0
T = common3.T


def rule(values) -> float:
    v = np.asarray(values, float)
    sd = float(np.std(v, ddof=1)) if len(v) > 1 else 0.0
    return float(max(0, math.floor(v.mean() - max(4.0, 3 * sd))))


def c0_file(seed: int, cached: bool) -> str:
    """Cached C0 (patch P2) if the equivalence check passed, else the authors' uncached runs."""
    cands = [os.path.join(RES, "C0c_dev", f"c0_s{seed}.json")] if cached else \
        [os.path.join(RES, sub, f"cop2l_dino_vit_{seed}.json") for sub in ("gate", "C0_dev")]
    for f in cands:
        if os.path.exists(f):
            return f
    raise FileNotFoundError(f"C0 seed {seed}")


def c0_floor(d: dict, kl, delta: float) -> float:
    p1 = d["bound"][f"task_{T-1}_p1"]
    b = [kl(p1["first_compression_size"][j], p1["second_compression_size"][j], p1["dataset_size"][j],
            p1["complement_error"][j], T - 1, p1["c_star_list"], p1["k"], delta) for j in range(T)]
    return st.mean(100 * (1 - x) for x in b[:-1])


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--code", required=True)
    ap.add_argument("--cached", action="store_true", help="C0 and C1 from the P2 runs")
    a = ap.parse_args()
    sys.path.insert(0, os.path.abspath(a.code))
    from bound.bound_kl import kl_bound_for_update as kl  # the authors' function, unchanged

    seeds = common3.DEV_SEEDS
    rows, diffs = [], []
    for s in seeds:
        c0 = common3.load_c0(c0_file(s, a.cached))
        c1 = json.load(open(os.path.join(RES, "C1c_dev" if a.cached else "C1_dev", f"c1_s{s}.json")))
        f0, f001 = c0_floor(c0, kl, 0.05), c0_floor(c0, kl, 0.01)
        f1 = c1["floors"]["F1"]
        diffs.append(f1 - f0)
        p1 = c0["bound"][f"task_{T-1}_p1"]
        rows.append(f"| {s} | {f1:.2f} | {f0:.2f} | {f001:.2f} | {f1 - f0:+.2f} | {c1['faa_heldout']:.2f} | "
                    f"{p1['old_task_indices_read'] * 3073:,} | {c1['plan']['mem_size']} | {c1['wall_seconds'] / 60:.0f} |")
    e = {}
    for B in (common3.BUDGET_SMALL, common3.BUDGET_LARGE):
        e[B] = {"F1": [], "FAA_E1": [], "FAA_E0": []}
        for s in seeds:
            d1 = json.load(open(os.path.join(RES, "trackB_dev", f"c100_dino_vits8_er_ace_int4_B{B}_sh25_code_s{s}.json")))
            d0 = json.load(open(os.path.join(RES, "trackB_dev", f"c100_dino_vits8_er_ace_int4_B{B}_sh0_code_s{s}.json")))
            e[B]["F1"].append(d1["floors"]["F1"])
            e[B]["FAA_E1"].append(d1["faa_heldout"])
            e[B]["FAA_E0"].append(d0["faa_heldout"])

    md = float(np.mean(diffs))
    sd = float(np.std(diffs, ddof=1))
    k1 = md > K1_CLAIM_ABOVE
    t1 = rule(diffs)
    print("# Phase 3 dev summary (seeds 40-44, dev val split; C0 as published)\n")
    print("## C1 (our audit on CoP2L's learner) vs C0 (CoP2L's own certificate), 6,146,000 B\n")
    print("| Seed | F1 C1 (ours) | F1 C0 (delta 0.05) | F1 C0 (delta 0.01) | Diff | FAA C1 (val) | C0 old-task bytes read | C1 buffer images | C1 minutes |")
    print("|---|---|---|---|---|---|---|---|---|")
    print("\n".join(rows))
    print(f"\nMean diff {md:+.2f}, sd {sd:.2f}. K1 {'CLAIMED' if k1 else 'NOT CLAIMED (reported only)'}"
          f" (claimed only if the mean diff is above {K1_CLAIM_ABOVE}). Rule threshold t1 = {t1:.0f}.\n")
    print("## E0 / E1 (our pipeline on DINO ViT-S/8)\n")
    print("| Budget | F1 E1 mean | sd | t4 | FAA E1 (val) | FAA E0 (val) |")
    print("|---|---|---|---|---|---|")
    t4 = {}
    for B, v in e.items():
        t4[B] = rule(v["F1"])
        print(f"| {B:,} | {np.mean(v['F1']):.2f} | {np.std(v['F1'], ddof=1):.2f} | {t4[B]:.0f} | "
              f"{np.mean(v['FAA_E1']):.2f} | {np.mean(v['FAA_E0']):.2f} |")
    print("\n## Proposed thresholds (by the rule above)\n")
    print(f"- K1: {'mean F1(C1) - F1(C0, delta 0.05) >= ' + format(t1, '.0f') if k1 else 'reported, not claimed'}")
    print("- K2: FAA(C0) - FAA(C1) <= 2.0 (fixed)")
    print("- K3: at most 3 of 20 runs with a final floor above test accuracy, for C1 and for E1 at each budget (fixed)")
    for B in t4:
        print(f"- K4 at {B:,} B: mean F1(E1) >= {t4[B]:.0f}")
    print("\n```json")
    print(json.dumps({"K1_claimed": k1, "t1": t1, "t4": {str(B): v for B, v in t4.items()}}))
    print("```")


if __name__ == "__main__":
    main()
