"""Phase 0 scoring (continual/PREREG_PHASE0.md, sections 5 and 6). Reads the result files of
run_phase0.py and prints Markdown; --json also writes every number.

  python continual/summarize_phase0.py --json continual/results/phase0/summary.json \
      > continual/results/phase0/SUMMARY.md

It gives no verdict (and says why) if any of the 120 runs is missing, ended in an error or a
disjointness violation, is a smoke run, carries another code hash or another preregistration
hash than the lock file's, was over a budget, or reports a nonzero image-level count.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import bounds_round4 as B  # noqa: E402
from arms_round4 import unpack_outcomes  # noqa: E402
from gate import clopper_pearson_lb  # noqa: E402

SEEDS = list(range(200, 220))
BENCHMARKS = {"split": ("Split-MNIST", 5), "permuted": ("Permuted-MNIST", 10)}
ARMS = {"variant": "variant_b1_a600_r99_charged", "baseline": "baseline_a", "control": "control_b1_r99_int"}
BASELINE_A = {"split": 200, "permuted": 100}
MARGIN = 3.0  # points
MAX_BAD_RUNS = 3  # of 20
DELTA = 0.05
NESTED = (100, 200, 600)  # prefixes of the variant's stored audit order
K_DESIGNS = 6  # round-4 design attempts (round-4 LOG.md); selection-adjusted floors use DELTA / (N * K)
K_EXTRA = (100,)  # reported for robustness only
ROUND4_MARGIN = {"split": 7.40, "permuted": 10.70}  # be03496, SUMMARY_HELDOUT.md, for comparison only
ZERO_FACTS = ("eligible_holdout_images_in_training_any_task", "eligible_holdout_images_in_a_data_py_pool",
              "audit_examples_whose_image_was_trained_in_another_task", "audit_images_trained_in_any_task")
LOCK = os.path.join(HERE, "PREREG_PHASE0.md")


def pts(x):
    return f"{100 * x:.2f}"


def load(root, arm, b):
    recs, problems = [], []
    for s in SEEDS:
        f = os.path.join(root, ARMS[arm], b, f"s{s}.json")
        if not os.path.exists(f):
            problems.append(f"missing {arm}/{b}/s{s}")
            continue
        recs.append(json.load(open(f)))
    return recs, problems


def check(rec, code_sha, prereg_sha):
    p = []
    tag = f"{rec.get('arm')}/{rec.get('benchmark')}/s{rec.get('seed')}"
    for k in ("error", "disjointness_violation"):
        if k in rec:
            p.append(f"{tag}: {k}")
    if rec.get("smoke"):
        p.append(f"{tag}: smoke run")
    if rec.get("code_sha256") != code_sha:
        p.append(f"{tag}: code hash differs")
    if rec.get("prereg_sha256") != prereg_sha:
        p.append(f"{tag}: preregistration hash differs from the lock file's")
    if rec.get("over_budget"):
        p.append(f"{tag}: over budget")
    for k in ZERO_FACTS:
        if rec.get("image_facts", {}).get(k, 0) != 0:
            p.append(f"{tag}: {k} = {rec['image_facts'][k]}")
    return p


def final_counts(rec, arm, b):
    """task -> (correct, n, outcomes or None) for the final system, every task."""
    T = len(rec["R"])
    if arm == "variant":
        last = rec["arm_extra"]["audit_outcomes"][-1]
        if last["after_task"] != T - 1:
            raise ValueError("last audit entry is not the final system's")
        return {int(j): unpack_outcomes(h, last["n"]) for j, h in last["outcomes"].items()}
    last = rec["arm_extra"]["audit_counts"][-1]
    if last["after_task"] != T - 1:
        raise ValueError("last audit entry is not the final system's")
    return {int(j): int(k) for j, k in last["correct"].items()}


def floor_of(x, n, delta):
    """x: outcomes array (variant) or a count (baseline)."""
    k = int(np.asarray(x).sum()) if not isinstance(x, int) else x
    return clopper_pearson_lb(k, n, delta)


def score(rec, arm, b, n_use=None, k_designs=1):
    T = len(rec["R"])
    N = B.n_floors(T)
    d = DELTA / (N * k_designs)
    fin = final_counts(rec, arm, b)
    old = range(T - 1)
    if arm == "variant":
        n = n_use or len(fin[0])
        floors = [floor_of(fin[j][:n], n, d) for j in old]
        audit_old = float(np.mean([fin[j][:n].mean() for j in old]))
    else:
        n = BASELINE_A[b]
        floors = [floor_of(fin[j], n, d) for j in old]
        audit_old = float(np.mean([fin[j] / n for j in old]))
    test = [rec["R"][-1][j] for j in old]
    ver = rec["arm_extra"]["verify_acc"][-1]
    if ver["after_task"] != T - 1:
        raise ValueError("last verification entry is not the final system's")
    verify = [ver["acc"][str(j)] for j in old]
    return {
        "F1": float(np.mean(floors)), "floors": floors, "test_old": float(np.mean(test)),
        "verify_old": float(np.mean(verify)), "audit_old": audit_old,
        "floors_above_test": int(sum(f > t for f, t in zip(floors, test))),
        "floors_above_verify": int(sum(f > v for f, v in zip(floors, verify))),
        "max_floor_minus_verify": float(max(f - v for f, v in zip(floors, verify))),
    }


def all_time_floors_above_verify(rec, arm, b):
    """Across all N floors of the run (every task, every time point): how many exceed the
    verification accuracy of the same system at the same time point."""
    T = len(rec["R"])
    d = DELTA / B.n_floors(T)
    ver = {e["after_task"]: e["acc"] for e in rec["arm_extra"]["verify_acc"]}
    bad = 0
    if arm == "variant":
        for e in rec["arm_extra"]["audit_outcomes"]:
            for j, h in e["outcomes"].items():
                o = unpack_outcomes(h, e["n"])
                bad += clopper_pearson_lb(int(o.sum()), len(o), d) > ver[e["after_task"]][j]
    else:
        n = BASELINE_A[b]
        for e in rec["arm_extra"]["audit_counts"]:
            for j, k in e["correct"].items():
                bad += clopper_pearson_lb(int(k), n, d) > ver[e["after_task"]][j]
    return int(bad)


def mean_se(xs):
    xs = np.asarray(xs, dtype=float)
    return float(xs.mean()), float(xs.std(ddof=1) / np.sqrt(len(xs)))


def lock_hash():
    return hashlib.sha256(open(LOCK, "rb").read()).hexdigest() if os.path.exists(LOCK) else None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.join(HERE, "results", "phase0"))
    ap.add_argument("--json", default=None)
    args = ap.parse_args()
    import run_phase0

    code_sha, prereg_sha = run_phase0.code_sha256(), lock_hash()
    problems, out = [], {"code_sha256": code_sha, "prereg_sha256": prereg_sha, "benchmarks": {}}
    recs = {}
    for b in BENCHMARKS:
        for arm in ARMS:
            rs, p = load(args.root, arm, b)
            problems += p
            for r in rs:
                problems += check(r, code_sha, prereg_sha)
            recs[(arm, b)] = rs
    out["problems"] = problems
    L = []
    L.append("# Phase 0 confirmatory result (image-level audit split, seeds 200 to 219)\n")
    L.append(f"Code hash `{code_sha}`. Lock file hash `{prereg_sha}`.\n")
    if problems:
        L.append("## NO VERDICT\n")
        L += [f"- {p}" for p in problems[:50]]
        print("\n".join(L))
        if args.json:
            json.dump(out, open(args.json, "w"), indent=1)
        return

    verdict = True
    for b, (bname, T) in BENCHMARKS.items():
        V, A, C = recs[("variant", b)], recs[("baseline", b)], recs[("control", b)]
        sv = [score(r, "variant", b) for r in V]
        sa = [score(r, "baseline", b) for r in A]
        diff = [x["F1"] - y["F1"] for x, y in zip(sv, sa)]
        margin = 100 * (np.mean([x["F1"] for x in sv]) - np.mean([y["F1"] for y in sa]))
        bad_test = sum(x["floors_above_test"] > 0 for x in sv)
        bad_ver = sum(x["floors_above_verify"] > 0 for x in sv)
        met = bool(margin >= MARGIN and bad_test <= MAX_BAD_RUNS)
        verdict &= met
        res = {
            "F1_variant": float(np.mean([x["F1"] for x in sv])), "F1_baseline": float(np.mean([y["F1"] for y in sa])),
            "margin_points": float(margin), "margin_se_points": 100 * mean_se(diff)[1],
            "per_seed_margin_points": [100 * d for d in diff],
            "runs_floor_above_test": bad_test, "rule_met": met,
            "baseline_runs_floor_above_test": sum(y["floors_above_test"] > 0 for y in sa),
            "runs_final_floor_above_verify": bad_ver,
            "baseline_runs_final_floor_above_verify": sum(y["floors_above_verify"] > 0 for y in sa),
            "runs_any_floor_above_verify_all_times": sum(all_time_floors_above_verify(r, "variant", b) > 0 for r in V),
            "baseline_runs_any_floor_above_verify_all_times":
                sum(all_time_floors_above_verify(r, "baseline", b) > 0 for r in A),
            "max_final_floor_minus_verify_points": 100 * max(x["max_floor_minus_verify"] for x in sv),
            "variant_test_old": float(np.mean([x["test_old"] for x in sv])),
            "variant_verify_old": float(np.mean([x["verify_old"] for x in sv])),
            "variant_audit_old": float(np.mean([x["audit_old"] for x in sv])),
            "baseline_test_old": float(np.mean([y["test_old"] for y in sa])),
        }
        # nested audit sizes, the variant's own recorded outcomes, same model
        res["nested"] = {}
        for n in NESTED:
            s = [score(r, "variant", b, n_use=n) for r in V]
            res["nested"][n] = {
                "F1": float(np.mean([x["F1"] for x in s])),
                "margin_vs_baseline_points": 100 * (np.mean([x["F1"] for x in s]) - res["F1_baseline"]),
                "runs_floor_above_test": sum(x["floors_above_test"] > 0 for x in s),
                "runs_final_floor_above_verify": sum(x["floors_above_verify"] > 0 for x in s),
            }
        # selection-adjusted floors
        res["selection_adjusted"] = {}
        for k in (K_DESIGNS,) + K_EXTRA:
            s1 = [score(r, "variant", b, k_designs=k) for r in V]
            s2 = [score(r, "baseline", b, k_designs=k) for r in A]
            m = 100 * (np.mean([x["F1"] for x in s1]) - np.mean([y["F1"] for y in s2]))
            res["selection_adjusted"][k] = {
                "F1_variant": float(np.mean([x["F1"] for x in s1])), "F1_baseline": float(np.mean([y["F1"] for y in s2])),
                "margin_points": float(m), "margin_at_least_3": bool(m >= MARGIN),
                "runs_floor_above_test": sum(x["floors_above_test"] > 0 for x in s1),
            }
        # matched-inference control
        T_ = len(C[0]["R"])
        c_all = [r["acc"] for r in C]
        c_old = [float(np.mean(r["R"][-1][: T_ - 1])) for r in C]
        c_float = [r["acc_float"] for r in C]
        v_all = [r["acc"] for r in V]
        v_old = [float(np.mean(r["R"][-1][: T_ - 1])) for r in V]
        res["control"] = {
            "control_int_all": float(np.mean(c_all)), "control_int_old": float(np.mean(c_old)),
            "control_float_all": float(np.mean(c_float)),
            "variant_int_all": float(np.mean(v_all)), "variant_int_old": float(np.mean(v_old)),
            "variant_float_all": float(np.mean([r["acc_float"] for r in V])),
            "cost_all_points": 100 * (np.mean(c_all) - np.mean(v_all)),
            "cost_all_se_points": 100 * mean_se(np.array(c_all) - np.array(v_all))[1],
            "cost_old_points": 100 * (np.mean(c_old) - np.mean(v_old)),
            "cost_old_se_points": 100 * mean_se(np.array(c_old) - np.array(v_old))[1],
        }
        res["round4_margin_points"] = ROUND4_MARGIN[b]
        out["benchmarks"][b] = res

        L.append(f"## {bname}\n")
        L.append("| | F1 | test acc, old tasks | verification acc, old tasks | audit acc, old tasks |")
        L.append("|---|---|---|---|---|")
        L.append(f"| frozen variant (600 audit/task) | {pts(res['F1_variant'])} | {pts(res['variant_test_old'])} | "
                 f"{pts(res['variant_verify_old'])} | {pts(res['variant_audit_old'])} |")
        L.append(f"| baseline (a) ({BASELINE_A[b]} audit/task) | {pts(res['F1_baseline'])} | {pts(res['baseline_test_old'])} | | |\n")
        L.append(f"- **Margin: {res['margin_points']:+.2f} points** (standard error {res['margin_se_points']:.2f}); "
                 f"round 4 held-out: {ROUND4_MARGIN[b]:+.2f}.")
        L.append(f"- Validity check (test file): {bad_test} of 20 runs with a final old-task floor above test accuracy "
                 f"(more than {MAX_BAD_RUNS} fails). Baseline (a): {res['baseline_runs_floor_above_test']} of 20.")
        L.append(f"- **Rule (margin >= 3.0 and validity): {'MET' if met else 'NOT MET'}.**")
        L.append(f"- Audit-distribution check (verification images, never trained, never audited for that task): "
                 f"{bad_ver} of 20 runs with a final old-task floor above verification accuracy; "
                 f"{res['runs_any_floor_above_verify_all_times']} of 20 with any of the run's {B.n_floors(T)} floors "
                 f"above it at its time point. Largest final floor minus verification accuracy: "
                 f"{res['max_final_floor_minus_verify_points']:+.2f} points. Baseline (a): "
                 f"{res['baseline_runs_final_floor_above_verify']} and "
                 f"{res['baseline_runs_any_floor_above_verify_all_times']} of 20.\n")
        L.append("Nested audit sizes (the variant's own outcomes, first n of its stored order, same models):\n")
        L.append("| n per task | F1 | margin vs baseline (a) | runs with floor > test | runs with floor > verification |")
        L.append("|---|---|---|---|---|")
        for n, x in res["nested"].items():
            L.append(f"| {n} | {pts(x['F1'])} | {x['margin_vs_baseline_points']:+.2f} | {x['runs_floor_above_test']} | "
                     f"{x['runs_final_floor_above_verify']} |")
        L.append("\nSelection-adjusted floors (each floor at 0.05 / (N K), both arms):\n")
        L.append("| K | F1 variant | F1 baseline (a) | margin | >= 3.0 | runs with floor > test |")
        L.append("|---|---|---|---|---|---|")
        for k, x in res["selection_adjusted"].items():
            L.append(f"| {k} | {pts(x['F1_variant'])} | {pts(x['F1_baseline'])} | {x['margin_points']:+.2f} | "
                     f"{'yes' if x['margin_at_least_3'] else 'no'} | {x['runs_floor_above_test']} |")
        c = res["control"]
        L.append("\nMatched-inference control (same 1-bit rows, all memory in replay, 12-bit integer inference):\n")
        L.append(f"- Accuracy, all tasks: control {pts(c['control_int_all'])}, variant {pts(c['variant_int_all'])}; "
                 f"cost of certification {c['cost_all_points']:+.2f} points (standard error {c['cost_all_se_points']:.2f}).")
        L.append(f"- Old tasks: control {pts(c['control_int_old'])}, variant {pts(c['variant_int_old'])}; "
                 f"cost {c['cost_old_points']:+.2f} (standard error {c['cost_old_se_points']:.2f}).")
        L.append(f"- Float forward pass, diagnostic: control {pts(c['control_float_all'])}, variant {pts(c['variant_float_all'])}.\n")

    out["claim_holds"] = bool(verdict)
    L.insert(2, f"## Verdict: claim 1 {'HOLDS' if verdict else 'DOES NOT HOLD'} under the image-level split "
                f"(both MNIST benchmarks, margin >= 3.0 and validity check)\n")
    print("\n".join(L))
    if args.json:
        json.dump(out, open(args.json, "w"), indent=1, default=float)


if __name__ == "__main__":
    main()
