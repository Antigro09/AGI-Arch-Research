"""Score the Phase 3 confirmatory runs against the locked thresholds (PREREG_PHASE3.md).

Reads the thresholds from the ```json block of PREREG_PHASE3.md (written at the lock) and the
result files of seeds 500-519. Means over seeds, unrounded; a value exactly at a threshold
meets it. Run with the CoP2L environment (it needs the authors' bound function for C0):
  python continual/phase3/score_phase3.py --code .local-cop2l/code > continual/results/phase3/CONFIRMATORY_RESULT.md
"""
from __future__ import annotations

import argparse
import json
import os
import re
import statistics as st
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common3  # noqa: E402

RES = os.path.join(HERE, "..", "results", "phase3")
T = common3.T
F_MIN_BYTES = 100_000_000
PRICE_MAX = 2.0
MAX_VIOLATING = 3


def locked_thresholds() -> dict:
    if not common3.prereg_locked():
        raise SystemExit("PREREG_PHASE3.md is not LOCKED")
    text = open(common3.PREREG).read()
    m = re.search(r"```json\n(.*?)\n```", text, re.S)
    return json.loads(m.group(1))


def violating(floors_final, acc_final) -> bool:
    return bool(np.any(np.array(floors_final[: T - 1]) > np.array(acc_final[: T - 1])))


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--code", required=True)
    a = ap.parse_args()
    sys.path.insert(0, os.path.abspath(a.code))
    from bound.bound_kl import kl_bound_for_update as kl  # the authors' function, unchanged

    th = locked_thresholds()
    seeds = common3.CONF_SEEDS
    c0, c1 = {}, {}
    for s in seeds:
        if th.get("cached", False):
            c0[s] = common3.load_c0(os.path.join(RES, "C0c_confirmatory", f"c0_s{s}.json"))
            c1[s] = json.load(open(os.path.join(RES, "C1c_confirmatory", f"c1_s{s}.json")))
        else:
            c0[s] = common3.load_c0(os.path.join(RES, "C0_confirmatory", f"cop2l_dino_vit_{s}.json"))
            c1[s] = json.load(open(os.path.join(RES, "C1_confirmatory", f"c1_s{s}.json")))

    def c0_stats(d, delta):
        p1 = d["bound"][f"task_{T-1}_p1"]
        b = [kl(p1["first_compression_size"][j], p1["second_compression_size"][j], p1["dataset_size"][j],
                p1["complement_error"][j], T - 1, p1["c_star_list"], p1["k"], delta) for j in range(T)]
        return [1 - x for x in b]

    def c0_acc(d):
        last = d[f"task_{T-1}"]
        return [last[f"Top1_Acc_Exp/eval_phase/test_stream/Task000/Exp{n:03d}"] for n in range(T)]

    rows = []
    # F
    read = [c0[s]["bound"][f"task_{T-1}_p1"]["old_task_indices_read"] * 3073 for s in seeds]
    f_ok = min(read) >= F_MIN_BYTES
    rows.append(("F", "memory", f"old-task training bytes read by C0's final bound: min {min(read):,}, "
                 f"mean {st.mean(read):,.0f} (declared buffer 6,146,000)", f">= {F_MIN_BYTES:,} in every run", f_ok))
    # K1
    f1_c1 = [c1[s]["floors"]["F1"] for s in seeds]
    f1_c0 = [100 * st.mean(c0_stats(c0[s], 0.05)[: T - 1]) for s in seeds]
    diff = float(np.mean(f1_c1) - np.mean(f1_c0))
    if th["K1_claimed"]:
        rows.append(("K1", "certificate", f"F1 {np.mean(f1_c1):.2f} (C1, ours) - {np.mean(f1_c0):.2f} (C0, delta 0.05) = {diff:+.2f}",
                     f">= {th['t1']:.1f}", diff >= th["t1"]))
    else:
        rows.append(("K1", "certificate (reported only)", f"F1 {np.mean(f1_c1):.2f} (C1) - {np.mean(f1_c0):.2f} (C0) = {diff:+.2f}", "not claimed", None))
    # K2
    faa_c0 = [100 * st.mean(c0_acc(c0[s])) for s in seeds]
    faa_c1 = [c1[s]["faa_test"] for s in seeds]
    price = float(np.mean(faa_c0) - np.mean(faa_c1))
    rows.append(("K2", "price", f"FAA {np.mean(faa_c0):.2f} (C0) - {np.mean(faa_c1):.2f} (C1) = {price:+.2f}", f"<= {PRICE_MAX}", price <= PRICE_MAX))
    # K3
    nv = sum(violating(c1[s]["floors"]["floors"][T - 1], c1[s]["acc_test"][T - 1]) for s in seeds)
    rows.append(("K3", "validity C1", f"{nv} of 20 runs with a final old-task floor above test accuracy", f"<= {MAX_VIOLATING}", nv <= MAX_VIOLATING))
    e_f1 = {}
    for B in (common3.BUDGET_SMALL, common3.BUDGET_LARGE):
        runs = [json.load(open(os.path.join(RES, "trackB_confirmatory", f"c100_dino_vits8_er_ace_int4_B{B}_sh25_code_s{s}.json"))) for s in seeds]
        nv = sum(violating(r["floors"]["floors"][T - 1], r["acc_test"][T - 1]) for r in runs)
        rows.append(("K3", f"validity E1 at {B:,}", f"{nv} of 20 runs with a final old-task floor above test accuracy", f"<= {MAX_VIOLATING}", nv <= MAX_VIOLATING))
        e_f1[B] = (float(np.mean([r["floors"]["F1"] for r in runs])), runs)
    for B, (m, _) in e_f1.items():
        t4 = th["t4"][str(B)]
        rows.append(("K4", f"floor E1 at {B:,}", f"F1 {m:.2f}", f">= {t4:.1f}", m >= t4))

    print("# Phase 3 confirmatory result (seeds 500-519, each run once)\n")
    print("| ID | Part | Value | Rule | Verdict |")
    print("|---|---|---|---|---|")
    for r in rows:
        v = "reported" if r[4] is None else ("PASS" if r[4] else "FAIL")
        print(f"| {r[0]} | {r[1]} | {r[2]} | {r[3]} | {v} |")
    print("\n## Reported, not claimed\n")
    f001 = [100 * st.mean(c0_stats(c0[s], 0.01)[: T - 1]) for s in seeds]
    print(f"- C0 F1 at the published delta 0.01: {np.mean(f001):.2f}")
    nv0 = sum(violating(c0_stats(c0[s], 0.05), c0_acc(c0[s])) for s in seeds)
    print(f"- C0 runs with a final old-task floor (1 - bound, delta 0.05) above test accuracy: {nv0} of 20")
    for B, (m, runs) in e_f1.items():
        e0 = [json.load(open(os.path.join(RES, "trackB_confirmatory", f"c100_dino_vits8_er_ace_int4_B{B}_sh0_code_s{s}.json")))["faa_test"] for s in seeds]
        print(f"- E1 / E0 FAA at {B:,} B: {np.mean([r['faa_test'] for r in runs]):.2f} / {np.mean(e0):.2f}")
    diag0 = [100 * st.mean(1 - c0[s]["bound"][f"task_{t}_bound"][str(t)] for t in range(T)) for s in seeds]
    diag1 = [100 * st.mean(c1[s]["floors"]["floors"][t][t] for t in range(T)) for s in seeds]
    print(f"- Budget-honest comparison (each task certified at the end of its own task, delta 0.01 for CoP2L as logged): "
          f"CoP2L {np.mean(diag0):.2f}, ours {np.mean(diag1):.2f}")
    print(f"- Wall time per run, minutes: C0 {np.mean([c0[s]['time']['total_time'] for s in seeds]) / 60:.0f}, "
          f"C1 {np.mean([c1[s]['wall_seconds'] for s in seeds]) / 60:.0f}")


if __name__ == "__main__":
    main()
