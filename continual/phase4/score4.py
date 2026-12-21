"""Phase 4 scoring (PREREG_PHASE4_DRAFT.md, sections 5 and 6), fixed before any Phase 4 run.

  gate          G-R: cached C0 (DINO) on dev seeds 60-62. PASS if the mean FAA on the test file
                is within 2.0 of the published 51.59 and len(full_dataset) == 100,000 in every seed.
  spot          the uncached seed-60 run of the authors' script vs cached C0 seed 60 (reported only).
  dev           dev summary and the threshold rule (Phase 3's, unchanged):
                  t = max(0, floor(mean - max(4.0, 3 x sd))), sd with ddof 1 over the 5 dev seeds;
                  K1 (and K1p) claimed only if the dev mean diff is above 4.0.
  confirmatory  F, K1-K4 (and K1p, K3p if the lock says "control": true) on seeds 600-619, with
                the thresholds read from the ```json block of PREREG_PHASE4.md.
Means over seeds, unrounded; a value exactly at a threshold meets it.

Run with the CoP2L environment (their bound function):
  python continual/phase4/score4.py gate --code .local-cop2l-tiny/code > continual/results/phase4/GATE_RESULT.md
"""
from __future__ import annotations

import argparse
import json
import math
import os
import re
import statistics as st
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common4  # noqa: E402

RES = os.path.join(HERE, "..", "results", "phase4")
T = common4.T
TOL = 2.0
K1_CLAIM_ABOVE = 4.0
F_MIN_BYTES = 10 * common4.BUDGET_C  # 245,780,000
PRICE_MAX = 2.0
MAX_VIOLATING = 3
BYTES_PER_IMAGE = common4.IMAGE_BYTES + common4.LABEL_BYTES
KL = None


def rule(values) -> float:
    v = np.asarray(values, float)
    sd = float(np.std(v, ddof=1)) if len(v) > 1 else 0.0
    return float(max(0, math.floor(v.mean() - max(4.0, 3 * sd))))


def c0_floors(d: dict, delta: float) -> list[float]:
    """1 - CoP2L's bound for every task on the final model, recomputed with their function."""
    p1 = d["bound"][f"task_{T-1}_p1"]
    return [1 - KL(p1["first_compression_size"][j], p1["second_compression_size"][j], p1["dataset_size"][j],
                   p1["complement_error"][j], T - 1, p1["c_star_list"], p1["k"], delta) for j in range(T)]


def c0_f1(d: dict, delta: float) -> float:
    return 100 * st.mean(c0_floors(d, delta)[: T - 1])


def c0_acc(d: dict) -> list[float]:
    last = d[f"task_{T-1}"]
    return [last[f"Top1_Acc_Exp/eval_phase/test_stream/Task000/Exp{n:03d}"] for n in range(T)]


def c0_read(d: dict) -> int:
    return d["bound"][f"task_{T-1}_p1"]["old_task_indices_read"] * BYTES_PER_IMAGE


def violating(floors_final, acc_final) -> bool:
    return bool(np.any(np.array(floors_final[: T - 1]) > np.array(acc_final[: T - 1])))


def path(arm: str, enc: str, role: str, s: int) -> str:
    tag = "c" if enc == "dino" else "p"
    return os.path.join(RES, f"{arm}{tag}_{role}", f"{arm.lower()}_s{s}.json")


def gate() -> None:
    rows, faas, ok_len = [], [], True
    for s in common4.GATE_SEEDS:
        f = path("C0", "dino", "dev", s)
        if not os.path.exists(f):
            rows.append(f"| {s} | missing | | | | | |")
            ok_len = False
            continue
        d = common4.load_c0(f)
        accs = [100 * x for x in c0_acc(d)]
        faas.append(st.mean(accs))
        n = d["bound"][f"task_{T-1}_p1"]["full_dataset_len"]
        ok_len &= n == 100000
        rows.append(f"| {s} | {st.mean(accs):.2f} | {st.mean(accs[:-1]):.2f} | {c0_f1(d, 0.01):.2f} | "
                    f"{c0_f1(d, 0.05):.2f} | {n} | {c0_read(d):,} | {d['time']['total_time'] / 60:.0f} |")
    print("# Phase 4 gate G-R: cached CoP2L on Split Tiny ImageNet, 40 tasks\n")
    print("| Seed | FAA | Old-task acc | CoP2L F1 (delta 0.01) | CoP2L F1 (delta 0.05) | len(full_dataset) | Old-task bytes read by final bound | Minutes |")
    print("|---|---|---|---|---|---|---|---|")
    print("\n".join(rows))
    if len(faas) == len(common4.GATE_SEEDS):
        m = st.mean(faas)
        ok = abs(m - common4.PUBLISHED_FAA) <= TOL and ok_len
        print(f"\nMean FAA {m:.2f} vs published {common4.PUBLISHED_FAA} (tolerance {TOL}); "
              f"len(full_dataset) == 100000 in every seed: {ok_len}.")
        print(f"\n**Gate G-R: {'PASS' if ok else 'FAIL'}**")
    else:
        print("\n**Gate G-R: INCOMPLETE** (a seed is missing)")


def spot() -> None:
    f_u = os.path.join(RES, "spot", "cop2l_dino_vit_60.json")
    f_c = path("C0", "dino", "dev", 60)
    print("# Uncached spot check, seed 60 (reported, not gating)\n")
    if not (os.path.exists(f_u) and os.path.exists(f_c)):
        print("missing:", [f for f in (f_u, f_c) if not os.path.exists(f)])
        return
    u, c = common4.load_c0(f_u), common4.load_c0(f_c)
    if f"task_{T-1}_p1" not in u["bound"]:
        print("uncached run incomplete")
        return
    fu, fc = 100 * st.mean(c0_acc(u)), 100 * st.mean(c0_acc(c))
    print("| | FAA | CoP2L F1 (delta 0.05) | Minutes |\n|---|---|---|---|")
    print(f"| uncached (authors' script) | {fu:.2f} | {c0_f1(u, 0.05):.2f} | {u['time']['total_time'] / 60:.0f} |")
    print(f"| cached (P2) | {fc:.2f} | {c0_f1(c, 0.05):.2f} | {c['time']['total_time'] / 60:.0f} |")
    print(f"\nFAA difference (cached - uncached) {fc - fu:+.2f}"
          f"{'  (more than 2.0: the paper says so)' if abs(fc - fu) > 2.0 else ''}")


def dev(control: bool) -> None:
    seeds = common4.DEV_SEEDS
    out = {}
    print("# Phase 4 dev summary (seeds 60-64, dev val split; C0 as published)\n")
    for enc in (["dino", "places365"] if control else ["dino"]):
        rows, diffs = [], []
        for s in seeds:
            c0 = common4.load_c0(path("C0", enc, "dev", s))
            c1 = json.load(open(path("C1", enc, "dev", s)))
            f0, f001, f1 = c0_f1(c0, 0.05), c0_f1(c0, 0.01), c1["floors"]["F1"]
            diffs.append(f1 - f0)
            rows.append(f"| {s} | {f1:.2f} | {f0:.2f} | {f001:.2f} | {f1 - f0:+.2f} | {c1['faa_heldout']:.2f} | "
                        f"{100 * st.mean(c0_acc(c0)):.2f} | {c0_read(c0):,} | {c1['plan']['mem_size']} | {c1['wall_seconds'] / 60:.0f} |")
        md, sd = float(np.mean(diffs)), float(np.std(diffs, ddof=1))
        claimed, t = md > K1_CLAIM_ABOVE, rule(diffs)
        key = "1" if enc == "dino" else "1p"
        out[f"K{key}_claimed"], out[f"t{key}"] = claimed, t
        print(f"## C1 vs C0, encoder {enc}, {common4.BUDGET_C:,} B\n")
        print("| Seed | F1 C1 (ours) | F1 C0 (delta 0.05) | F1 C0 (delta 0.01) | Diff | FAA C1 (val) | FAA C0 (test) | C0 old-task bytes read | C1 buffer images | C1 minutes |")
        print("|---|---|---|---|---|---|---|---|---|---|")
        print("\n".join(rows))
        print(f"\nMean diff {md:+.2f}, sd {sd:.2f}. K{key} {'CLAIMED' if claimed else 'NOT CLAIMED (reported only)'}; "
              f"rule threshold t{key} = {t:.0f}.\n")
    print("## E0 / E1 (our pipeline on DINO ViT-S/8)\n")
    print("| Budget | F1 E1 mean | sd | t4 | FAA E1 (val) | FAA E0 (val) |\n|---|---|---|---|---|---|")
    t4 = {}
    for B in common4.BUDGET_E:
        f1, fe1, fe0 = [], [], []
        for s in seeds:
            d1 = json.load(open(os.path.join(RES, "trackB_dev", f"tiny_dino_vits8_er_ace_int4_B{B}_sh25_code_s{s}.json")))
            d0 = json.load(open(os.path.join(RES, "trackB_dev", f"tiny_dino_vits8_er_ace_int4_B{B}_sh0_code_s{s}.json")))
            f1.append(d1["floors"]["F1"])
            fe1.append(d1["faa_heldout"])
            fe0.append(d0["faa_heldout"])
        t4[str(B)] = rule(f1)
        print(f"| {B:,} | {np.mean(f1):.2f} | {np.std(f1, ddof=1):.2f} | {t4[str(B)]:.0f} | {np.mean(fe1):.2f} | {np.mean(fe0):.2f} |")
    out["t4"] = t4
    out["control"] = control
    print("\n## Proposed thresholds (by the rule)\n\n```json")
    print(json.dumps(out))
    print("```")


def locked_thresholds() -> dict:
    if not common4.prereg_locked():
        raise SystemExit("PREREG_PHASE4.md is not LOCKED")
    m = re.search(r"```json\n(.*?)\n```", open(common4.PREREG).read(), re.S)
    return json.loads(m.group(1))


def confirmatory() -> None:
    th = locked_thresholds()
    seeds = common4.CONF_SEEDS
    rows = []

    def cert(enc, key):
        c0 = {s: common4.load_c0(path("C0", enc, "confirmatory", s)) for s in seeds}
        c1 = {s: json.load(open(path("C1", enc, "confirmatory", s))) for s in seeds}
        f1_c1 = [c1[s]["floors"]["F1"] for s in seeds]
        f1_c0 = [c0_f1(c0[s], 0.05) for s in seeds]
        diff = float(np.mean(f1_c1) - np.mean(f1_c0))
        txt = f"F1 {np.mean(f1_c1):.2f} (C1, ours) - {np.mean(f1_c0):.2f} (C0, delta 0.05) = {diff:+.2f}"
        if th[f"K{key}_claimed"]:
            rows.append((f"K{key}", f"certificate ({enc})", txt, f">= {th['t' + key]:.1f}", diff >= th["t" + key]))
        else:
            rows.append((f"K{key}", f"certificate ({enc}, reported only)", txt, "not claimed", None))
        nv = sum(violating(c1[s]["floors"]["floors"][T - 1], c1[s]["acc_test"][T - 1]) for s in seeds)
        rows.append((f"K3{'p' if enc != 'dino' else ''}", f"validity C1 ({enc})",
                     f"{nv} of 20 runs with a final old-task floor above test accuracy", f"<= {MAX_VIOLATING}", nv <= MAX_VIOLATING))
        return c0, c1

    c0, c1 = cert("dino", "1")
    read = [c0_read(c0[s]) for s in seeds]
    rows.insert(0, ("F", "memory", f"old-task training bytes read by C0's final bound: min {min(read):,}, mean "
                    f"{st.mean(read):,.0f} (declared buffer {common4.BUDGET_C:,})", f">= {F_MIN_BYTES:,} in every run",
                    min(read) >= F_MIN_BYTES))
    faa_c0 = [100 * st.mean(c0_acc(c0[s])) for s in seeds]
    faa_c1 = [c1[s]["faa_test"] for s in seeds]
    price = float(np.mean(faa_c0) - np.mean(faa_c1))
    rows.append(("K2", "price", f"FAA {np.mean(faa_c0):.2f} (C0) - {np.mean(faa_c1):.2f} (C1) = {price:+.2f}",
                 f"<= {PRICE_MAX}", price <= PRICE_MAX))
    for B in common4.BUDGET_E:
        runs = [json.load(open(os.path.join(RES, "trackB_confirmatory", f"tiny_dino_vits8_er_ace_int4_B{B}_sh25_code_s{s}.json"))) for s in seeds]
        nv = sum(violating(r["floors"]["floors"][T - 1], r["acc_test"][T - 1]) for r in runs)
        rows.append(("K3", f"validity E1 at {B:,}", f"{nv} of 20 runs with a final old-task floor above test accuracy",
                     f"<= {MAX_VIOLATING}", nv <= MAX_VIOLATING))
        m = float(np.mean([r["floors"]["F1"] for r in runs]))
        t4 = th["t4"][str(B)]
        rows.append(("K4", f"floor E1 at {B:,}", f"F1 {m:.2f}", f">= {t4:.1f}", m >= t4))
    if th.get("control"):
        cert("places365", "1p")

    print("# Phase 4 confirmatory result (seeds 600-619, each run once)\n")
    print("| ID | Part | Value | Rule | Verdict |\n|---|---|---|---|---|")
    for r in rows:
        v = "reported" if r[4] is None else ("PASS" if r[4] else "FAIL")
        print(f"| {r[0]} | {r[1]} | {r[2]} | {r[3]} | {v} |")
    print("\n## Reported, not claimed\n")
    print(f"- C0 F1 at the published delta 0.01: {np.mean([c0_f1(c0[s], 0.01) for s in seeds]):.2f}")
    nv0 = sum(violating(c0_floors(c0[s], 0.05), c0_acc(c0[s])) for s in seeds)
    print(f"- C0 runs with a final old-task floor (1 - bound, delta 0.05) above test accuracy: {nv0} of 20")
    print(f"- FAA C0 / C1 (test): {np.mean(faa_c0):.2f} / {np.mean(faa_c1):.2f}; published CoP2L {common4.PUBLISHED_FAA}")
    print(f"- Wall time per run, minutes: C0 {np.mean([c0[s]['time']['total_time'] for s in seeds]) / 60:.0f}, "
          f"C1 {np.mean([c1[s]['wall_seconds'] for s in seeds]) / 60:.0f}")


def main() -> None:
    global KL
    ap = argparse.ArgumentParser()
    ap.add_argument("what", choices=["gate", "spot", "dev", "confirmatory"])
    ap.add_argument("--code", required=True)
    ap.add_argument("--control", action="store_true", help="dev: include the Places365 control")
    a = ap.parse_args()
    sys.path.insert(0, os.path.abspath(a.code))
    from bound.bound_kl import kl_bound_for_update as kl  # the authors' function, unchanged

    KL = kl
    {"gate": gate, "spot": spot, "dev": lambda: dev(a.control), "confirmatory": confirmatory}[a.what]()


if __name__ == "__main__":
    main()
