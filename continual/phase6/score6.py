"""Phase 6 scoring (PREREG_PHASE6_DRAFT.md, sections 6 and 7). Fixed before any run on real data.

Dev (seeds 80-84): prints means and the thresholds the rule gives.
  diff1 = F1(Ubox) - F1(P1)   paired by seed   (PSMU's memory: 410,400 bytes)
  diff2 = F1(U)    - F1(P2)   paired by seed   (6,146,000 bytes)
Phase 5's rule (score5.rule): t_k = max(0, floor(mean - max(4.0, 3 sd))); K_k is claimed only if
the dev mean difference is above 4.0.
Confirmatory (seeds 800-819): scores K1, K2 and K3 against the json block of the lock.

    python score6.py --res <dir> --dev
    python score6.py --res <dir> --confirmatory --lock continual/phase6/PREREG_PHASE6.md
"""
from __future__ import annotations

import argparse
import json
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import common6 as C  # noqa: E402
from score5 import CLAIM_ABOVE, VALIDITY_MAX, lock_block, rule  # noqa: E402

ARMS = ["U", "Ubox", "P1", "P2", "V", "Vbox"]
CLAIM_ARMS = ["U", "Ubox", "P1", "P2"]
DIFFS = {"diff1": ("Ubox", "P1"), "diff2": ("U", "P2"),
         "reported_recipe_box": ("Vbox", "P1"), "reported_recipe_big": ("V", "P2")}


def sd(v) -> float:
    return float(np.std(v, ddof=1)) if len(v) > 1 else 0.0


def load(res: str, seeds, role: str):
    recs, problems = {}, []
    for arm in ARMS:
        for s in seeds:
            f = os.path.join(res, f"{arm}_s{s}.json")
            if not os.path.exists(f):
                problems.append(f"missing {arm} seed {s}")
                continue
            r = json.load(open(f))
            if r["psmu_commit"][:7] != C.C5.PSMU_COMMIT:
                problems.append(f"{f}: PSMU commit {r['psmu_commit']}")
            if r["role"] != role:
                problems.append(f"{f}: role {r['role']}")
            recs[(arm, s)] = r
    hashes = sorted({r["code_sha256"] for r in recs.values()})
    if len(hashes) > 1:
        problems.append(f"more than one code hash: {hashes}")
    hps = {json.dumps(r["hp"], sort_keys=True) for (arm, _), r in recs.items() if arm in ("P1", "P2")}
    if len(hps) > 2:
        problems.append(f"PSMU settings differ between runs: {sorted(hps)}")
    return recs, problems, hashes


def summary(recs: dict, seeds) -> dict:
    out = {}
    for arm in ARMS:
        rs = [recs[(arm, s)] for s in seeds if (arm, s) in recs]
        if rs:
            f1 = [r["F1"] for r in rs]
            out[arm] = {"n": len(rs), "F1": float(np.mean(f1)), "F1_sd": sd(f1),
                        "old_acc": float(np.mean([r["final_old_acc"] for r in rs])),
                        "mean_acc": float(np.mean([r["final_mean_acc"] for r in rs])),
                        "mean_floor_per_old_task": np.mean([r["final_floors"] for r in rs], axis=0).round(4).tolist(),
                        "validity_runs": int(sum(r["validity_violations"] > 0 for r in rs))}
    for k, (a, b) in DIFFS.items():
        v = [recs[(a, s)]["F1"] - recs[(b, s)]["F1"] for s in seeds if (a, s) in recs and (b, s) in recs]
        if v:
            out[k] = {"values": v, "mean": float(np.mean(v)), "sd": sd(v)}
            if k in ("diff1", "diff2"):
                out[k].update(threshold_by_rule=rule(v), claim=bool(np.mean(v) > CLAIM_ABOVE))
    p1 = [recs[("P1", s)] for s in seeds if ("P1", s) in recs]
    if p1:
        out["P1_released_style_minus_valid"] = float(np.mean([r["released_style_cert_mean_old"] - r["F1"] for r in p1]))
        out["P1_containment_failures"] = int(sum(c["max_param_outside_box"] > 1e-6 for r in p1
                                                 for c in r["certificates"].values()))
    return out


def verdict(s: dict, lock: dict) -> tuple[dict, str]:
    rows = {k: s[d]["mean"] >= lock[t] for k, d, t in (("K1", "diff1", "t1"), ("K2", "diff2", "t2"))
            if lock[f"{k}_claimed"]}
    rows.update({f"K3_{a}": s[a]["validity_runs"] <= VALIDITY_MAX for a in CLAIM_ARMS})
    missed = [k for k, v in rows.items() if not v]
    return rows, "FAIL: " + ", ".join(missed) if missed else "PASS"


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--res", required=True)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--dev", action="store_true")
    g.add_argument("--confirmatory", action="store_true")
    ap.add_argument("--lock")
    a = ap.parse_args()
    seeds, role = (C.DEV_SEEDS, "dev") if a.dev else (C.CONF_SEEDS, "confirmatory")
    recs, problems, hashes = load(a.res, seeds, role)
    s = summary(recs, seeds)
    report = {"seeds": list(seeds), "problems": problems, "code_sha256": hashes, "summary": s}
    if a.confirmatory:
        lock, report["lock_sha256"] = lock_block(a.lock)
        report["lock"] = lock
        if not problems and hashes != [lock["code_sha256"]]:
            problems.append(f"code hash {hashes} is not the locked {lock['code_sha256']}")
        if problems:
            report["verdict"] = "NO VERDICT: " + "; ".join(problems)
        else:
            report["rows"], report["verdict"] = verdict(s, lock)
    print(json.dumps(report, indent=1))


if __name__ == "__main__":
    main()
