"""Phase 5 scoring (PREREG_PHASE5_DRAFT.md, sections 6 and 7). Fixed before any dev run.

Dev (seeds 70-74): prints means and the thresholds the rule gives.
  diff1 = F1(Ubox) - F1(P1)   paired by seed   (PSMU's memory: 49,432 bytes)
  diff2 = F1(U)    - F1(P2)   paired by seed   (our memory: 1,570,000 bytes)
  t_k = max(0, floor(mean dev diff_k - max(4.0, 3 x sd_k)))   sd: ddof 1 over the 5 dev seeds
  K_k is claimed only if the dev mean diff_k is above 4.0; otherwise it is reported only.
Confirmatory (seeds 700-719): reads the lock's json block {t1, t2, K1_claimed, K2_claimed} and
scores K1, K2 and K3 (validity: at most 3 of 20 runs per arm with a final old-task floor above
that task's test accuracy).

    python score5.py --res <dir> --dev
    python score5.py --res <dir> --confirmatory --lock continual/phase5/PREREG_PHASE5.md
"""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import os
import re
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common5 as C  # noqa: E402

DEV = list(range(70, 75))
CONF = list(range(700, 720))
ARMS = ["U", "Ubox", "P1", "P2"]
CLAIM_ABOVE = 4.0
VALIDITY_MAX = 3


def rule(v) -> float:
    v = np.asarray(v, float)
    sd = float(np.std(v, ddof=1)) if len(v) > 1 else 0.0
    return float(max(0, math.floor(v.mean() - max(4.0, 3 * sd))))


def load(res, seeds):
    recs, problems = {}, []
    hashes = set()
    for arm in ARMS:
        for s in seeds:
            f = os.path.join(res, f"{arm}_s{s}.json")
            if not os.path.exists(f):
                problems.append(f"missing {arm} seed {s}")
                continue
            r = json.load(open(f))
            if r.get("smoke"):
                problems.append(f"smoke record {f}")
            if r.get("psmu_commit", "")[:7] != C.PSMU_COMMIT:
                problems.append(f"{f}: PSMU commit {r.get('psmu_commit')}")
            hashes.add(r.get("code_sha256"))
            recs[(arm, s)] = r
    if len(hashes) > 1:
        problems.append(f"more than one code hash: {sorted(hashes)}")
    return recs, problems, hashes


def summary(recs, seeds):
    out = {}
    for arm in ARMS:
        rs = [recs[(arm, s)] for s in seeds if (arm, s) in recs]
        if not rs:
            continue
        out[arm] = {
            "n": len(rs),
            "F1": float(np.mean([r["F1"] for r in rs])),
            "F1_sd": float(np.std([r["F1"] for r in rs], ddof=1)) if len(rs) > 1 else 0.0,
            "old_acc": float(np.mean([r["final_old_acc_test"] for r in rs])),
            "mean_acc": float(np.mean([r["final_mean_acc_test"] for r in rs])),
            "validity_runs": int(sum(r["validity_test_violations"] > 0 for r in rs)),
        }
    for k, (a, b) in {"diff1": ("Ubox", "P1"), "diff2": ("U", "P2")}.items():
        v = [recs[(a, s)]["F1"] - recs[(b, s)]["F1"] for s in seeds if (a, s) in recs and (b, s) in recs]
        if v:
            out[k] = {"values": v, "mean": float(np.mean(v)), "sd": float(np.std(v, ddof=1)) if len(v) > 1 else 0.0,
                      "threshold_by_rule": rule(v), "claim": bool(np.mean(v) > CLAIM_ABOVE)}
    p1 = [recs[("P1", s)] for s in seeds if ("P1", s) in recs]
    if p1:
        out["P1_released_style_minus_valid"] = float(np.mean([r["released_style_cert_mean_old"] - r["F1"] for r in p1]))
        out["P1_containment_failures"] = int(sum(c["max_param_outside_box"] > 1e-6 for r in p1
                                                 for c in r["certificates"].values()))
    return out


def lock_block(path):
    txt = open(path).read()
    if "STATUS: LOCKED" not in txt:
        raise SystemExit("lock file is not marked STATUS: LOCKED")
    m = re.search(r"```json\s*(\{.*?\})\s*```", txt, re.S)
    return json.loads(m.group(1)), hashlib.sha256(txt.encode()).hexdigest()


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--res", required=True)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--dev", action="store_true")
    g.add_argument("--confirmatory", action="store_true")
    ap.add_argument("--lock")
    a = ap.parse_args()
    seeds = DEV if a.dev else CONF
    recs, problems, hashes = load(a.res, seeds)
    s = summary(recs, seeds)
    report = {"seeds": seeds, "problems": problems, "code_sha256": sorted(h for h in hashes if h), "summary": s}
    if a.confirmatory:
        lock, lock_sha = lock_block(a.lock)
        report["lock"] = lock
        report["lock_sha256"] = lock_sha
        if problems:
            report["verdict"] = "NO VERDICT: " + "; ".join(problems)
        else:
            rows = {}
            if lock["K1_claimed"]:
                rows["K1"] = s["diff1"]["mean"] >= lock["t1"]
            if lock["K2_claimed"]:
                rows["K2"] = s["diff2"]["mean"] >= lock["t2"]
            for arm in ARMS:
                rows[f"K3_{arm}"] = s[arm]["validity_runs"] <= VALIDITY_MAX
            report["rows"] = rows
            report["verdict"] = "PASS" if all(rows.values()) else "FAIL: " + ", ".join(k for k, v in rows.items() if not v)
    print(json.dumps(report, indent=1))


if __name__ == "__main__":
    main()
