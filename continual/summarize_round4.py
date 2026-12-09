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

Usage (from the repo root):
  python continual/summarize_round4.py [--json out.json] > SUMMARY.md
"""
from __future__ import annotations

import argparse
import glob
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
]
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
            cells[a] = agg([score_r3(json.load(open(f)), a) for f in files])
        best1 = max(cells, key=lambda a: cells[a]["F1"])
        best2 = max(cells, key=lambda a: cells[a]["F2"])
        out[b] = {"cells": cells, "best": {1: best1, 2: best2},
                  "F1": cells[best1]["F1"], "F2": cells[best2]["F2"]}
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
    return {"met": bool(ok), "margins": out, "worst_margin": min(min(v.values()) for v in out.values())}


# --- held-out scoring (declaration, section 10) ------------------------------------------------
# What the held-out run compares, fixed at the freeze and not changed afterwards. Scoring
# code only: nothing in this file runs a seed.
HELDOUT_SEEDS = list(range(100, 120))
MAX_BAD_RUNS = 3  # more than this many of 20 runs with a floor above test accuracy: the certificate failed
# Frozen on 2026-12-08 after attempt 5 (LOG.md): 1-bit inputs, 600 audit examples per task and
# replay rows at 99 bytes each; Clopper-Pearson per task, pooled Clopper-Pearson for the average.
FROZEN = {"run": "b1_a600_r99", "bound1": "cp", "bound2": "pooled_cp"}
HELDOUT_A = {1: {"split": 200, "permuted": 100}, 2: {"split": 50, "permuted": 50}}  # dev-best audit sizes of (a)
HELDOUT_LID = {  # dev-best configuration of (b) among the six declared, and the extra that was higher on dev
    "split": ["m2000_acc80", "m0_acc65_literal200"],
    "permuted": ["m0_acc90", "m0_acc65_literal200"],
}
# Every held-out record must carry these two hashes (run_round4.code_sha256() at the freeze and
# the round-4 declaration), be marked held-out, and name one and the same lock file.
FROZEN_CODE_SHA256 = "f0daae5e30674ce538b8947f05b9b1c3a7cfa2823cc0451109277968a9a7df92"
DECLARATION_SHA256 = "3783446fe1b5d1ad5301eb94478316b281286769fc2c2100fdeecec901fd459d"


def heldout_scores(root_heldout: str, frozen: dict) -> dict:
    """Means over the 20 held-out seeds, the two rules and the validity check. A missing or
    failed run anywhere gives no verdict. Neither does a record that was not produced as a
    held-out run of the frozen code under the declaration and one lock file."""
    out = {"complete": True, "missing": [], "provenance": [], "benchmarks": {}}
    locks = set()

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
            if not r.get("prereg_sha256"):
                wrong.append("no lock-file hash")
            locks.add(r.get("prereg_sha256"))
            out["provenance"] += [f"{what}/{b} seed {seed}: {w}" for w in wrong]
        return recs

    for b in BENCHMARKS:
        res = {}
        recs = load(os.path.join("runs", frozen["run"]), b)
        if recs is not None:
            res["frozen"] = agg([score_run(r, frozen["bound1"], frozen["bound2"]) for r in recs])
        for claim, key in ((1, "F1"), (2, "F2")):
            a = HELDOUT_A[claim][b]
            recs = load(os.path.join("baseline_r3", f"a{a}"), b)
            if recs is not None:
                res[f"a_claim{claim}"] = dict(agg([score_r3(r, a) for r in recs]), audit_per_task=a)
        lid = {}
        for name in HELDOUT_LID[b]:
            recs = load(os.path.join("baseline_lid", name), b)
            if recs is not None:
                lid[name] = agg([score_lid(r) for r in recs])
        res["b_configs"] = lid
        if lid and len(lid) == len(HELDOUT_LID[b]):
            res["b"] = {key: max(c[key] for c in lid.values()) for key in ("F1", "F2")}
        out["benchmarks"][b] = res

    if len(locks - {None, ""}) > 1:
        out["provenance"].append("the records name more than one lock file")
    if out["provenance"]:
        out["complete"] = False
    if not out["complete"]:
        out["rule1"] = out["rule2"] = out["valid1"] = out["valid2"] = None
        return out
    for claim, key in ((1, "F1"), (2, "F2")):
        margins = {}
        for b, res in out["benchmarks"].items():
            margins[b] = {"over_a": 100 * (res["frozen"][key] - res[f"a_claim{claim}"][key]),
                          "over_b": 100 * (res["frozen"][key] - res["b"][key])}
        bad = {b: res["frozen"]["runs_with_floor_above_test" if claim == 1 else "runs_with_f2_above_test"]
               for b, res in out["benchmarks"].items()}
        valid = all(v <= MAX_BAD_RUNS for v in bad.values())
        met = all(m >= MARGIN for v in margins.values() for m in v.values())
        out[f"rule{claim}"] = {"margins": margins, "margin_met": bool(met), "bad_runs": bad, "valid": bool(valid),
                               "holds": bool(met and valid)}
    return out


def print_heldout(h: dict, frozen: dict):
    print("# Round 4 held-out result (seeds 100 to 119, total memory 2000)\n")
    print(f"Frozen variant: `{frozen['run']}`, bounds {frozen['bound1']} / {frozen['bound2']}. Means over 20 seeds, in points.")
    print("F1 is claim 1 (per-task floors, shared 95%). F2 is claim 2 (one bound on average old-task accuracy).\n")
    if not h["complete"]:
        print("**Incomplete: no verdict.** Missing or failed: " + (", ".join(h["missing"]) or "none"))
        if h["provenance"]:
            print(f"\nRecords that are not held-out runs of the frozen code ({len(h['provenance'])} problems, first 10):\n")
            for line in h["provenance"][:10]:
                print(f"- {line}")
        return
    print("| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy | Wall s | Runs with a floor above test accuracy, of 20 | Runs with F2 above test accuracy, of 20 |")
    print("|---|---|---|---|---|---|---|---|---|")
    for b, (label, _) in BENCHMARKS.items():
        res = h["benchmarks"][b]
        rows = [("frozen variant", res["frozen"])]
        rows += [(f"baseline (a) for claim {c}, {res[f'a_claim{c}']['audit_per_task']} audit examples per task", res[f"a_claim{c}"]) for c in (1, 2)]
        rows += [(f"baseline (b), {name}", c) for name, c in res["b_configs"].items()]
        for what, c in rows:
            print(f"| {label} | {what} | {pts(c['F1'])} | {pts(c['F2'])} | {pts(c['test_old'])} | {pts(c['acc'])} | {c['wall']:.0f} | "
                  f"{c['runs_with_floor_above_test']} | {c['runs_with_f2_above_test']} |")
    print()
    print("Baseline (b) is the higher of its two configurations per benchmark and claim. The second one is not")
    print("among the six declared; using it can only raise the bar. The validity check below is on the frozen")
    print("variant, whose certificate is the claim; the baselines' counts are in the table.\n")
    for claim in (1, 2):
        r = h[f"rule{claim}"]
        print(f"## Claim {claim}\n")
        for b, (label, _) in BENCHMARKS.items():
            m = r["margins"][b]
            print(f"- {label}: {m['over_a']:+.2f} points over baseline (a), {m['over_b']:+.2f} over baseline (b); "
                  f"runs with a bound above test accuracy: {r['bad_runs'][b]} of 20.")
        print(f"- Margin of {MARGIN:.2f} points on both benchmarks over both baselines: {'yes' if r['margin_met'] else 'no'}.")
        print(f"- Validity check (at most {MAX_BAD_RUNS} such runs of 20 per benchmark): {'passed' if r['valid'] else 'FAILED'}.")
        print(f"- **Claim {claim} {'holds' if r['holds'] else 'does not hold'} on held-out.**\n")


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
    print("| # | Attempt | Rule 1 (claim 1) | Rule 2 (claim 2) | Runs with a floor above test accuracy | "
          "Runs with F2 above test accuracy | Over compute budget | Disjointness assertion fired | "
          "Audit examples whose image was trained in another task |")
    print("|---|---|---|---|---|---|---|---|---|")
    for a in facts["attempts"]:
        sc = a["scores"]
        ok = [b for b in BENCHMARKS if b in sc and "failed_seeds" not in sc[b]]
        if not ok:
            continue

        def word(r):
            return "not scored" if r["met"] is None else ("MET" if r["met"] else "not met")

        def tot(key):
            return ", ".join(f"{BENCHMARKS[b][0]}: {sc[b][key]}" for b in ok)

        reuse = ", ".join(f"{BENCHMARKS[b][0]}: {sc[b]['audit_images_trained_elsewhere']:,} of {sc[b]['audit_examples']:,}" for b in ok)
        print(f"| {a['id']} | {a['name']} | {word(a['rule1'])} | {word(a['rule2'])} | {tot('runs_with_floor_above_test')} | "
              f"{tot('runs_with_f2_above_test')} | {tot('over_budget')} | {tot('assertion_fired')} | {reuse} |")

    if args.json:
        with open(args.json, "w") as fh:
            json.dump(facts, fh, indent=1)


if __name__ == "__main__":
    main()
