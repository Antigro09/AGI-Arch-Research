"""Score round 4 (results/round4/DECLARATION.md) from committed result files only.

Two claims, never mixed:
  F1  claim 1: mean over old tasks of the per-task floor of the final system; all
      T(T+1)/2 floors of a run share the 5% evenly.
  F2  claim 2: one 95% bound on the mean old-task accuracy of the final system.

An attempt is (a run configuration, a bound for claim 1, a bound for claim 2). Attempts are
listed in ATTEMPTS below, in order, and never removed. Baselines:
  (a) the round-3 arm at total memory 2000, best audit size per benchmark and per claim,
      recomputed from results/round3/.
  (b) `lid`, best of its six declared configurations per benchmark and per claim.

Addendum 1 to the declaration (results/round4/DECLARATION_ADDENDUM_1.md) adds: attempt 6
(the variant with ids, outcome log and counts charged), the uncertified control, Split
CIFAR-10, and the status of baseline (b) after its reproduction check. The two MNIST
benchmarks stay the declared ones; CIFAR is reported next to them.

Usage (from the repo root):
  python continual/summarize_round4.py [--json out.json] > SUMMARY.md
"""
from __future__ import annotations

import argparse
import glob
import hashlib
import json
import os
import statistics as st
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import bounds_round4 as B  # noqa: E402
from arms_round4 import unpack_outcomes  # noqa: E402

SEEDS = [0, 1, 2, 3, 4]
BENCHMARKS = {"split": ("Split-MNIST", 5), "permuted": ("Permuted-MNIST", 10)}
EXTRA_BENCHMARKS = {"split_cifar10": ("Split CIFAR-10", 5)}  # addendum 1, section C
ALL_BENCHMARKS = {**BENCHMARKS, **EXTRA_BENCHMARKS}
MARGIN = 3.0  # points, both rules
DECLARED_A = {  # declaration, section 6: (claim, benchmark) -> (value in points, audit size)
    (1, "split"): (81.34, 200), (1, "permuted"): (80.79, 100),
    (2, "split"): (87.54, 50), (2, "permuted"): (91.23, 50),
}
LID_CONFIGS = [f"m{m}_acc{a}" for m in (0, 2000) for a in (65, 80, 90)]  # the six declared ones
LID_EXTRA = ["m0_acc65_literal200"]  # the paper's literal 200 iterations; reported, labelled

# Attempts, in order. "run" names a directory under results/round4/runs/.
ATTEMPTS = [
    {"id": 1, "name": "hierarchical per-task floors; Chernoff-Hoeffding on the pooled average",
     "run": "u8_a100_r785", "bound1": "hier", "bound2": "kl"},
    {"id": 2, "name": "empirical Bernstein, per task and on the per-index average",
     "run": "u8_a100_r785", "bound1": "bernstein", "bound2": "bernstein"},
    {"id": 3, "name": "betting bound, per task and on the per-index average",
     "run": "u8_a100_r785", "bound1": "betting", "bound2": "betting"},
    {"id": 4, "name": "1-bit audit storage, 600 audit examples per task",
     "run": "b1_a600_r785", "bound1": "cp", "bound2": "pooled_cp"},
    {"id": 5, "name": "1-bit audit storage and 1-bit replay rows (99 bytes each), 600 audit examples per task",
     "run": "b1_a600_r99", "bound1": "cp", "bound2": "pooled_cp"},
    {"id": 6, "name": "attempt 5 with example ids, the outcome log and the counts charged to the budget (addendum 1)",
     "run": "b1_a600_r99_charged", "bound1": "cp", "bound2": "pooled_cp"},
]
# Addendum 1. The variant's run directory per benchmark (the same recipe; a 1-bit CIFAR
# example is 385 bytes), the control's, and baseline (a) on CIFAR (the round-3 recipe on raw
# inputs at three audit sizes, best per claim).
VARIANT_RUN = {"split": "b1_a600_r99_charged", "permuted": "b1_a600_r99_charged", "split_cifar10": "b1_a600_r385_charged"}
CONTROL_RUN = {"split": "b1_r99", "permuted": "b1_r99", "split_cifar10": "b1_r385"}
CIFAR_A_SIZES = (50, 100, 200)
CIFAR_A_RUN = "u8_a{a}_r3073"
# Result of the reproduction check of baseline (b) (addendum 1, section D;
# results/round4/lid_reproduction/NOTES.md). None: the check has not finished. False: not
# reproduced, so no claim of beating it is made and the rules are stated against (a) only.
BASELINE_B_REPRODUCED = False
REPRODUCTION = {"id": "repro", "name": "round-3 arm rerun by the round-4 runner", "run": "u8_a100_r785",
                "bound1": "cp", "bound2": "pooled_cp"}


def pts(x: float) -> str:
    return f"{100 * x:.2f}"


# --- one run -------------------------------------------------------------------------------
def final_outcomes(rec) -> dict:
    T = len(rec["R"])
    last = rec["arm_extra"]["audit_outcomes"][-1]
    if last["after_task"] != T - 1 or sorted(int(j) for j in last["outcomes"]) != list(range(T)):
        raise ValueError("the last audit entry is not the final system's audit of every task")
    return {int(j): unpack_outcomes(h, last["n"]) for j, h in last["outcomes"].items()}


def score_run(rec, bound1: str, bound2: str) -> dict:
    """F1, F2 and what they are compared with, for one result file of a round-4 run."""
    T = len(rec["R"])
    old = list(range(T - 1))
    oc = final_outcomes(rec)
    per_task = [oc[j] for j in old]
    if bound1 == "hier":
        floors = B.hierarchical_floors(per_task, T)
    else:
        floors = [B.task_floor(o, T, bound1) for o in per_task]
    f2 = B.AVG_BOUNDS[bound2](per_task)
    test = [rec["R"][-1][j] for j in old]
    return {
        "F1": float(np.mean(floors)),
        "F2": float(f2),
        "floors": floors,
        "test_old": float(np.mean(test)),
        "audit_old": float(np.mean([o.mean() for o in per_task])),
        "acc": rec["acc"],
        "wall": rec["wall_seconds"],
        "floors_above_test": int(sum(f > t for f, t in zip(floors, test))),
        "f2_above_test": bool(f2 > np.mean(test)),
    }


def load_dir(path: str, seeds=SEEDS):
    recs = []
    for s in seeds:
        f = os.path.join(path, f"s{s}.json")
        if not os.path.exists(f):
            return None
        recs.append(json.load(open(f)))
    return recs


def paired(xs, ys) -> dict:
    """x minus y, seed by seed: the differences, their mean and the standard error of the mean."""
    d = [float(x - y) for x, y in zip(xs, ys)]
    se = float(np.std(d, ddof=1) / np.sqrt(len(d))) if len(d) > 1 else float("nan")
    return {"per_seed": d, "mean": float(np.mean(d)), "se": se}


def agg(rows: list[dict]) -> dict:
    out = {k: float(np.mean([r[k] for r in rows])) for k in ("F1", "F2", "test_old", "acc", "wall")}
    out["F1_range"] = [min(r["F1"] for r in rows), max(r["F1"] for r in rows)]
    out["F2_range"] = [min(r["F2"] for r in rows), max(r["F2"] for r in rows)]
    out["runs_with_floor_above_test"] = int(sum(r["floors_above_test"] > 0 for r in rows))
    out["runs_with_f2_above_test"] = int(sum(r["f2_above_test"] for r in rows))
    return out


# --- baseline (a): round-3 files -------------------------------------------------------------
def score_r3(r, a: int) -> dict:
    """One result of the unchanged round-3 arm (its own file format), for both claims."""
    T = len(r["R"])
    fin = r["floors"][-1]["tasks"]
    old = [str(j) for j in range(T - 1)]
    f2 = B.count_avg_floor([fin[j]["correct"] for j in old], [a] * (T - 1))
    test_old = st.mean(fin[j]["test_acc"] for j in old)
    return {
        "F1": st.mean(fin[j]["floor"] for j in old),
        "F2": f2,
        "test_old": test_old,
        "acc": r["acc"], "wall": r["wall_seconds"],
        "floors_above_test": sum(fin[j]["floor"] > fin[j]["test_acc"] for j in old),
        "f2_above_test": bool(f2 > test_old),
    }


def baseline_a(root3: str) -> dict:
    """Per benchmark: every audit size at total memory 2000, scored for both claims with
    round 3's bounds (Clopper-Pearson per task; pooled Clopper-Pearson, reading E)."""
    out = {}
    for b in BENCHMARKS:
        cells = {}
        for a in (10, 25, 50, 100, 200, 500):
            files = [os.path.join(root3, b, f"a{a}_M2000_s{s}.json") for s in SEEDS]
            if not all(os.path.exists(f) for f in files):
                continue
            rows = [score_r3(json.load(open(f)), a) for f in files]
            cells[a] = agg(rows)
            cells[a]["per_seed"] = {"F1": [r["F1"] for r in rows], "F2": [r["F2"] for r in rows]}
        best1 = max(cells, key=lambda a: cells[a]["F1"])
        best2 = max(cells, key=lambda a: cells[a]["F2"])
        out[b] = {"cells": cells, "best": {1: best1, 2: best2},
                  "F1": cells[best1]["F1"], "F2": cells[best2]["F2"]}
    return out


# --- addendum 1 ------------------------------------------------------------------------------------
def run_rows(root4: str, run: str, b: str, bound1: str = "cp", bound2: str = "pooled_cp", seeds=SEEDS):
    """(scored rows, records) of one round-4 run directory on one benchmark; (None, None) if a
    seed is missing or failed."""
    recs = load_dir(os.path.join(root4, "runs", run, b), seeds)
    if recs is None or any("error" in r or "disjointness_violation" in r for r in recs):
        return None, None
    return [score_run(r, bound1, bound2) for r in recs], recs


def run_facts(rows, recs) -> dict:
    """Means of a round-4 run, with what it stores and the per-seed values the reports pair up."""
    ex = recs[0]["arm_extra"]
    out = agg(rows)
    out.update(
        audit_per_task=ex["audit_per_task"], replay_slots=ex["replay_capacity"], bytes=ex["bytes"],
        per_seed={k: [r[k] for r in rows] for k in ("F1", "F2", "test_old", "acc", "wall")},
        acc_float=float(np.mean([r["acc_float"] for r in recs])),
        over_budget=int(sum(r["over_budget"] for r in recs)),
        training_rows_checked=int(sum(r["arm_extra"]["disjointness"]["training_rows_checked"] for r in recs)),
        buffer_rows_checked=int(sum(r["arm_extra"]["disjointness"]["buffer_rows_checked"] for r in recs)),
        audit_images_trained_elsewhere=int(sum(r["audit_examples_whose_image_was_trained_in_another_task"] for r in recs)),
        audit_examples=int(sum(r["arm_extra"]["audit_examples_total"] for r in recs)),
        code_sha256=sorted({r["code_sha256"] for r in recs}),
        audit_examples_per_run=ex["audit_examples_total"],
        git_rev=sorted({r["git_rev"] for r in recs}),
        environment=sorted({f"Python {r['python']}, torch {r['torch']}, {r['machine']}" for r in recs}),
        pixel_twins=int(sum(r["audit_examples_with_pixel_twin_in_own_training_data"] for r in recs)),
    )
    reduced = [r.get("audit_examples_with_reduced_input_twin_in_own_training_data") for r in recs]
    out["reduced_input_twins_per_run"] = None if reduced[0] is None else [min(reduced), max(reduced)]
    return out


def baseline_a_cifar(root4: str, seeds=SEEDS):
    """Baseline (a) on Split CIFAR-10: the round-3 recipe on raw inputs at the three declared
    audit sizes, best per claim. None unless all three sizes are complete."""
    cells = {}
    for a in CIFAR_A_SIZES:
        rows, recs = run_rows(root4, CIFAR_A_RUN.format(a=a), "split_cifar10", seeds=seeds)
        if rows is None:
            return None
        cells[a] = run_facts(rows, recs)
    best1 = max(cells, key=lambda a: cells[a]["F1"])
    best2 = max(cells, key=lambda a: cells[a]["F2"])
    return {"cells": cells, "best": {1: best1, 2: best2}, "F1": cells[best1]["F1"], "F2": cells[best2]["F2"]}


def control_facts(root4: str, b: str, seeds=SEEDS):
    recs = load_dir(os.path.join(root4, "control", CONTROL_RUN[b], b), seeds)
    if recs is None or any("error" in r for r in recs):
        return None
    T = len(recs[0]["R"])
    old = [float(np.mean(r["R"][-1][: T - 1])) for r in recs]
    return {
        "acc": float(np.mean([r["acc"] for r in recs])), "test_old": float(np.mean(old)),
        "wall": float(np.mean([r["wall_seconds"] for r in recs])),
        "replay_slots": recs[0]["arm_extra"]["replay_capacity"], "bytes": recs[0]["arm_extra"]["bytes"],
        "per_seed": {"acc": [r["acc"] for r in recs], "test_old": old},
        "over_budget": int(sum(r["over_budget"] for r in recs)),
        "code_sha256": sorted({r["code_sha256"] for r in recs}),
    }


def addendum_facts(root3: str, root4: str, A: dict) -> dict:
    """Everything addendum 1 reports, per benchmark, from the dev runs that exist."""
    out = {"baseline_b_reproduced": BASELINE_B_REPRODUCED, "benchmarks": {}}
    a_cifar = baseline_a_cifar(root4)
    for b in ALL_BENCHMARKS:
        res = {}
        rows, recs = run_rows(root4, VARIANT_RUN[b], b)
        if rows is not None:
            res["variant"] = run_facts(rows, recs)
        if b in BENCHMARKS:
            res["a"] = {c: {"audit_per_task": A[b]["best"][c], **A[b]["cells"][A[b]["best"][c]]} for c in (1, 2)}
        elif a_cifar is not None:
            res["a"] = {c: {"audit_per_task": a_cifar["best"][c], **a_cifar["cells"][a_cifar["best"][c]]} for c in (1, 2)}
            res["a_cells"] = a_cifar["cells"]
        control = control_facts(root4, b)
        if control is not None:
            res["control"] = control
        if "variant" in res and "a" in res:
            for claim, key in ((1, "F1"), (2, "F2")):
                d = paired(res["variant"]["per_seed"][key], res["a"][claim]["per_seed"][key])
                res[f"margin{claim}"] = {**d, "mean": 100 * d["mean"], "se": 100 * d["se"],
                                         "per_seed": [100 * x for x in d["per_seed"]],
                                         "met": bool(100 * (res["variant"][key] - res["a"][claim][key]) >= MARGIN)}
        if "variant" in res and "control" in res:
            for key in ("acc", "test_old"):
                d = paired(res["control"]["per_seed"][key], res["variant"]["per_seed"][key])
                res[f"cost_{key}"] = {"mean": 100 * d["mean"], "se": 100 * d["se"], "per_seed": [100 * x for x in d["per_seed"]]}
            res["integer_inference_cost"] = 100 * (res["variant"]["acc_float"] - res["variant"]["acc"])
        out["benchmarks"][b] = res
    return out


# --- baseline (b): lid -------------------------------------------------------------------------
def score_lid(rec) -> dict:
    T = len(rec["R"])
    ex = rec["arm_extra"]
    d_each = B.DELTA / ex["floors_declared"]
    certs = ex["certificates"]
    if ex["algorithm"] == 1:  # one certificate per task, valid for every later model
        per = {int(k): v for c in certs for k, v in c["tasks"].items()}
    else:  # the final box, on the stored held-out examples
        per = {int(k): v for k, v in certs[-1]["tasks"].items()}
    old = list(range(T - 1))
    ks, ns = [per[j]["certified"] for j in old], [per[j]["n"] for j in old]
    floors = [B.count_floor(k, n, d_each) for k, n in zip(ks, ns)]
    f2 = B.count_avg_floor(ks, ns)
    test = [rec["R"][-1][j] for j in old]
    return {
        "F1": float(np.mean(floors)), "F2": float(f2), "floors": floors,
        "test_old": float(np.mean(test)), "acc": rec["acc"], "wall": rec["wall_seconds"],
        "floors_above_test": int(sum(f > t for f, t in zip(floors, test))),
        "f2_above_test": bool(f2 > np.mean(test)),
        "units_over_budget": float(sum(rec["units_used_per_task"]) / sum(rec["budget_units_per_task"])),
        "memory_bytes": rec["memory_bytes"],
    }


def baseline_b(root4: str) -> dict:
    out = {}
    for b in BENCHMARKS:
        cfgs, failed = {}, []
        for name in LID_CONFIGS + LID_EXTRA:
            recs = load_dir(os.path.join(root4, "baseline_lid", name, b))
            if recs is None:
                continue
            if any("error" in r for r in recs):
                failed.append(name)
                continue
            rows = [score_lid(r) for r in recs]
            cfgs[name] = agg(rows)
            cfgs[name]["units_over_budget"] = float(np.mean([r["units_over_budget"] for r in rows]))
            cfgs[name]["memory_bytes"] = max(r["memory_bytes"] for r in rows)
        declared = [c for c in LID_CONFIGS if c in cfgs]
        entry = {"configs": cfgs, "complete": len(declared) == len(LID_CONFIGS), "failed": failed}
        if entry["complete"]:
            # Best of the six declared configurations. If the literal extra is higher still,
            # the higher value is used: that can only make the rules harder to meet.
            pool = [c for c in LID_CONFIGS + LID_EXTRA if c in cfgs]
            for claim, key in ((1, "F1"), (2, "F2")):
                best = max(pool, key=lambda c: cfgs[c][key])
                entry.setdefault("best", {})[claim] = best
                entry[key] = cfgs[best][key]
        out[b] = entry
    return out


# --- attempts ----------------------------------------------------------------------------------
def score_attempt(att: dict, root4: str) -> dict:
    out = {}
    for b in BENCHMARKS:
        recs = load_dir(os.path.join(root4, "runs", att["run"], b))
        if recs is None:
            continue
        bad = [r["seed"] for r in recs if "error" in r or "disjointness_violation" in r]
        if bad:
            out[b] = {"failed_seeds": bad}
            continue
        res = agg([score_run(r, att["bound1"], att["bound2"]) for r in recs])
        ex = recs[0]["arm_extra"]
        res.update(
            audit_per_task=ex["audit_per_task"], replay_slots=ex["replay_capacity"], bytes=ex["bytes"],
            over_budget=int(sum(r["over_budget"] for r in recs)),
            assertion_fired=0,
            training_rows_checked=int(sum(r["arm_extra"]["disjointness"]["training_rows_checked"] for r in recs)),
            audit_images_trained_elsewhere=int(sum(r["audit_examples_whose_image_was_trained_in_another_task"] for r in recs)),
            audit_examples=int(sum(r["arm_extra"]["audit_examples_total"] for r in recs)),
        )
        out[b] = res
    return out


def rule(scores: dict, base_a: dict, base_b: dict, key: str) -> dict:
    """Margins of an attempt over both baselines on both benchmarks, and whether the rule holds.
    Not scored (met = None) unless the attempt has both benchmarks and baseline (b) has all
    six declared configurations on both."""
    out, ok = {}, True
    for b in BENCHMARKS:
        if (b not in scores or key not in scores[b] or key not in base_b.get(b, {})
                or not base_b[b].get("complete")):
            return {"met": None, "margins": out}
        ma = 100 * (scores[b][key] - base_a[b][key])
        mb = 100 * (scores[b][key] - base_b[b][key])
        out[b] = {"over_a": ma, "over_b": mb}
        ok = ok and ma >= MARGIN and mb >= MARGIN
    return {"met": bool(ok), "margins": out, "worst_margin": min(min(v.values()) for v in out.values()),
            # against baseline (a) alone: what is claimed if baseline (b) was not reproduced
            "met_a": bool(all(v["over_a"] >= MARGIN for v in out.values())),
            "worst_margin_a": min(v["over_a"] for v in out.values())}


# --- held-out scoring (declaration, section 10; addendum 1) -----------------------------------
# What the held-out run compares, fixed at the freeze and not changed afterwards. Scoring
# code only: nothing in this file runs a seed.
HELDOUT_SEEDS = list(range(100, 120))
MAX_BAD_RUNS = 3  # more than this many of 20 runs with a floor above test accuracy: the certificate failed
# Frozen again on 2026-12-08 under addendum 1 (LOG.md, attempt 6): attempt 5's variant with
# example ids, the outcome log and the counts charged. 1-bit inputs, 600 audit examples per
# task, 1-bit replay rows; Clopper-Pearson per task, pooled Clopper-Pearson for the average.
FROZEN = {"run": VARIANT_RUN["split"], "run_cifar": VARIANT_RUN["split_cifar10"], "bound1": "cp", "bound2": "pooled_cp"}
# dev-best audit sizes of baseline (a), per claim and benchmark
HELDOUT_A = {1: {"split": 200, "permuted": 100, "split_cifar10": 200},
             2: {"split": 50, "permuted": 50, "split_cifar10": 200}}
# The owner's decision of 2026-12-09, made before any held-out run (LOG.md, note N17): only
# claim 1 is preregistered. Claim 2 was dropped, because on dev its rule was not met on either
# declared benchmark. Split-MNIST and Permuted-MNIST decide the claim. Split CIFAR-10 is
# reported as secondary and decides nothing. The held-out scoring computes and prints nothing
# for a claim that is not listed here.
PREREGISTERED_CLAIMS = (1,)
HELDOUT_LID = {  # used only if baseline (b) was reproduced (BASELINE_B_REPRODUCED is True)
    "split": ["m2000_acc80", "m0_acc65_literal200"],
    "permuted": ["m0_acc90", "m0_acc65_literal200"],
}
# Every held-out record must carry these hashes (run_round4.code_sha256() at the freeze, the
# round-4 declaration and its addendum), be marked held-out, and name one and the same lock file.
FROZEN_CODE_SHA256 = "b61c07fd354556cedac07f7701269bfef8c9ca7a83cdea4d33a1cbd64d8393ce"
DECLARATION_SHA256 = "3783446fe1b5d1ad5301eb94478316b281286769fc2c2100fdeecec901fd459d"
ADDENDUM_SHA256 = "3677f1bd90c67a1547637dcb8077d34be93187ef33585f0718fd69e0fb9a1ec0"


LOCK_PATH = os.path.join(HERE, "PREREG_R4.md")  # the lock file the runner requires for held-out seeds


def lock_hash(lock_path: str):
    """SHA-256 of the lock file, as the runner writes it into every held-out record. None if
    the file does not exist or no whole line of it reads 'STATUS: LOCKED'."""
    if not os.path.exists(lock_path):
        return None
    raw = open(lock_path, "rb").read()
    if not any(line.strip() == "STATUS: LOCKED" for line in raw.decode("utf-8", "replace").splitlines()):
        return None
    return hashlib.sha256(raw).hexdigest()


def frozen_run(frozen: dict, b: str) -> str:
    return frozen["run_cifar"] if b in EXTRA_BENCHMARKS else frozen["run"]


CLAIM2_KEYS = ("F2", "F2_range", "runs_with_f2_above_test")


def _without_claim2(d):
    """A copy of a scored cell without the numbers of claim 2, so that the dropped claim is
    neither printed nor saved by the held-out scoring."""
    if isinstance(d, dict):
        return {k: _without_claim2(v) for k, v in d.items() if k not in CLAIM2_KEYS}
    return d


def heldout_scores(root_heldout: str, frozen: dict, use_b=None, lock_path=None) -> dict:
    """Means over the 20 held-out seeds, the rule and the validity check of each preregistered
    claim (PREREGISTERED_CLAIMS) on the two declared benchmarks, which decide it, and on Split
    CIFAR-10, which is secondary. A missing or failed run anywhere gives no verdict.
    Neither does a record that was not produced as a held-out run of the frozen code under
    the declaration, its addendum and the lock file as it is now; nor a record that sits in
    another run's folder, or a run over a budget. Baseline (b) takes part only if it was
    reproduced; otherwise the rules are against baseline (a) alone."""
    undecided = use_b is None and BASELINE_B_REPRODUCED is None
    use_b = (BASELINE_B_REPRODUCED is True) if use_b is None else bool(use_b)
    claims = tuple(PREREGISTERED_CLAIMS)
    assert claims in ((1,), (1, 2)), claims
    out = {"complete": True, "missing": [], "provenance": [], "benchmarks": {}, "baseline_b_used": use_b, "claims": list(claims)}
    locks = set()
    unset = [f"claim {c}, {b}" for c in claims for b in ALL_BENCHMARKS if HELDOUT_A[c][b] is None]
    if unset or undecided:  # nothing is scored before the protocol is complete
        out.update(complete=False, rule1=None, rule2=None, valid1=None, valid2=None)
        out["provenance"] = [f"baseline (a) has no dev-best audit size for {u}" for u in unset]
        if undecided:
            out["provenance"].append("the reproduction check of baseline (b) has no recorded result")
        return out
    lock = lock_hash(lock_path or LOCK_PATH)
    if lock is None:
        out["provenance"].append("there is no locked preregistration file to check the records against")

    def load(what, b):
        recs = load_dir(os.path.join(root_heldout, what, b), HELDOUT_SEEDS)
        if recs is None or any("error" in r or "disjointness_violation" in r for r in recs):
            out["complete"] = False
            out["missing"].append(f"{what}/{b}")
            return None
        for seed, r in zip(HELDOUT_SEEDS, recs):
            wrong = []
            if r.get("seed") != seed:
                wrong.append("the record's seed is not the file's")
            if r.get("heldout") is not True:
                wrong.append("not marked as a held-out run")
            if r.get("code_sha256") != FROZEN_CODE_SHA256:
                wrong.append("code hash is not the frozen one")
            if r.get("declaration_sha256") != DECLARATION_SHA256:
                wrong.append("declaration hash differs")
            if r.get("addendum_sha256") != ADDENDUM_SHA256:
                wrong.append("addendum hash differs")
            if not r.get("prereg_sha256"):
                wrong.append("no lock-file hash")
            elif lock is not None and r["prereg_sha256"] != lock:
                wrong.append("lock-file hash is not that of the lock file as it is now")
            # the record must be the run its folder says it is
            if r.get("benchmark") != b:
                wrong.append("the record is of another benchmark")
            if r.get("what") != what.replace(os.sep, "/"):
                wrong.append("the record is of another run configuration")
            # lid's box search is charged on top of the training budget by design (LID_NOTES.md)
            if not what.startswith("baseline_lid") and r.get("over_budget") is not False:
                wrong.append("the run is over a budget, or does not say")
            locks.add(r.get("prereg_sha256"))
            out["provenance"] += [f"{what}/{b} seed {seed}: {w}" for w in wrong]
        return recs

    for b in ALL_BENCHMARKS:
        res = {}
        recs = load(os.path.join("runs", frozen_run(frozen, b)), b)
        if recs is not None:
            res["frozen"] = agg([score_run(r, frozen["bound1"], frozen["bound2"]) for r in recs])
            res["frozen"]["acc_float"] = float(np.mean([r["acc_float"] for r in recs]))
        for claim in claims:
            a = HELDOUT_A[claim][b]
            if b in BENCHMARKS:  # the unchanged round-3 arm and its own file format
                recs = load(os.path.join("baseline_r3", f"a{a}"), b)
                rows = None if recs is None else [score_r3(r, a) for r in recs]
            else:  # the round-3 recipe through the round-4 arm
                recs = load(os.path.join("runs", CIFAR_A_RUN.format(a=a)), b)
                rows = None if recs is None else [score_run(r, "cp", "pooled_cp") for r in recs]
            if rows is not None:
                res[f"a_claim{claim}"] = dict(agg(rows), audit_per_task=a)
        recs = load(os.path.join("control", CONTROL_RUN[b]), b)
        if recs is not None:
            T = len(recs[0]["R"])
            res["control"] = {"acc": float(np.mean([r["acc"] for r in recs])),
                              "test_old": float(np.mean([np.mean(r["R"][-1][: T - 1]) for r in recs])),
                              "wall": float(np.mean([r["wall_seconds"] for r in recs]))}
        if use_b and b in HELDOUT_LID:
            lid = {}
            for name in HELDOUT_LID[b]:
                recs = load(os.path.join("baseline_lid", name), b)
                if recs is not None:
                    lid[name] = agg([score_lid(r) for r in recs])
            res["b_configs"] = lid
            if lid and len(lid) == len(HELDOUT_LID[b]):
                res["b"] = {key: max(c[key] for c in lid.values()) for key in ("F1", "F2")}
        if 2 not in claims:  # nothing of the dropped claim is kept
            res = _without_claim2(res)
        out["benchmarks"][b] = res

    if len(locks - {None, ""}) > 1:
        out["provenance"].append("the records name more than one lock file")
    if out["provenance"]:
        out["complete"] = False
    if not out["complete"]:
        out["rule1"] = out["rule2"] = out["valid1"] = out["valid2"] = None
        return out
    out["rule1"] = out["rule2"] = None
    for claim, key in ((1, "F1"), (2, "F2")):
        if claim not in claims:
            continue
        margins, bad = {}, {}
        for b, res in out["benchmarks"].items():
            margins[b] = {"over_a": 100 * (res["frozen"][key] - res[f"a_claim{claim}"][key])}
            if "b" in res:
                margins[b]["over_b"] = 100 * (res["frozen"][key] - res["b"][key])
            bad[b] = res["frozen"]["runs_with_floor_above_test" if claim == 1 else "runs_with_f2_above_test"]

        def verdict(names):
            met = all(m >= MARGIN for b in names for m in margins[b].values())
            valid = all(bad[b] <= MAX_BAD_RUNS for b in names)
            return {"margin_met": bool(met), "valid": bool(valid), "holds": bool(met and valid)}

        # the two MNIST benchmarks decide; Split CIFAR-10 is secondary and decides nothing
        out[f"rule{claim}"] = {"margins": margins, "bad_runs": bad, **verdict(BENCHMARKS),
                               "per_benchmark": {b: verdict([b]) for b in ALL_BENCHMARKS}}
    out["cost"] = {b: {"acc": 100 * (res["control"]["acc"] - res["frozen"]["acc"]),
                       "test_old": 100 * (res["control"]["test_old"] - res["frozen"]["test_old"])}
                   for b, res in out["benchmarks"].items()}
    return out


def print_heldout(h: dict, frozen: dict):
    claims = h.get("claims", [1, 2])
    two = 2 in claims
    print("# Round 4 held-out result (seeds 100 to 119, total memory 2000 examples)\n")
    print(f"Frozen variant: `{frozen['run']}` (`{frozen['run_cifar']}` on Split CIFAR-10), bounds {frozen['bound1']}"
          + (f" / {frozen['bound2']}" if two else "") + ". Means over 20 seeds, in points.")
    if two:
        print("F1 is claim 1 (per-task floors, shared 95%). F2 is claim 2 (one bound on average old-task accuracy).\n")
    else:
        print("F1 is claim 1 (per-task floors, shared 95%), the only preregistered claim. Claim 2 (one bound on the")
        print("average) was dropped before any held-out run and is not scored here. Split-MNIST and Permuted-MNIST")
        print("decide the claim. Split CIFAR-10 is secondary and decides nothing.\n")
    if not h["complete"]:
        print("**Incomplete: no verdict.** Missing or failed: " + (", ".join(h["missing"]) or "none"))
        if h["provenance"]:
            print(f"\nProblems with the protocol or with records that are not held-out runs of the frozen code ({len(h['provenance'])}, first 10):\n")
            for line in h["provenance"][:10]:
                print(f"- {line}")
        return
    f2h = " F2 |" if two else ""
    f2b = " Runs with F2 above test accuracy, of 20 |" if two else ""
    print(f"| Benchmark | What | F1 |{f2h} Test accuracy, old tasks | Accuracy | Wall s | Runs with a floor above test accuracy, of 20 |{f2b}")
    print("|---|---|---|---|---|---|---|" + ("---|---|" if two else ""))
    for b, (label, _) in ALL_BENCHMARKS.items():
        res = h["benchmarks"][b]
        rows = [("frozen variant", res["frozen"])]
        rows += [(f"baseline (a) for claim {c}, {res[f'a_claim{c}']['audit_per_task']} audit examples per task", res[f"a_claim{c}"]) for c in claims]
        rows += [(f"baseline (b), {name}", c) for name, c in res.get("b_configs", {}).items()]
        for what, c in rows:
            print(f"| {label}{'' if b in BENCHMARKS else ' (secondary)'} | {what} | {pts(c['F1'])} |" + (f" {pts(c['F2'])} |" if two else "")
                  + f" {pts(c['test_old'])} | {pts(c['acc'])} | {c['wall']:.0f} | {c['runs_with_floor_above_test']} |"
                  + (f" {c['runs_with_f2_above_test']} |" if two else ""))
        c = res["control"]
        print(f"| {label}{'' if b in BENCHMARKS else ' (secondary)'} | control: uncertified 1-bit replay (certifies nothing) | none |" + (" none |" if two else "")
              + f" {pts(c['test_old'])} | {pts(c['acc'])} | {c['wall']:.0f} | |" + (" |" if two else ""))
    print()
    if h["baseline_b_used"]:
        print("Baseline (b) is the higher of its two configurations per benchmark and claim. The second one is not")
        print("among the six declared; using it can only raise the bar.")
    else:
        print("Baseline (b) was not reproduced against its paper's numbers (addendum 1, section D). It was not run,")
        print("and no claim of beating it is made. The rule below is against baseline (a) alone.")
    print("The validity check below is on the frozen variant, whose certificate is the claim; the baselines'")
    print("counts are in the table.\n")
    for claim in claims:
        r = h[f"rule{claim}"]
        print(f"## Claim {claim}\n")
        for b, (label, _) in BENCHMARKS.items():
            m = r["margins"][b]
            over_b = f", {m['over_b']:+.2f} over baseline (b)" if "over_b" in m else ""
            print(f"- {label}: {m['over_a']:+.2f} points over baseline (a){over_b}; "
                  f"runs with a bound above test accuracy: {r['bad_runs'][b]} of 20.")
        print(f"- Margin of {MARGIN:.2f} points on Split-MNIST and Permuted-MNIST: {'yes' if r['margin_met'] else 'no'}.")
        print(f"- Validity check (at most {MAX_BAD_RUNS} such runs of 20 per benchmark) on those two: {'passed' if r['valid'] else 'FAILED'}.")
        print(f"- **Claim {claim} {'holds' if r['holds'] else 'does not hold'} on held-out.** Split-MNIST and Permuted-MNIST decide it.")
        for b in EXTRA_BENCHMARKS:
            label, c, m = ALL_BENCHMARKS[b][0], r["per_benchmark"][b], r["margins"][b]
            print(f"- Secondary, decides nothing: on {label} the margin is {m['over_a']:+.2f} points over baseline (a), with "
                  f"{r['bad_runs'][b]} of 20 runs with a bound above test accuracy. The same rule there is "
                  f"{'met' if c['holds'] else 'not met'}{'' if c['valid'] else ' (validity check failed)'}.")
        print()
    print("## What certification cost in accuracy (control minus frozen variant, points)\n")
    for b, (label, _) in ALL_BENCHMARKS.items():
        c = h["cost"][b]
        print(f"- {label}: {c['acc']:+.2f} over all tasks, {c['test_old']:+.2f} over old tasks.")


B_STATUS = {
    None: "The reproduction check of baseline (b) (addendum 1, section D) has not finished. Until it has, no claim "
          "of beating baseline (b) is made.",
    False: "**Baseline (b) is NOT REPRODUCED.** The reimplementation could not be brought to the numbers the paper "
           "reports (addendum 1, section D; `lid_reproduction/NOTES.md`). Its values below are those of this "
           "reimplementation only and are kept as a record. No claim of beating baseline (b) is made, and the rules "
           "are stated against baseline (a) alone.",
    True: "Baseline (b) was reproduced against the paper's reported numbers (addendum 1, section D; "
          "`lid_reproduction/NOTES.md`).",
}


def print_addendum(add: dict):
    """Addendum 1: the charged variant on three benchmarks, baseline (a) on CIFAR, the control."""
    res = add["benchmarks"]
    have = [b for b in ALL_BENCHMARKS if "variant" in res[b]]
    print("\n## Addendum 1: charged memory, control, Split CIFAR-10\n")
    print("Declared in `DECLARATION_ADDENDUM_1.md` before any of these runs. The variant is attempt 6: attempt 5 with")
    print("example ids (4 bytes per stored example), the outcome log (1 bit per audit example and floor) and the")
    print("counts (2 bytes per floor) charged to the same budget. On Split CIFAR-10 the budget is 2000 examples of")
    print("3,073 bytes and nothing was tuned. Baseline (a) is the round-3 recipe; baseline (b) is not in these tables.\n")
    if not have:
        print("No run of the addendum is present yet.")
        return

    print("### What the charged variant stores (bytes)\n")
    print("| Benchmark | Budget | Replay slots | Replay rows | Audit examples | Outcome log | Counts | Total charged | "
          "Of which example ids | Held, by item | Assertion lookup tables (not charged) |")
    print("|---|---|---|---|---|---|---|---|---|---|---|")
    for b in have:
        v = res[b]["variant"]
        by = v["bytes"]
        held = ", ".join(f"{k} {n:,}" for k, n in by["held"].items())
        print(f"| {ALL_BENCHMARKS[b][0]} | {by['budget']:,} | {v['replay_slots']:,} | {by['replay']:,} | {by['audit']:,} | "
              f"{by['outcome_log']:,} | {by['counts']:,} | {by['total']:,} | {by['of_which_ids']:,} | {held} | "
              f"{by['assertion_tables_not_charged']:,} |")
    print()

    print("### The charged variant against baseline (a)\n")
    print("Margins are the variant minus baseline (a) at its dev-best audit size for that claim, seed by seed, with the")
    print("standard error of the mean over the five seeds.\n")
    print("| Benchmark | What | Audit per task | Replay slots | F1 (seed range) | F2 (seed range) | Test accuracy, old tasks | "
          "Accuracy | Wall s | Runs with a floor above test accuracy | Runs with F2 above test accuracy |")
    print("|---|---|---|---|---|---|---|---|---|---|---|")
    for b in have:
        label = ALL_BENCHMARKS[b][0]
        rows = [("charged variant (attempt 6)", res[b]["variant"])]
        if "a_cells" in res[b]:
            rows += [(f"baseline (a) recipe, {a} audit examples per task", c) for a, c in res[b]["a_cells"].items()]
        elif "a" in res[b]:
            rows += [(f"baseline (a) for claim {c}", res[b]["a"][c]) for c in (1, 2)]
        for what, c in rows:
            slots = f"{c['replay_slots']:,}" if "replay_slots" in c else ""
            print(f"| {label} | {what} | {c['audit_per_task']} | {slots} | "
                  f"{pts(c['F1'])} ({pts(c['F1_range'][0])} to {pts(c['F1_range'][1])}) | "
                  f"{pts(c['F2'])} ({pts(c['F2_range'][0])} to {pts(c['F2_range'][1])}) | {pts(c['test_old'])} | {pts(c['acc'])} | "
                  f"{c['wall']:.0f} | {c['runs_with_floor_above_test']} of 5 | {c['runs_with_f2_above_test']} of 5 |")
    print()
    print("| Benchmark | Claim | Variant | Baseline (a) (audit per task) | Margin, mean | Standard error | Per seed | Needed | Rule against (a) |")
    print("|---|---|---|---|---|---|---|---|---|")
    for b in have:
        if "margin1" not in res[b]:
            continue
        for claim, key in ((1, "F1"), (2, "F2")):
            m, a = res[b][f"margin{claim}"], res[b]["a"][claim]
            per = ", ".join(f"{x:+.2f}" for x in m["per_seed"])
            print(f"| {ALL_BENCHMARKS[b][0]} | {claim} | {pts(res[b]['variant'][key])} | {pts(a[key])} ({a['audit_per_task']}) | "
                  f"{m['mean']:+.2f} | {m['se']:.2f} | {per} | +{MARGIN:.2f} | {'met' if m['met'] else 'not met'} |")
    print()
    for claim in (1, 2):
        got = {b: res[b][f"margin{claim}"]["met"] for b in have if f"margin{claim}" in res[b]}
        if set(got) != set(ALL_BENCHMARKS):
            print(f"- Rule {claim} against baseline (a): not all three benchmarks are scored yet.")
            continue
        two = all(got[b] for b in BENCHMARKS)
        cifar = got["split_cifar10"]
        print(f"- **Rule {claim} against baseline (a), dev:** {'met' if two else 'not met'} on the two declared benchmarks "
              f"(Split-MNIST and Permuted-MNIST); {'met' if cifar else 'not met'} on Split CIFAR-10; "
              f"{'met' if two and cifar else 'not met'} on all three.")
    print()

    with_control = [b for b in have if "control" in res[b]]
    if with_control:
        print("### What certification costs in accuracy: the uncertified control\n")
        print("The control is the same replay learner on the same 1-bit inputs with every byte of the budget in replay")
        print("rows: no audit sets, no ids, no log, no floors. It certifies nothing and is not a baseline in any rule.")
        print("Cost is control minus variant, seed by seed, in points. The variant predicts with 12-bit integer")
        print("inference and the control with the float model; the variant's own float accuracy is in the table.\n")
        print("| Benchmark | Control replay slots | Variant replay slots | Accuracy, all tasks: control / variant | "
              "Cost, all tasks (standard error) | Per seed | Accuracy, old tasks: control / variant | "
              "Cost, old tasks (standard error) | Per seed | Variant with float inference, all tasks | Wall s: control / variant |")
        print("|---|---|---|---|---|---|---|---|---|---|---|")
        for b in with_control:
            v, c = res[b]["variant"], res[b]["control"]
            ca, co = res[b]["cost_acc"], res[b]["cost_test_old"]
            print(f"| {ALL_BENCHMARKS[b][0]} | {c['replay_slots']:,} | {v['replay_slots']:,} | {pts(c['acc'])} / {pts(v['acc'])} | "
                  f"{ca['mean']:+.2f} ({ca['se']:.2f}) | {', '.join(f'{x:+.2f}' for x in ca['per_seed'])} | "
                  f"{pts(c['test_old'])} / {pts(v['test_old'])} | {co['mean']:+.2f} ({co['se']:.2f}) | "
                  f"{', '.join(f'{x:+.2f}' for x in co['per_seed'])} | {pts(v['acc_float'])} | {c['wall']:.0f} / {v['wall']:.0f} |")
        print()
        print("The wall seconds are not the time cost of certifying. They include the harness measuring test accuracy")
        print("on every test set after every task, which the variant does with integer inference and the control with")
        print("the float model. `logs/16_wall_breakdown.txt` splits one run of each into its parts.")
        print()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root3", default=os.path.join(HERE, "results", "round3"))
    ap.add_argument("--root4", default=os.path.join(HERE, "results", "round4"))
    ap.add_argument("--json", default=None)
    ap.add_argument("--heldout", action="store_true", help="score results/round4/heldout/ instead of the dev runs")
    args = ap.parse_args()

    if args.heldout:
        if FROZEN is None:
            sys.exit("no frozen variant")
        h = heldout_scores(os.path.join(args.root4, "heldout"), FROZEN)
        print_heldout(h, FROZEN)
        if args.json:
            with open(args.json, "w") as fh:
                json.dump({"frozen": FROZEN, **h}, fh, indent=1)
        return

    A = baseline_a(args.root3)
    Bb = baseline_b(args.root4)
    facts = {"baseline_a": A, "baseline_b": Bb, "attempts": []}

    print("# Round 4 summary (dev seeds 0 to 4, total memory 2000)\n")
    print("Values are in points, means over the five dev seeds. F1 is claim 1 (per-task floors, shared")
    print("95%). F2 is claim 2 (one bound on average old-task accuracy). They are different claims.")
    print("Wall seconds are per run.\n")

    print("## Baseline (a): round-3 arm, total memory 2000\n")
    print("| Benchmark | Audit per task | F1 | F2 | Test accuracy, old tasks | Accuracy | Wall s |")
    print("|---|---|---|---|---|---|---|")
    for b, (label, _) in BENCHMARKS.items():
        for a, c in A[b]["cells"].items():
            mark1 = " (best)" if a == A[b]["best"][1] else ""
            mark2 = " (best)" if a == A[b]["best"][2] else ""
            print(f"| {label} | {a} | {pts(c['F1'])}{mark1} | {pts(c['F2'])}{mark2} | {pts(c['test_old'])} | "
                  f"{pts(c['acc'])} | {c['wall']:.0f} |")
    for (claim, b), (val, a) in DECLARED_A.items():
        got = A[b]["F1" if claim == 1 else "F2"]
        if round(100 * got, 2) != val or A[b]["best"][claim] != a:
            print(f"\n**MISMATCH with the declaration**: claim {claim}, {b}: declared {val} at audit {a}, "
                  f"recomputed {100 * got:.2f} at audit {A[b]['best'][claim]}.")
    print()

    print("## Baseline (b): `lid`\n")
    print(B_STATUS[BASELINE_B_REPRODUCED] + "\n")
    print("| Benchmark | Configuration | F1 | F2 | Test accuracy, old tasks | Accuracy | Wall s | "
          "Units used / budget | Bytes stored | Runs with a floor above test accuracy |")
    print("|---|---|---|---|---|---|---|---|---|---|")
    for b, (label, _) in BENCHMARKS.items():
        for name, c in Bb[b]["configs"].items():
            tag = " (extra, not one of the six)" if name in LID_EXTRA else ""
            m1 = " (best)" if Bb[b].get("best", {}).get(1) == name else ""
            m2 = " (best)" if Bb[b].get("best", {}).get(2) == name else ""
            print(f"| {label} | {name}{tag} | {pts(c['F1'])}{m1} | {pts(c['F2'])}{m2} | {pts(c['test_old'])} | "
                  f"{pts(c['acc'])} | {c['wall']:.0f} | {c['units_over_budget']:.1f} | {c['memory_bytes']:,} | "
                  f"{c['runs_with_floor_above_test']} of 5 |")
        if not Bb[b]["complete"]:
            print(f"| {label} | (not all six declared configurations are present; failed: {Bb[b]['failed'] or 'none'}) | | | | | | | | |")
    print()

    print("## Bars for the rules (baseline + 3.00)\n")
    if BASELINE_B_REPRODUCED is not True:
        print("The columns for (b) are those of the reimplementation and are a record, not a claim. The bar that is")
        print("claimed against is baseline (a) + 3.00.\n")
    print("| Benchmark | F1 of (a) | F1 of (b) | Rule 1 needs F1 of at least | F2 of (a) | F2 of (b) | Rule 2 needs F2 of at least |")
    print("|---|---|---|---|---|---|---|")
    for b, (label, _) in BENCHMARKS.items():
        if "F1" not in Bb[b]:
            print(f"| {label} | {pts(A[b]['F1'])} | not run | | {pts(A[b]['F2'])} | not run | |")
            continue
        print(f"| {label} | {pts(A[b]['F1'])} | {pts(Bb[b]['F1'])} | {100 * max(A[b]['F1'], Bb[b]['F1']) + MARGIN:.2f} | "
              f"{pts(A[b]['F2'])} | {pts(Bb[b]['F2'])} | {100 * max(A[b]['F2'], Bb[b]['F2']) + MARGIN:.2f} |")
    print()

    print("## Attempts\n")
    if BASELINE_B_REPRODUCED is not True:
        print("\"Over (b)\" is over the reimplementation of baseline (b), kept as a record. It is not a claim of")
        print("beating the published method.\n")
    print("| # | Attempt | Run | Bound 1 / bound 2 | Benchmark | Audit per task | Replay slots | F1 (seed range) | "
          "F1 over (a) | F1 over (b) | F2 (seed range) | F2 over (a) | F2 over (b) | Test accuracy, old tasks | "
          "Accuracy | Wall s |")
    print("|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|")
    for att in [REPRODUCTION] + ATTEMPTS:
        sc = score_attempt(att, args.root4)
        r1, r2 = rule(sc, A, Bb, "F1"), rule(sc, A, Bb, "F2")
        facts["attempts"].append({**att, "scores": sc, "rule1": r1, "rule2": r2})
        for b, (label, _) in BENCHMARKS.items():
            if b not in sc:
                continue
            s = sc[b]
            if "failed_seeds" in s:
                print(f"| {att['id']} | {att['name']} | {att['run']} | | {label} | FAILED seeds {s['failed_seeds']} |" + " |" * 10)
                continue
            m1 = r1["margins"].get(b, {})
            m2 = r2["margins"].get(b, {})

            def f(x):
                return "n/a" if x is None else f"{x:+.2f}"

            print(f"| {att['id']} | {att['name']} | {att['run']} | {att['bound1']} / {att['bound2']} | {label} | "
                  f"{s['audit_per_task']} | {s['replay_slots']} | "
                  f"{pts(s['F1'])} ({pts(s['F1_range'][0])} to {pts(s['F1_range'][1])}) | {f(m1.get('over_a'))} | {f(m1.get('over_b'))} | "
                  f"{pts(s['F2'])} ({pts(s['F2_range'][0])} to {pts(s['F2_range'][1])}) | {f(m2.get('over_a'))} | {f(m2.get('over_b'))} | "
                  f"{pts(s['test_old'])} | {pts(s['acc'])} | {s['wall']:.0f} |")
    print()
    print("| # | Attempt | Rule 1 against (a) | Rule 2 against (a) | Rule 1 as declared, (a) and the reimplementation of (b) | "
          "Rule 2 as declared | Runs with a floor above test accuracy | "
          "Runs with F2 above test accuracy | Over compute budget | Disjointness assertion fired | "
          "Audit examples whose image was trained in another task |")
    print("|---|---|---|---|---|---|---|---|---|---|---|")
    for a in facts["attempts"]:
        sc = a["scores"]
        ok = [b for b in BENCHMARKS if b in sc and "failed_seeds" not in sc[b]]
        if not ok:
            continue

        def word(r, key="met"):
            return "not scored" if r["met"] is None else ("MET" if r[key] else "not met")

        def tot(key):
            return ", ".join(f"{BENCHMARKS[b][0]}: {sc[b][key]}" for b in ok)

        reuse = ", ".join(f"{BENCHMARKS[b][0]}: {sc[b]['audit_images_trained_elsewhere']:,} of {sc[b]['audit_examples']:,}" for b in ok)
        print(f"| {a['id']} | {a['name']} | {word(a['rule1'], 'met_a')} | {word(a['rule2'], 'met_a')} | "
              f"{word(a['rule1'])} | {word(a['rule2'])} | {tot('runs_with_floor_above_test')} | "
              f"{tot('runs_with_f2_above_test')} | {tot('over_budget')} | {tot('assertion_fired')} | {reuse} |")

    facts["addendum"] = addendum_facts(args.root3, args.root4, A)
    print_addendum(facts["addendum"])

    if args.json:
        with open(args.json, "w") as fh:
            json.dump(facts, fh, indent=1)


if __name__ == "__main__":
    main()
