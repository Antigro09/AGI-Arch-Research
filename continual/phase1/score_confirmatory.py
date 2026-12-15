"""Score the Phase 1 confirmatory runs against PREREG_PHASE1.md, section 4. Markdown out.

Reads results/phase1/trackB_confirmatory/*.json and results/phase1/confirmatory/*.json.
Every cell needs exactly seeds 100..119; otherwise the part is INCOMPLETE. Means over the
20 seeds, unrounded; a value exactly at a threshold meets it. This file was written and
committed before the lock and is not changed after it.
"""
from __future__ import annotations

import glob
import json
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
SEEDS = list(range(100, 120))
B_SMALL, B_LARGE, B_XL = 1_536_500, 6_146_000, 15_365_000
T = 10
MAX_VIOLATING_RUNS = 3

# (lever threshold, price threshold, replay threshold or None) per budget
CLAIM_B = {"imagenet": {B_SMALL: (10.0, 2.0, 3.0), B_LARGE: (5.0, 2.0, 3.0)},
           "task1": {B_SMALL: (5.0, 2.0, None), B_LARGE: (4.0, 2.0, None)}}
# budget -> (audit per task, price threshold, F1 threshold)
CLAIM_A = {B_LARGE: (50, 5.0, 18.0), B_XL: (125, 4.0, 30.0)}


def load_b(d):
    out = {}
    for p in glob.glob(os.path.join(d, "*.json")):
        r = json.load(open(p))
        if r.get("role") != "confirmatory":
            continue
        if r["encoder"] == "task1" and r["enc_seed"] != r["seed"]:
            continue  # the control uses one encoder per run seed
        out[(r["encoder"], r["method"], r["quant"], r["budget_bytes"], round(r["audit_share"], 2), r["audit_store"], r["seed"])] = r
    return out


def load_a(d):
    out = {}
    for p in glob.glob(os.path.join(d, "*.json")):
        r = json.load(open(p))
        if r.get("role") != "confirmatory" or r.get("smoke"):
            continue
        out[(r["method"], r["budget_bytes"], r["audit_per_task"], r["seed"])] = r
    return out


def cell(runs, key_fn):
    rs = [runs.get(key_fn(s)) for s in SEEDS]
    return rs if all(r is not None for r in rs) else None


def violating(r, acc_final) -> bool:
    fl = np.array(r["floors"]["floors"][T - 1][: T - 1])
    return bool(np.any(fl > np.array(acc_final[: T - 1])))


def verdict(ok):
    return "PASS" if ok else "FAIL"


def score(b_runs, a_runs, out=print):
    results = {}
    out("# Phase 1 confirmatory result\n")
    out("| Claim | Part | Budget (bytes) | Value | Rule | Verdict |")
    out("|---|---|---|---|---|---|")
    for enc, name in (("imagenet", "B"), ("task1", "B-control")):
        for B, (t_lever, t_price, t_replay) in CLAIM_B[enc].items():
            b3 = cell(b_runs, lambda s: (enc, "er_ace", "int4", B, 0.25, "code", s))
            b4 = cell(b_runs, lambda s: (enc, "er_ace", "int4", B, 0.25, "fp32", s))
            b2 = cell(b_runs, lambda s: (enc, "er_ace", "int4", B, 0.0, "code", s))
            nc = cell(b_runs, lambda s: (enc, "ncm", "int4", B, 0.25, "code", s))
            if b3 is None or b4 is None or b2 is None or (t_replay is not None and nc is None):
                out(f"| {name} | all | {B:,} | | | INCOMPLETE |")
                results[(name, B)] = None
                continue
            f3 = np.mean([r["floors"]["F1"] for r in b3])
            f4 = np.mean([r["floors"]["F1"] for r in b4])
            a3 = np.mean([r["faa_test"] for r in b3])
            a2 = np.mean([r["faa_test"] for r in b2])
            nv = sum(violating(r, r["acc_test"][T - 1]) for r in b3)
            parts = [("lever", f3 - f4 >= t_lever, f"F1 {f3:.2f} (codes) - {f4:.2f} (float32) = {f3 - f4:+.2f}", f">= {t_lever}"),
                     ("price", a2 - a3 <= t_price, f"FAA {a2:.2f} (no audit) - {a3:.2f} (audited) = {a2 - a3:+.2f}", f"<= {t_price}"),
                     ("validity", nv <= MAX_VIOLATING_RUNS, f"{nv} of 20 runs with a final floor above test accuracy", f"<= {MAX_VIOLATING_RUNS}")]
            if t_replay is not None:
                an = np.mean([r["faa_test"] for r in nc])
                parts.insert(2, ("replay", a3 - an >= t_replay, f"FAA {a3:.2f} - {an:.2f} (class means) = {a3 - an:+.2f}", f">= {t_replay}"))
            for part, ok, val, rule in parts:
                out(f"| {name} | {part} | {B:,} | {val} | {rule} | {verdict(ok)} |")
            results[(name, B)] = all(p[1] for p in parts)
    for B, (a, t_price, t_f1) in CLAIM_A.items():
        au = cell(a_runs, lambda s: ("er_ace", B, a, s))
        un = cell(a_runs, lambda s: ("er_ace", B, 0, s))
        if au is None or un is None:
            out(f"| A | all | {B:,} | | | INCOMPLETE |")
            results[("A", B)] = None
            continue
        fa = np.mean([r["faa_cil"] for r in au])
        fu = np.mean([r["faa_cil"] for r in un])
        f1 = np.mean([r["floors"]["F1"] for r in au])
        nv = sum(violating(r, r["acc_cil"][T - 1]) for r in au)
        parts = [("price", fu - fa <= t_price, f"FAA {fu:.2f} (no audit) - {fa:.2f} (audited) = {fu - fa:+.2f}", f"<= {t_price}"),
                 ("floor", f1 >= t_f1, f"F1 {f1:.2f}", f">= {t_f1}"),
                 ("validity", nv <= MAX_VIOLATING_RUNS, f"{nv} of 20 runs with a final floor above test accuracy", f"<= {MAX_VIOLATING_RUNS}")]
        for part, ok, val, rule in parts:
            out(f"| A | {part} | {B:,} | {val} | {rule} | {verdict(ok)} |")
        results[("A", B)] = all(p[1] for p in parts)
    out("")
    for name in ("B", "B-control", "A"):
        rs = [v for (n, _), v in results.items() if n == name]
        s = "INCOMPLETE" if any(v is None for v in rs) else verdict(all(rs))
        out(f"- Claim {name}: **{s}** (holds only if every part holds at both budgets)")
    return results


if __name__ == "__main__":
    base = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "results", "phase1")
    score(load_b(os.path.join(base, "trackB_confirmatory")), load_a(os.path.join(base, "confirmatory")))
