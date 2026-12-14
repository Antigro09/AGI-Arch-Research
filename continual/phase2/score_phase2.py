"""Score the Phase 2 confirmatory runs against claims.py (PREREG_PHASE2.md, section 5).

Reads results/phase2/trackB_confirmatory/*.json. Every cell needs exactly seeds 300..319,
otherwise the part is INCOMPLETE. Means over the 20 seeds, unrounded; a value exactly at a
threshold meets it. Markdown out.
"""
from __future__ import annotations

import glob
import json
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import claims as C  # noqa: E402


def load(d, role="confirmatory"):
    out = {}
    for p in glob.glob(os.path.join(d, "*.json")):
        r = json.load(open(p))
        if r.get("role") != role or r.get("phase") != 2:
            continue
        if r["encoder"] == "task1" and r["enc_seed"] != r["seed"]:
            continue  # the control uses one encoder per run seed
        out[(r["dataset"], r["encoder"], r["method"], r["quant"], r["budget_bytes"], round(r["audit_share"], 2),
             r["audit_store"], r["seed"])] = r
    return out


def cell(runs, key_fn, seeds):
    rs = [runs.get(key_fn(s)) for s in seeds]
    return rs if all(r is not None for r in rs) else None


def violating(r) -> bool:
    T = r["T"]
    fl = np.array(r["floors"]["floors"][T - 1][: T - 1])
    return bool(np.any(fl > np.array(r["acc_test"][T - 1][: T - 1])))


def score(runs, claims=None, seeds=None, out=print):
    claims = C.CLAIMS if claims is None else claims
    seeds = C.CONF_SEEDS if seeds is None else seeds
    for name, c in claims.items():
        for part in ("lever", "floor"):
            if any(v is None for v in c[part].values()):
                raise SystemExit(f"claim {name}: {part} thresholds are not set; they are set at the lock")
    results = {}
    out("# Phase 2 confirmatory result\n")
    out("| Claim | Part | Budget (bytes) | Value | Rule | Verdict |")
    out("|---|---|---|---|---|---|")
    n = len(seeds)
    for name, c in claims.items():
        ds, enc = c["dataset"], c["encoder"]
        for B in C.BUDGETS:
            k = lambda m, sh, st: (lambda s: (ds, enc, m, "int4", B, sh, st, s))  # noqa: E731
            b3, b4 = cell(runs, k("er_ace", 0.25, "code"), seeds), cell(runs, k("er_ace", 0.25, "fp32"), seeds)
            b2, nc = cell(runs, k("er_ace", 0.0, "code"), seeds), cell(runs, k("ncm", 0.25, "code"), seeds)
            if b3 is None or b4 is None or b2 is None or (c["replay"] and nc is None):
                out(f"| {name} | all | {B:,} | | | INCOMPLETE |")
                results[(name, B)] = None
                continue
            f3 = np.mean([r["floors"]["F1"] for r in b3])
            f4 = np.mean([r["floors"]["F1"] for r in b4])
            a3 = np.mean([r["faa_test"] for r in b3])
            a2 = np.mean([r["faa_test"] for r in b2])
            nv = sum(violating(r) for r in b3)
            tl, tf = c["lever"][B], c["floor"][B]
            parts = [("lever", f3 - f4 >= tl, f"F1 {f3:.2f} (codes) - {f4:.2f} (float32) = {f3 - f4:+.2f}", f">= {tl}"),
                     ("floor", f3 >= tf, f"F1 {f3:.2f}", f">= {tf}"),
                     ("price", a2 - a3 <= C.PRICE_MAX, f"FAA {a2:.2f} (no audit) - {a3:.2f} (audited) = {a2 - a3:+.2f}",
                      f"<= {C.PRICE_MAX}")]
            if c["replay"]:
                an = np.mean([r["faa_test"] for r in nc])
                parts.append(("replay", a3 - an >= C.REPLAY_MIN, f"FAA {a3:.2f} - {an:.2f} (class means) = {a3 - an:+.2f}",
                              f">= {C.REPLAY_MIN}"))
            parts.append(("validity", nv <= C.MAX_VIOLATING_RUNS, f"{nv} of {n} runs with a final floor above test accuracy",
                          f"<= {C.MAX_VIOLATING_RUNS}"))
            for part, ok, val, rule in parts:
                out(f"| {name} | {part} | {B:,} | {val} | {rule} | {'PASS' if ok else 'FAIL'} |")
            results[(name, B)] = all(p[1] for p in parts)
    out("")
    for name in claims:
        rs = [v for (nm, _), v in results.items() if nm == name]
        s = "INCOMPLETE" if any(v is None for v in rs) else ("PASS" if all(rs) else "FAIL")
        out(f"- Claim {name}: **{s}** (holds only if every part holds at both budgets)")
    return results


if __name__ == "__main__":
    base = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "results", "phase2")
    score(load(os.path.join(base, "trackB_confirmatory")))
