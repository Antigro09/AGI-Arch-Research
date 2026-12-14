"""Summarise the Phase 2 dev runs (dev val split only) and print the thresholds that the
pre-committed rule in claims.propose_thresholds gives. Markdown out.

Also prints, per cell, the lever that Clopper-Pearson arithmetic alone predicts from the
mean held-out accuracy of the old tasks: B3 and B4 are the same learner with the same
accuracy, and differ only in how many audit items fit the bytes, so the lever is a
function of accuracy and audit size. The observed lever should sit close to it; a large
gap means a bug, not a finding.
"""
from __future__ import annotations

import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, ".."))
import claims as C  # noqa: E402
from gate import clopper_pearson_lb  # noqa: E402
from score_phase2 import cell, load  # noqa: E402


def cp_pred(p: float, n: int, T: int) -> float:
    return 100 * clopper_pearson_lb(int(round(p * n)), n, 0.05 / (T * (T + 1) // 2)) if n else 0.0


def summarize(runs, seeds=None, out=print):
    seeds = C.DEV_SEEDS if seeds is None else seeds
    combos = [(c["dataset"], c["encoder"], name, c["kind"], c["replay"]) for name, c in C.CLAIMS.items()]
    combos += [(ds, enc, f"{ds}/{enc} (reported only)", "pretrained", True) for ds, enc in C.REPORTED_ONLY]
    proposals = {}
    out(f"# Phase 2 dev summary (seeds {seeds[0]}-{seeds[-1]}, dev val split)\n")
    out("| Claim | Budget | a (codes / fp32) | FAA B2 | FAA B3 | FAA NCM | F1 B3 (sd) | F1 B4 | lever | CP-predicted lever | price | replay | runs with a violation |")
    out("|---|---|---|---|---|---|---|---|---|---|---|---|---|")
    for ds, enc, name, kind, rep in combos:
        dev = {"kind": kind}
        for B in C.BUDGETS:
            k = lambda m, sh, st: (lambda s: (ds, enc, m, "int4", B, sh, st, s))  # noqa: E731
            b3, b4 = cell(runs, k("er_ace", 0.25, "code"), seeds), cell(runs, k("er_ace", 0.25, "fp32"), seeds)
            b2, nc = cell(runs, k("er_ace", 0.0, "code"), seeds), cell(runs, k("ncm", 0.25, "code"), seeds)
            if b3 is None or b4 is None or b2 is None or nc is None:
                out(f"| {name} | {B:,} | incomplete | | | | | | | | | | |")
                dev = None
                break
            T = b3[0]["T"]
            f3 = [r["floors"]["F1"] for r in b3]
            f4 = [r["floors"]["F1"] for r in b4]
            a2 = np.mean([r["faa_heldout"] for r in b2])
            a3 = np.mean([r["faa_heldout"] for r in b3])
            an = np.mean([r["faa_heldout"] for r in nc])
            p_old = np.mean([np.mean(r["acc_heldout"][T - 1][: T - 1]) for r in b3])
            n3, n4 = b3[0]["audit_per_task"], b4[0]["audit_per_task"]
            pred = cp_pred(p_old, n3, T) - cp_pred(p_old, n4, T)
            nv = sum(r["floors"]["final_violations_vs_reference"] > 0 for r in b3)
            out(f"| {name} | {B:,} | {n3} / {n4} | {a2:.2f} | {a3:.2f} | {an:.2f} | {np.mean(f3):.2f} ({np.std(f3, ddof=1):.2f}) "
                f"| {np.mean(f4):.2f} | {np.mean(f3) - np.mean(f4):+.2f} | {pred:+.2f} | {a2 - a3:+.2f} | {a3 - an:+.2f} | {nv} of {len(seeds)} |")
            dev[B] = {"F1_B3": f3, "F1_B4": f4}
            if rep:
                dev[B]["replay"] = [r3["faa_heldout"] - rn["faa_heldout"] for r3, rn in zip(b3, nc)]
        if dev is not None and "reported only" not in name:
            proposals[name] = C.propose_thresholds(dev)
    out("\n## Thresholds from the pre-committed rule (claims.propose_thresholds)\n")
    out("| Claim | lever small | lever large | floor small | floor large | replay part |")
    out("|---|---|---|---|---|---|")
    for name, p in proposals.items():
        rp = ("kept" if p["replay_kept"] else "dropped") if C.CLAIMS[name]["replay"] else "not part of this claim"
        out(f"| {name} | {p['lever'][C.B_SMALL]} | {p['lever'][C.B_LARGE]} | {p['floor'][C.B_SMALL]} | {p['floor'][C.B_LARGE]} | {rp} |")
    return proposals


if __name__ == "__main__":
    base = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "results", "phase2")
    summarize(load(os.path.join(base, "trackB_dev"), role="dev"))
