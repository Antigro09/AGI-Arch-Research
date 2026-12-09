"""Builds results/round4/REPORT.md. Every number comes from summary_round4.json (written by
summarize_round4.py), from the timing tables (logs/09_timing_table.py for the pass of
attempt 5, logs/13_addendum_timing_table.py for addendum 1) and from the reproduction check's
own summary (lid_reproduction/summary.json). Nothing is typed in by hand.

The report has two parts: where things stand after addendum 1, and round 4 up to attempt 5
as it was reported before the addendum, with baseline (b) relabelled by the result of its
reproduction check. PREREG_DRAFT.md is built by logs/14_build_prereg_draft.py.

Since the lock and the held-out run of 2026-12-09 (LOG.md, notes N21 and N22) the report
opens with the held-out result. That section is built from heldout/summary_heldout.json
(written by the locked scoring code), the held-out records, the lock file, the console log
(logs/19) and the independent check (logs/20). The builder stops if the summary is not what
the scoring code gives for the records, if the lock file is not the approved draft with its
status line changed, or if a record names another lock file. It reads these files and
changes none of them. The two parts after it are the dev record as before; the sentences in
them that said the held-out run had not been done were brought up to date.

Run from the repo root, after summarize_round4.py and the runs of logs/11 and logs/12:
  python -I continual/results/round4/logs/10_build_report.py
"""
import collections
import datetime
import glob
import hashlib
import importlib.util
import io
import json
import math
import os
import re
import subprocess
import sys
from contextlib import redirect_stdout

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.abspath(os.path.join(HERE, ".."))
ROOT3 = os.path.abspath(os.path.join(ROOT4, "..", "round3"))
CONTINUAL = os.path.abspath(os.path.join(ROOT4, "..", ".."))
sys.path.insert(0, CONTINUAL)
sys.path.insert(0, HERE)

import run_round4  # noqa: E402
import summarize_round4 as S  # noqa: E402

HELD = os.path.join(ROOT4, "heldout")
LOCK = os.path.join(CONTINUAL, run_round4.LOCK_FILE)
DRAFT = os.path.join(ROOT4, "PREREG_DRAFT.md")

COMMITS = {  # attempt -> the commit that holds its log entry and results
    1: "01d8d48", 2: "39b975d", 3: "8a71a3d", 4: "cb335df", 5: "210d45e",
}
# The variant that was frozen at attempt 5 and the code hash of that freeze. Addendum 1
# replaced it with attempt 6 (S.FROZEN); the second part of the report is about this one.
ATT5 = {"run": "b1_a600_r99", "bound1": "cp", "bound2": "pooled_cp"}
ATT5_CODE = "f0daae5e30674ce538b8947f05b9b1c3a7cfa2823cc0451109277968a9a7df92"
REPRODUCED = S.BASELINE_B_REPRODUCED is True  # baseline (b) against its paper (addendum 1, section D)
ALL = {b: S.ALL_BENCHMARKS[b][0] for b in S.ALL_BENCHMARKS}
DECISION = {1: "drop", 2: "drop", 3: "drop", 4: "keep", 5: "keep, stop"}
DIRECTION = {1: "1. share strength across tasks", 2: "2. tighter bounds", 3: "2. tighter bounds",
             4: "3. compressed audit storage", 5: "3. compressed storage, spent on replay so the learner forgets less (the aim of 4)"}
SHORT = {
    1: "Hierarchical per-task floors (average minus the other tasks' upper bounds)",
    2: "Empirical Bernstein",
    3: "Betting bound",
    4: "1-bit audit storage, 600 audit examples per task",
    5: "1-bit audit storage and 1-bit replay rows, 600 audit examples per task",
}
B = {"split": "Split-MNIST", "permuted": "Permuted-MNIST"}


def p(x):
    return f"{100 * x:.2f}"


def sgn(x):
    return f"{x:+.2f}"


def timing():
    spec = __import__("importlib.util").util.spec_from_file_location("timing_table", os.path.join(HERE, "09_timing_table.py"))
    mod = __import__("importlib.util").util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    buf = io.StringIO()
    with redirect_stdout(buf):
        mod.main()
    text = buf.getvalue().strip()
    assert text.endswith("All timing runs identical to their dev results: yes"), text[-200:]
    walls = {}
    for b, rows in mod.ROWS.items():
        for label, what, _, _ in rows:
            w = [json.load(open(os.path.join(mod.TIMING, what, b, f"s{s}.json")))["wall_seconds"] for s in S.SEEDS]
            walls[(b, what)] = float(np.mean(w))
    return text, walls


def old_body(f):
    """Round 4 up to attempt 5, as reported before addendum 1. Returns the lines."""
    A, Bb = f["baseline_a"], f["baseline_b"]
    att = {a["id"]: a for a in f["attempts"]}
    fz = att[5]
    assert {k: fz[k] for k in ("run", "bound1", "bound2")} == ATT5
    assert fz["rule1"]["met"] is True and fz["rule2"]["met"] is False
    assert fz["rule1"]["met_a"] is True and fz["rule2"]["met_a"] is False
    t_table, walls = timing()
    frozen_what = f"runs/{ATT5['run']}"

    def sc(i, b):
        return att[i]["scores"][b]

    def m(i, rule, b, which):
        return att[i][rule]["margins"][b][which]

    # the bar that is claimed against: both baselines if (b) was reproduced, (a) alone if not
    bars = {b: {k: 100 * (max(A[b][k], Bb[b][k]) if REPRODUCED else A[b][k]) + S.MARGIN for k in ("F1", "F2")} for b in B}
    n_checked = sum(sc(5, b)["training_rows_checked"] for b in B)
    seed3 = json.load(open(os.path.join(ROOT4, "runs", ATT5["run"], "split", "s3.json")))
    seed3_f1 = S.score_run(seed3, "cp", "pooled_cp")["F1"]
    all_runs = 10 + 10 + 10  # reproduction, attempt 4, attempt 5
    for i in ("repro", 4, 5):
        for b in B:
            assert sc(i, b)["assertion_fired"] == 0 and sc(i, b)["runs_with_floor_above_test"] == 0
            assert sc(i, b)["runs_with_f2_above_test"] == 0 and sc(i, b)["over_budget"] == 0
    bern = [100 * 7 * __import__("math").log(2 / (0.05 / n)) / (3 * 99) for n in (15, 55)]  # constant term, 100 audit examples
    lid_runs = sum(1 for b in B for _ in Bb[b]["configs"]) * 5
    twins = {}
    for b in B:
        recs = [json.load(open(os.path.join(ROOT4, "runs", ATT5["run"], b, f"s{s}.json"))) for s in S.SEEDS]
        t = [r["audit_examples_with_reduced_input_twin_in_own_training_data"] for r in recs]
        assert all(r["audit_examples_with_pixel_twin_in_own_training_data"] == 0 for r in recs)
        twins[b] = (min(t), max(t), sc(5, b)["audit_examples"] // len(S.SEEDS))

    # seed by seed: the frozen variant's F1 minus baseline (a)'s, same seed
    paired = {}
    for b in B:
        a_n = A[b]["best"]["1"]
        fr = [S.score_run(json.load(open(os.path.join(ROOT4, "runs", ATT5["run"], b, f"s{s}.json"))), "cp", "pooled_cp")["F1"] for s in S.SEEDS]
        ba = [S.score_r3(json.load(open(os.path.join(ROOT3, b, f"a{a_n}_M2000_s{s}.json"))), a_n)["F1"] for s in S.SEEDS]
        d = 100 * (np.array(fr) - np.array(ba))
        assert abs(d.mean() - m(5, "rule1", b, "over_a")) < 1e-9
        se = float(d.std(ddof=1) / math.sqrt(len(d)))
        paired[b] = {"d": ", ".join(f"{x:.2f}" for x in d), "mean": float(d.mean()), "se": se, "z": float((d.mean() - S.MARGIN) / se)}
    # what the frozen variant keeps and does not charge
    unch = {}
    for b in B:
        rec = json.load(open(os.path.join(ROOT4, "runs", ATT5["run"], b, "s0.json")))
        log_bytes = sum(len(h) // 2 for e in rec["arm_extra"]["audit_outcomes"] for h in e["outcomes"].values())
        by = sc(5, b)["bytes"]
        slack = by["budget"] - by["total"]
        slots, a_n = sc(5, b)["replay_slots"], A[b]["best"]["1"]
        n_tasks = rec["config"]["n_tasks"]
        unch[b] = {"log": log_bytes, "charged_total": by["total"] + log_bytes, "over": log_bytes - slack,
                   "slots_over": math.ceil((log_bytes - slack) / 99), "ids": 7 * slots, "ids_a": 7 * (2000 - n_tasks * a_n)}
    hashes = {d: dict(collections.Counter(json.load(open(f))["code_sha256"][:8] for f in glob.glob(os.path.join(ROOT4, d, "**", "*.json"), recursive=True)))
              for d in ("baseline_lid", "runs/u8_a100_r785", "runs/b1_a600_r785", "runs/" + ATT5["run"], "timing")}
    frozen8 = ATT5_CODE[:8]
    assert hashes["runs/" + ATT5["run"]] == {frozen8: 10} and hashes["timing"] == {frozen8: 40} and len(hashes["baseline_lid"]) == 1
    a_bad = {c: {b: A[b]["cells"][str(A[b]["best"][c])]["runs_with_floor_above_test" if c == "1" else "runs_with_f2_above_test"] for b in B} for c in ("1", "2")}

    b_col = "Baseline (b), prior art" if REPRODUCED else "Reimplementation of (b), not reproduced"
    m_col = "Margin over (b)" if REPRODUCED else "Over the reimplementation of (b) (a record, not a claim)"
    r_col = "" if REPRODUCED else " against (a)"
    out = []
    w = out.append
    w("## Result up to attempt 5\n")
    w(f"**One variant met rule 1 on dev at attempt 5 of 15, and the round stopped there as declared.**")
    w("It was frozen. Rule 2 was not met. Addendum 1 then replaced it with attempt 6, the same variant")
    w("with every stored byte charged; the first part of this report has attempt 6.\n")
    if not REPRODUCED:
        w("Baseline (b) was not reproduced against its paper (first part, section D). In the tables below its")
        w("columns are the reimplementation's values, kept as a record. The rule columns are against")
        w("baseline (a) alone. No claim of beating baseline (b) is made.\n")
    w("The frozen variant reduces every input to 1 bit per pixel and stores audit and replay examples")
    w("at 99 bytes instead of 785. In the same 1,570,000 bytes it holds 600 audit examples per task")
    w(f"and {sc(5, 'split')['replay_slots']:,} (Split-MNIST) or {sc(5, 'permuted')['replay_slots']:,} (Permuted-MNIST) replay rows. The learner, its settings")
    w("and its compute budget are those of round 3.\n")
    w("The two claims are separate statements. Claim 1 is a floor for every task. Claim 2 is one")
    w("bound on the average over old tasks and says nothing about any single task.\n")
    w("### Claim 1: per-task floors, all floors of a run sharing the 5% (F1)\n")
    w(f"| Benchmark | Variant of attempt 5 | Baseline (a), round-3 best | {b_col} | Margin over (a) | {m_col} | Needed | Rule 1{r_col} | Test accuracy, old tasks: variant / (a) / (b) | Wall s per run: variant / (a) / (b) |")
    w("|---|---|---|---|---|---|---|---|---|---|")
    for b in B:
        ca, cb = A[b]["cells"][str(A[b]["best"]["1"])], Bb[b]["configs"][Bb[b]["best"]["1"]]
        assert ca["F1"] == A[b]["F1"] and cb["F1"] == Bb[b]["F1"]
        ok = min(m(5, "rule1", b, "over_a"), m(5, "rule1", b, "over_b") if REPRODUCED else 1e9) >= S.MARGIN
        w(f"| {B[b]} | {p(sc(5, b)['F1'])} | {p(A[b]['F1'])} | {p(Bb[b]['F1'])} | {sgn(m(5, 'rule1', b, 'over_a'))} | "
          f"{sgn(m(5, 'rule1', b, 'over_b'))} | +3.00 | {'passes' if ok else 'fails'} | "
          f"{p(sc(5, b)['test_old'])} / {p(ca['test_old'])} / {p(cb['test_old'])} | {sc(5, b)['wall']:.0f} / {ca['wall']:.0f} / {cb['wall']:.0f} |")
    w(f"\n**Rule 1{r_col} was met on dev by attempt 5.** Wall seconds in these two tables are from the dev")
    w("runs; the timing pass below is the cleaner measurement.\n")
    w("### Claim 2: one bound on average old-task accuracy (F2)\n")
    w(f"| Benchmark | Variant of attempt 5 | Baseline (a), round-3 best | {b_col} | Margin over (a) | {m_col} | Needed | Rule 2{r_col} | Test accuracy, old tasks: variant / (a) / (b) | Wall s per run: variant / (a) / (b) |")
    w("|---|---|---|---|---|---|---|---|---|---|")
    for b in B:
        ca, cb = A[b]["cells"][str(A[b]["best"]["2"])], Bb[b]["configs"][Bb[b]["best"]["2"]]
        assert ca["F2"] == A[b]["F2"] and cb["F2"] == Bb[b]["F2"]
        ok = min(m(5, "rule2", b, "over_a"), m(5, "rule2", b, "over_b") if REPRODUCED else 1e9) >= S.MARGIN
        w(f"| {B[b]} | {p(sc(5, b)['F2'])} | {p(A[b]['F2'])} | {p(Bb[b]['F2'])} | {sgn(m(5, 'rule2', b, 'over_a'))} | "
          f"{sgn(m(5, 'rule2', b, 'over_b'))} | +3.00 | {'passes' if ok else 'fails'} | "
          f"{p(sc(5, b)['test_old'])} / {p(ca['test_old'])} / {p(cb['test_old'])} | {sc(5, b)['wall']:.0f} / {ca['wall']:.0f} / {cb['wall']:.0f} |")
    w(f"\n**Rule 2{r_col} was not met on dev by attempt 5.** F2 is a lower bound on average old-task accuracy. That")
    w(f"variant's mean old-task test accuracy on Split-MNIST is {p(sc(5, 'split')['test_old'])}, and rule 2 needs F2 of at least")
    w(f"{bars['split']['F2']:.2f}. A valid bound stays below the accuracy it bounds, so no change of bound closes that.")
    w("Only a learner that forgets less can.\n")

    w("### What these numbers are and are not\n")
    w("- They are dev numbers of a variant chosen among five attempts on the same five seeds, so")
    w("  they are optimistic. The held-out run exists to test them. It was never made for this")
    w("  variant: after addendum 1 it was made for attempt 6 (top of the report).")
    w("- They are the numbers of the variant before its ids, outcome log and counts were charged.")
    w(f"- One dev seed on Split-MNIST (seed 3) has F1 {p(seed3_f1)}, below the bar of {bars['split']['F1']:.2f} on its own. The")
    w(f"  rule is on the mean. The range over seeds is {p(sc(5, 'split')['F1_range'][0])} to {p(sc(5, 'split')['F1_range'][1])} on Split-MNIST and")
    w(f"  {p(sc(5, 'permuted')['F1_range'][0])} to {p(sc(5, 'permuted')['F1_range'][1])} on Permuted-MNIST.")
    w(f"- **With five seeds the Split-MNIST margin is not far from the bar.** Seed by seed, F1 minus")
    w(f"  baseline (a) is {paired['split']['d']}: mean {paired['split']['mean']:.2f}, standard error {paired['split']['se']:.2f}, so the mean")
    w(f"  is {paired['split']['z']:.1f} standard errors above 3.00. On Permuted-MNIST the differences are")
    w(f"  {paired['permuted']['d']} (mean {paired['permuted']['mean']:.2f}, standard error {paired['permuted']['se']:.2f}).")
    w(f"- On Permuted-MNIST, F2 clears its 3.00 margin by {m(5, 'rule2', 'permuted', 'over_a') - S.MARGIN:.2f} points. That is too little to count on.")
    w("- The floors are for the 1-bit system, the one that is tested. They are not floors for a")
    w("  model on raw pixels.")
    w(f"- The disjointness assertion stayed on and fired in 0 of {all_runs} variant runs on dev")
    w(f"  ({n_checked:,} training rows checked in the frozen variant's runs alone). No floor of a")
    w(f"  final system was above its test accuracy in any of the {all_runs} runs.\n")

    w("## Wall time next to every accuracy (timing pass of attempt 5)\n")
    w("The ledger was not changed (declaration, section 9): it does not charge test-set inference")
    w("for any arm. Instead wall seconds per run are reported. They cover training, audits and")
    w("test-set inference with exact integer arithmetic. The table is from a timing pass on dev")
    w("seeds 0 to 4, one process at a time with nothing else running (`logs/08_timing_pass.sh`).")
    w("Every timing run reproduced its dev result exactly.\n")
    w(t_table.split("\n\nAll timing runs")[0])
    w("")
    fw, aw = walls[("split", frozen_what)], walls[("split", "baseline_r3/a200")]
    fwp, awp = walls[("permuted", frozen_what)], walls[("permuted", "baseline_r3/a100")]
    w(f"The variant of attempt 5 takes {fw:.1f} s per run on Split-MNIST against {aw:.1f} s for baseline (a), and")
    w(f"{fwp:.1f} s against {awp:.1f} s on Permuted-MNIST. The dev tables in `SUMMARY.md` and `LOG.md` carry the")
    w("wall seconds recorded during the dev runs, when other processes shared the machine at times.\n")

    w("## Log summary\n")
    w("Full entries, including the failures, are in `LOG.md`. Nothing was deleted.\n")
    w("| # | Direction | Attempt | Run | F1 Split | F1 Permuted | F2 Split | F2 Permuted | Test accuracy, old tasks (Split / Permuted) | Wall s (Split / Permuted) | Rule 1 | Rule 2 | Decision | Commit |")
    w("|---|---|---|---|---|---|---|---|---|---|---|---|---|---|")
    rp = att["repro"]["scores"]
    w(f"| | | Starting point: round-3 arm, 100 audit examples per task (not an attempt) | `u8_a100_r785` | {p(rp['split']['F1'])} | "
      f"{p(rp['permuted']['F1'])} | {p(rp['split']['F2'])} | {p(rp['permuted']['F2'])} | {p(rp['split']['test_old'])} / {p(rp['permuted']['test_old'])} | "
      f"{rp['split']['wall']:.0f} / {rp['permuted']['wall']:.0f} | not met | not met | base | `d80db03` |")
    for i in (1, 2, 3, 4, 5):
        a = att[i]
        s1, s2 = a["scores"]["split"], a["scores"]["permuted"]
        new_run = "" if i >= 4 else " (bound only, no new run)"
        w(f"| {i} | {DIRECTION[i]} | {SHORT[i]}{new_run} | `{a['run']}` | {p(s1['F1'])} | {p(s2['F1'])} | {p(s1['F2'])} | {p(s2['F2'])} | "
          f"{p(s1['test_old'])} / {p(s2['test_old'])} | {s1['wall']:.0f} / {s2['wall']:.0f} | "
          f"{'met' if a['rule1']['met'] else 'not met'} | {'met' if a['rule2']['met'] else 'not met'} | {DECISION[i]} | `{COMMITS[i]}` |")
    w("")
    w("What each attempt showed:\n")
    w(f"1. **Sharing strength across tasks does not help a per-task floor.** The hierarchical floor fell to {p(sc(1, 'split')['F1'])} and")
    w(f"   {p(sc(1, 'permuted')['F1'])}. Knowing the average says nothing about which task is the weak one. Sharing helps claim 2 only.")
    w(f"2. **Empirical Bernstein is looser** ({p(sc(2, 'split')['F1'])} and {p(sc(2, 'permuted')['F1'])}): its constant term alone costs {bern[0]:.1f} and {bern[1]:.1f} points")
    w("   at 100 audit examples.")
    w(f"3. **The betting bound is close but still looser** ({p(sc(3, 'split')['F1'])} and {p(sc(3, 'permuted')['F1'])}). For a fixed number of 0/1")
    w("   outcomes Clopper-Pearson is exact, so a tighter bound was not where the missing points were.")
    w(f"4. **Six times the audit examples in fewer bytes** raised F1 to {p(sc(4, 'split')['F1'])} and {p(sc(4, 'permuted')['F1'])}, but 1-bit inputs")
    w(f"   cost accuracy, and Split-MNIST stayed {bars['split']['F1'] - 100 * sc(4, 'split')['F1']:.2f} points short of its bar.")
    w(f"5. **Spending the saved bytes on replay too** raised old-task test accuracy to {p(sc(5, 'split')['test_old'])} and {p(sc(5, 'permuted')['test_old'])}")
    w(f"   and F1 to {p(sc(5, 'split')['F1'])} and {p(sc(5, 'permuted')['F1'])}.\n")
    w("Where the gain over round 3 comes from, on Split-MNIST and Permuted-MNIST:\n")
    w("| | Round-3 best (a) | Variant of attempt 5 |")
    w("|---|---|---|")
    a1 = {b: A[b]["cells"][str(A[b]["best"]["1"])] for b in B}
    w(f"| Audit examples per task | {A['split']['best']['1']} / {A['permuted']['best']['1']} | 600 / 600 |")
    w(f"| Replay rows | {2000 - 5 * A['split']['best']['1']:,} / {2000 - 10 * A['permuted']['best']['1']:,} | {sc(5, 'split')['replay_slots']:,} / {sc(5, 'permuted')['replay_slots']:,} |")
    w(f"| Test accuracy on old tasks | {p(a1['split']['test_old'])} / {p(a1['permuted']['test_old'])} | {p(sc(5, 'split')['test_old'])} / {p(sc(5, 'permuted')['test_old'])} |")
    w(f"| F1 | {p(a1['split']['F1'])} / {p(a1['permuted']['F1'])} | {p(sc(5, 'split')['F1'])} / {p(sc(5, 'permuted')['F1'])} |")
    w(f"| Wall s per run (dev runs) | {a1['split']['wall']:.0f} / {a1['permuted']['wall']:.0f} | {sc(5, 'split')['wall']:.0f} / {sc(5, 'permuted')['wall']:.0f} |")
    w(f"| Distance from F1 to test accuracy | {100 * (a1['split']['test_old'] - a1['split']['F1']):.2f} / {100 * (a1['permuted']['test_old'] - a1['permuted']['F1']):.2f} | "
      f"{100 * (sc(5, 'split')['test_old'] - sc(5, 'split')['F1']):.2f} / {100 * (sc(5, 'permuted')['test_old'] - sc(5, 'permuted')['F1']):.2f} |")
    w("")

    w("## The baselines\n")
    w("**(a) Round-3 best.** Recomputed from the committed round-3 files; equal to the declared values.")
    w(f"F1 {p(A['split']['F1'])} (200 audit examples per task) and {p(A['permuted']['F1'])} (100); F2 {p(A['split']['F2'])} and {p(A['permuted']['F2'])} (50 each).")
    w("The round-3 arm run through the round-4 runner is identical to the round-3 files on all 10 runs.")
    w(f"Runs in which baseline (a)'s own bound is above its own test accuracy, Split-MNIST and Permuted-MNIST:")
    w(f"{a_bad['1']['split']} and {a_bad['1']['permuted']} of 5 for claim 1, {a_bad['2']['split']} and {a_bad['2']['permuted']} of 5 for claim 2. That one run raises the bar for claim 2.\n")
    w("**(b) Prior art, `lid`.** \"Provably Safe Model Updates\" (arXiv 2512.01899). Its code is not")
    w("public. The stub was finished from the paper's text and committed (`23099c3`) before any")
    w(f"comparison; `LID_NOTES.md` lists what is from the paper and what had to be chosen. {lid_runs} dev runs, none failed.")
    if not REPRODUCED:
        w("**It is marked NOT REPRODUCED** (first part, section D): the reimplementation could not be brought to")
        w("the numbers the paper reports. The table is a record of what this reimplementation does in this")
        w("harness. It is not evidence about the published method.")
    w("")
    w("| Benchmark | Configuration | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s | Units used / budget |")
    w("|---|---|---|---|---|---|---|---|")
    for b in B:
        for name, c in Bb[b]["configs"].items():
            tag = " (extra, not one of the six declared)" if name in S.LID_EXTRA else ""
            w(f"| {B[b]} | `{name}`{tag} | {p(c['F1'])} | {p(c['F2'])} | {p(c['test_old'])} | {p(c['acc'])} | {c['wall']:.0f} | {c['units_over_budget']:.1f} |")
    w("")
    w("- In every configuration it keeps the first task and learns almost nothing after it, so there")
    w("  is little old-task accuracy to certify. Its certificates are valid: no floor above test accuracy.")
    w("- **Departure from the paper**, needed for the method to do anything here: the box search runs")
    w("  until a constraint becomes active, then the paper's 200 iterations. The literal 200 iterations")
    w("  was run as an extra configuration. It scores highest, because its box is so small that the")
    w("  model cannot move. That higher value was used as baseline (b), in the baseline's favour.")
    w("- Its box (3.8 MB) and its compute (1.4 to 169 times the budget) are reported and not counted.")
    if REPRODUCED:
        w("- A claim to beat the prior art here means beating this reimplementation in this harness.")
    else:
        w("- **No claim to beat the prior art is made.** The earlier report said the variant was above this")
        w("  reimplementation; that is still true of the numbers, and it says nothing about the paper's method.")
    w(f"- The {lid_runs} dev runs were made under an earlier code hash (`{list(hashes['baseline_lid'])[0]}`, before the review fixes")
    w(f"  to the runner). The four configurations that the held-out protocol uses were run again in the")
    w(f"  timing pass under the frozen code (`{frozen8}`) and are identical.\n")

    w("## Limitations\n")
    reuse = sc(5, "permuted")
    w(f"- **Permuted-MNIST reuses images.** Every task uses the same MNIST images under its own pixel")
    w(f"  order. In the frozen variant's runs, {reuse['audit_images_trained_elsewhere']:,} of {reuse['audit_examples']:,} audit examples are images that another")
    w("  task trained on under a different pixel order. Audit examples are disjoint from training as")
    w("  (task, image) pairs, not as images. So a Permuted-MNIST floor is not evidence about unseen")
    w("  images in the way a Split-MNIST floor is. On Split-MNIST the count is 0.")
    w("- **Claim 2 on Permuted-MNIST also assumes independent outcomes across tasks**, and the audit")
    w("  sets of two old tasks share images: 207 to 216 pairs of outcomes among 5,400 at 600 audit")
    w("  examples per task (`logs/07_audit_image_overlap.txt`). With perfectly correlated pairs the 5%")
    w("  would be at most 5.67%; lowering F2 by 0.04 points would restore it. Claim 1 is not affected.")
    w("  The declaration did not foresee this; an independent review found it (LOG note N6).")
    w(f"- **1-bit inputs make a few audit examples equal to a training row of the same task**: {twins['split'][0]} to {twins['split'][1]} of")
    w(f"  {twins['split'][2]:,} per run on Split-MNIST and {twins['permuted'][0]} to {twins['permuted'][1]} of {twins['permuted'][2]:,} on Permuted-MNIST. They are different held-out")
    w("  images that look the same after the reduction. No audit example has a raw-pixel twin.")
    w("- **Audit pools are shared between dev and held-out seeds.** A held-out seed draws new audit")
    w("  examples from the same pools and tests on the same MNIST test split.")
    w("- **Small scale.** Two MNIST benchmarks, one architecture, five dev seeds.")
    w("- **Scale of the storage trick.** 1 bit per pixel suits MNIST. It is not a general method.\n")

    w("## Things that looked wrong, reported and not changed\n")
    w("- **Optimiser state is not counted as memory.** Adam's moments (3,827,280 bytes) persist across")
    w("  tasks for every arm, including both baselines. Section 4 of the declaration, read literally,")
    w("  would count them, and then no arm fits the budget. The harness's accounting was left as it is.")
    w("  The comparison is matched, but \"1,570,000 bytes\" is the stored examples, not all state.")
    w("- **The variant of attempt 5 keeps a per-example outcome log that is not charged.** After every audit")
    w(f"  it keeps one bit per audit example and floor (correct or not) until the run ends: {unch['split']['log']:,} bytes on")
    w(f"  Split-MNIST and {unch['permuted']['log']:,} on Permuted-MNIST. Section 4 of the declaration counts \"per-example extras")
    w(f"  such as stored outputs\". Charged, the variant would use {unch['split']['charged_total']:,} and {unch['permuted']['charged_total']:,} bytes: over the")
    w(f"  budget by {unch['split']['over']:,} and {unch['permuted']['over']:,} bytes, or {unch['split']['slots_over']} and {unch['permuted']['slots_over']} replay slots. Clopper-Pearson needs only the")
    w("  counts. The log exists so that other bounds can be scored, and nothing reads it during")
    w("  training. Log note N6 said before any attempt that it is not counted. Baseline (a) keeps no")
    w("  such log. Charging or removing it changes the variant's code and needs new dev runs, which")
    w("  the stop rule did not allow. **Addendum 1 charged it**: attempt 6, first part of this report.")
    w("- **Example ids are kept with every replay label and are not charged.** The harness holds each")
    w("  label with its example id as one 8-byte integer and charges 1 byte. Only the disjointness")
    w(f"  assertion reads the ids. More replay slots mean more of them: {unch['split']['ids']:,} uncharged bytes on")
    w(f"  Split-MNIST and {unch['permuted']['ids']:,} on Permuted-MNIST for the variant of attempt 5, against {unch['split']['ids_a']:,} and {unch['permuted']['ids_a']:,} for")
    w("  baseline (a). **Addendum 1 charged the variant's ids** at 4 bytes per stored example (attempt 6).")
    w("  Baseline (a) is not charged for its ids, which is in its favour.")
    w("- **`run_dev.py --arms lid --heldout`** would run baseline (b) on held-out seeds under the older")
    w("  lock file `PREREG_S1.md`, outside the round-4 guard. That file does not exist. Not changed.")
    w("- **The round-4 held-out guard, as first written, accepted any file containing the lock phrase.**")
    w("  The review caught it before any attempt; it now needs a whole line (commit `9dc2f6a`).\n")

    w("## Independent check\n")
    w("After the freeze a separate verifier agent, which did not use the round-4 scoring or bound code,")
    w("reported the following (log note N7). Its scripts were not committed.\n")
    w("- Its own Clopper-Pearson and pooled bound reproduce F1 and F2 of all 10 frozen runs and of both")
    w("  baselines; rule 1 met, rule 2 not met.")
    w("- A rerun of Split-MNIST seed 0 is identical to the committed file.")
    w("- It found no path from an audit example to training.")
    w("- It found the uncharged outcome log and the id bytes above, the thin Split-MNIST margin, and")
    w("  gaps in the held-out scoring. The scoring now refuses records of other code or another lock")
    w("  file and prints the baselines' validity counts. The draft listed what was left for the owner,")
    w("  and all of it was settled before the lock.")
    w("- One test runs seed 100 through the held-out path on a small synthetic dataset in a temporary")
    w("  folder, with the lock check replaced. It reads no MNIST data and creates no lock file.\n")
    return out


def load_script(name):
    spec = __import__("importlib.util").util.spec_from_file_location(name.replace(".py", ""), os.path.join(HERE, name))
    mod = __import__("importlib.util").util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def seeds(xs):
    return ", ".join(f"{x:+.2f}" for x in xs)


def word(met):
    return "met" if met else "not met"


def part_one(f):
    """Where things stand after addendum 1. Returns the lines."""
    add = f["addendum"]["benchmarks"]
    att = {a["id"]: a for a in f["attempts"]}
    assert {k: att[6][k] for k in ("run", "bound1", "bound2")} == {k: S.FROZEN[k] for k in ("run", "bound1", "bound2")}
    assert f["addendum"]["baseline_b_reproduced"] == S.BASELINE_B_REPRODUCED
    t13 = load_script("13_addendum_timing_table.py")
    buf = io.StringIO()
    with redirect_stdout(buf):
        t13.main()
    t_table = buf.getvalue().strip()
    assert t_table.endswith("All timing reruns identical to their round-3 files: yes"), t_table[-200:]
    walls = t13.walls()
    V = {b: add[b]["variant"] for b in ALL}
    C = {b: add[b]["control"] for b in ALL}
    n_runs = 5 * len(ALL)
    for b in ALL:  # what the sentences below state as facts
        assert V[b]["over_budget"] == 0 and C[b]["over_budget"] == 0
        assert V[b]["code_sha256"] == [S.FROZEN_CODE_SHA256] and C[b]["code_sha256"] == [S.FROZEN_CODE_SHA256]
        assert V[b]["bytes"]["total"] <= V[b]["bytes"]["budget"] and C[b]["bytes"]["total"] <= C[b]["bytes"]["budget"]
        assert all(V[b]["bytes"]["held"][k] <= V[b]["bytes"][k] for k in V[b]["bytes"]["held"])
    for c in add["split_cifar10"]["a_cells"].values():  # baseline (a) on CIFAR: no run over a budget, one code hash
        assert c["over_budget"] == 0 and c["bytes"]["total"] <= c["bytes"]["budget"] and c["code_sha256"] == [S.FROZEN_CODE_SHA256]
    bad1 = {b: V[b]["runs_with_floor_above_test"] for b in ALL}
    bad2 = {b: V[b]["runs_with_f2_above_test"] for b in ALL}
    checked = sum(V[b]["training_rows_checked"] + V[b]["buffer_rows_checked"] for b in ALL)
    met = {c: {b: add[b][f"margin{c}"]["met"] for b in ALL} for c in (1, 2)}
    two = {c: all(met[c][b] for b in B) for c in (1, 2)}
    three = {c: all(met[c].values()) for c in (1, 2)}
    cifar = "split_cifar10"

    held_lines, held = heldout_section(add)
    out = []
    w = out.append
    w("# Round 4 report: certified continual learning\n")
    w("Round 4 follows `DECLARATION.md` (commit `4aac2ba`) and `DECLARATION_ADDENDUM_1.md` (commit `ea6da96`).")
    w("Each was committed before the runs it covers. Floors and accuracies are means over seeds, in points:")
    w("the 20 held-out seeds in the section on the held-out result, dev seeds 0 to 4 everywhere else. Every")
    w("number is built from committed result files by `logs/10_build_report.py`.")
    w(f"**The preregistration is locked. The held-out seeds were run once. {held['verdict']} Nothing is merged.**\n")
    w("The report starts with the held-out result. Then come the checks made before locking and the")
    w("owner's decision of 2026-12-09. Then it has two parts, which are the dev record as it stood before")
    w("the lock. Part 1 is where things stand after addendum 1. Part 2 is round 4 up to attempt 5, as it")
    w("was reported before the addendum.\n")
    w("Terms used below:\n")
    w("- **Floor**: a number the system's accuracy on a task stays above, with a stated probability.")
    w("- **Audit example**: a held-out example of a task that is never trained on and only counted.")
    w("- **F1** (claim 1): the mean, over old tasks, of the final system's per-task floors. All floors of a")
    w("  run hold at once with probability at least 95%.")
    w("- **F2** (claim 2): one 95% lower bound on the average accuracy over old tasks. It is not a per-task")
    w("  floor. The two claims are never merged.")
    w("- **Baseline (a)**: the round-3 arm at its best audit size on dev.")
    w("- **Baseline (b)**: the prior-art method `lid` (arXiv 2512.01899), reimplemented here.")
    w("- **Rule**: a claim's metric must be at least 3.00 points above the baseline on every benchmark.")
    w("- **Control**: the same replay learner on the same inputs with no certification at all.")
    w("- **Charged**: counted against the memory budget of 2000 examples in bytes.\n")

    out += held_lines
    out += before_locking(add, ALL, B)
    w("# Part 1. Where things stand after addendum 1\n")
    w("## Summary\n")
    w("The owner asked for four things before the preregistration was locked. All four were declared in")
    w("the addendum before any of their runs.\n")
    w(f"1. **Memory is now charged in full, and the frozen variant is attempt 6.** It is attempt 5's variant")
    w("   (1-bit inputs, 600 audit examples per task, 1-bit replay rows) with the id of every stored example,")
    w("   the outcome log and the counts charged to the same budget. That costs replay rows:")
    w(f"   {V['split']['replay_slots']:,} instead of {att[5]['scores']['split']['replay_slots']:,} on Split-MNIST and "
      f"{V['permuted']['replay_slots']:,} instead of {att[5]['scores']['permuted']['replay_slots']:,} on Permuted-MNIST.")
    for c, key in ((1, "F1"), (2, "F2")):
        parts = "; ".join(f"{ALL[b]} {add[b][f'margin{c}']['mean']:+.2f} ({word(met[c][b])})" for b in ALL)
        w(f"   Rule {c} against baseline (a) on dev, margin in points: {parts}.")
    w(f"2. **A control was added**: uncertified replay on the same 1-bit rows with every byte in the replay")
    w("   buffer. Certification costs this much accuracy over all tasks (control minus variant): "
      + "; ".join(f"{ALL[b]} {add[b]['cost_acc']['mean']:+.2f}" for b in ALL) + ".")
    w("3. **Split CIFAR-10 was added** as a non-binary benchmark, with the MNIST settings and nothing tuned.")
    w(f"   Rule 1 against baseline (a) is {word(met[1][cifar])} there and rule 2 is {word(met[2][cifar])}.")
    if REPRODUCED:
        w("4. **Baseline (b) was reproduced** against the numbers its paper reports (section D).")
    else:
        w("4. **Baseline (b) is marked NOT REPRODUCED.** The reimplementation could not be brought to the numbers")
        w("   its paper reports (section D). **No claim of beating baseline (b) is made anywhere.** The rules")
        w("   are stated against baseline (a) alone.")
    w("")
    for c in (1, 2):
        w(f"- **Rule {c} against baseline (a), dev: {word(two[c])} on the two declared benchmarks** (Split-MNIST and")
        w(f"  Permuted-MNIST); {word(met[c][cifar])} on Split CIFAR-10; {word(three[c])} on all three.")
    w("")
    w("These are dev numbers. On the two MNIST benchmarks the variant's design was chosen among five")
    w("attempts on the same five seeds, so they are optimistic. The held-out run exists to test them.")
    w("It was made after the lock, and its result is at the top of this report.\n")

    for c, key, name in ((1, "F1", "per-task floors, all floors of a run sharing the 5% (F1)"),
                         (2, "F2", "one bound on average old-task accuracy (F2)")):
        w(f"## Claim {c}: {name}\n")
        w(f"| Benchmark | Frozen variant (attempt 6) | Baseline (a) (audit per task) | Margin | Standard error | Margin per seed | Needed | Rule {c} against (a) | "
          "Test accuracy, old tasks: variant / (a) | Wall s per run: variant / (a) |")
        w("|---|---|---|---|---|---|---|---|---|---|")
        for b in ALL:
            a, mg = add[b]["a"][str(c)], add[b][f"margin{c}"]
            assert abs(mg["mean"] - 100 * (V[b][key] - a[key])) < 1e-9
            w(f"| {ALL[b]} | {p(V[b][key])} | {p(a[key])} ({a['audit_per_task']}) | {sgn(mg['mean'])} | {mg['se']:.2f} | {seeds(mg['per_seed'])} | "
              f"+3.00 | {word(mg['met'])} | {p(V[b]['test_old'])} / {p(a['test_old'])} | "
              f"{walls[(b, 'variant')]:.1f} / {walls[(b, 'a' + str(a['audit_per_task']))]:.1f} |")
        w("")
        w(f"**Rule {c} against baseline (a) is {word(two[c])} on the two declared benchmarks, {word(met[c][cifar])} on Split")
        w(f"CIFAR-10, and {word(three[c])} on all three.** Runs in which the variant's bound is above its own test")
        bad = bad1 if c == 1 else bad2
        w("accuracy: " + ", ".join(f"{ALL[b]} {bad[b]} of 5" for b in ALL) + ".\n")
    w("Claim 2 is one bound on an average. It is never a per-task floor, and a result for claim 2 is")
    w("never presented as claim 1.\n")

    w("## A. Memory charged in full (attempt 6)\n")
    w("Before the addendum the variant held two things it did not pay for: one bit per audit example and")
    w("floor (the outcome log), and the example id that the disjointness check keeps with every stored")
    w("example (held in 8 bytes with the label, charged 1). Now a stored example is charged its packed")
    w("pixels, 1 label byte and 4 id bytes. The log is charged 1 bit per audit example and floor, and each")
    w("floor's count 2 bytes. The arm holds exactly these bytes, and a run fails if it holds more than it")
    w("is charged.\n")
    w("| Benchmark | Budget | Replay rows (slots) | Audit examples | Outcome log | Counts | Total charged | Of which ids | "
      "Lookup tables of the check, not charged |")
    w("|---|---|---|---|---|---|---|---|---|")
    for b in ALL:
        by = V[b]["bytes"]
        w(f"| {ALL[b]} | {by['budget']:,} | {by['replay']:,} ({V[b]['replay_slots']:,}) | {by['audit']:,} | {by['outcome_log']:,} | "
          f"{by['counts']:,} | {by['total']:,} | {by['of_which_ids']:,} | {by['assertion_tables_not_charged']:,} |")
    w("")
    w("What charging changed on the two MNIST benchmarks (attempt 5, then attempt 6):\n")
    w("| Benchmark | Replay slots | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks |")
    w("|---|---|---|---|---|---|")
    for b in B:
        s5, s6 = att[5]["scores"][b], att[6]["scores"][b]
        assert s6["F1"] == V[b]["F1"] and s6["replay_slots"] == V[b]["replay_slots"]
        w(f"| {B[b]} | {s5['replay_slots']:,}, then {s6['replay_slots']:,} | {p(s5['F1'])}, then {p(s6['F1'])} | {p(s5['F2'])}, then {p(s6['F2'])} | "
          f"{p(s5['test_old'])}, then {p(s6['test_old'])} | {p(s5['acc'])}, then {p(s6['acc'])} |")
    w("")
    w("- Baseline (a) was not charged again. It holds 7 uncharged id bytes per replay slot, as in round 3.")
    w("  That is in the baseline's favour.")
    w("- **Not charged, for any arm:** the two lookup tables of the disjointness check (one byte per")
    w("  example of the stream, last column above) and optimiser state. The tables exist only so that the")
    w("  check can run. An exact check needs no table, because the ids are stored with the examples, but")
    w("  it would be slower. This is a choice of the addendum (section A) and is the owner's to overrule.\n")

    w("## B. What certification costs: the uncertified control\n")
    w("The control is the harness's replay learner on the same 1-bit inputs, with every byte of the budget")
    w("in replay rows. It keeps no audit examples, no ids and no log, and it certifies nothing. It is not")
    w("a baseline in any rule. Cost is control minus variant, seed by seed, in points.\n")
    w("| Benchmark | Replay slots: control / variant | Accuracy, all tasks: control / variant | Cost, all tasks (standard error) | Per seed | "
      "Accuracy, old tasks: control / variant | Cost, old tasks (standard error) | Per seed | Wall s per run: control / variant |")
    w("|---|---|---|---|---|---|---|---|---|")
    for b in ALL:
        ca, co = add[b]["cost_acc"], add[b]["cost_test_old"]
        w(f"| {ALL[b]} | {C[b]['replay_slots']:,} / {V[b]['replay_slots']:,} | {p(C[b]['acc'])} / {p(V[b]['acc'])} | {sgn(ca['mean'])} ({ca['se']:.2f}) | "
          f"{seeds(ca['per_seed'])} | {p(C[b]['test_old'])} / {p(V[b]['test_old'])} | {sgn(co['mean'])} ({co['se']:.2f}) | {seeds(co['per_seed'])} | "
          f"{walls[(b, 'control')]:.1f} / {walls[(b, 'variant')]:.1f} |")
    w("")
    w("- A positive cost means the control is more accurate. The difference has three sources: the bytes")
    w("  that audit examples, ids and the log take from replay; the compute the audits take from training;")
    w("  and 12-bit integer inference, which the variant uses so that its certificate is exact.")
    w("- The last one can be told apart. The variant's own weights with the float forward pass score, over")
    w("  all tasks: " + "; ".join(f"{ALL[b]} {p(V[b]['acc_float'])} (integer {p(V[b]['acc'])})" for b in ALL) + ".")
    w("- The control certifies nothing. Its accuracy is measured on the test set and comes with no floor.")
    w("- **The wall seconds in this table are not the time cost of certifying.** Most of the variant's wall")
    w("  time is the harness measuring test accuracy with integer inference (section \"Wall time\" below).\n")

    w("## C. Split CIFAR-10\n")
    w("Five tasks of two classes in label order, class-incremental, one 10-way head. 9,000 training images")
    w("and 1,000 audit-pool images per task, 2,000 test images per task. The model is the harness's MLP")
    w("with 3,072 inputs. Budget: 2000 examples of 3,073 bytes. Every setting is the MNIST one. The")
    w("variant keeps 1 bit per input value (value at least 128), so a stored example is 389 bytes charged.")
    w("Chance for a 10-way answer is 10.00.\n")
    w("| What | Audit per task | Replay slots | F1 (seed range) | F2 (seed range) | Test accuracy, old tasks | Accuracy, all tasks | Wall s per run | "
      "Runs with a floor above test accuracy | Runs with F2 above test accuracy |")
    w("|---|---|---|---|---|---|---|---|---|---|")
    rows = [("frozen variant (attempt 6)", V[cifar], "variant")]
    rows += [(f"baseline (a) recipe, raw 8-bit inputs, {a} audit examples per task", c, "a" + a) for a, c in add[cifar]["a_cells"].items()]
    for what, c, key in rows:
        w(f"| {what} | {c['audit_per_task']} | {c['replay_slots']:,} | {p(c['F1'])} ({p(c['F1_range'][0])} to {p(c['F1_range'][1])}) | "
          f"{p(c['F2'])} ({p(c['F2_range'][0])} to {p(c['F2_range'][1])}) | {p(c['test_old'])} | {p(c['acc'])} | {walls[(cifar, key)]:.1f} | "
          f"{c['runs_with_floor_above_test']} of 5 | {c['runs_with_f2_above_test']} of 5 |")
    w(f"| control: uncertified 1-bit replay | none | {C[cifar]['replay_slots']:,} | none | none | {p(C[cifar]['test_old'])} | {p(C[cifar]['acc'])} | "
      f"{walls[(cifar, 'control')]:.1f} | | |")
    w("")
    for c, key in ((1, "F1"), (2, "F2")):
        mg, a = add[cifar][f"margin{c}"], add[cifar]["a"][str(c)]
        verdict = "It helps" if mg["met"] else "It hurts"
        w(f"- **Claim {c}. {verdict}:** the variant's {key} is {p(V[cifar][key])} against {p(a[key])} for baseline (a) at its best")
        w(f"  audit size ({a['audit_per_task']}). Margin {sgn(mg['mean'])} (standard error {mg['se']:.2f}), needed +3.00: rule {c} is {word(mg['met'])}")
        w(f"  on Split CIFAR-10.")
    w("- \"Helps\" means the rule is met on this benchmark too. \"Hurts\" means it is not, so the claim does")
    w("  not carry over to this benchmark as it stands.")
    w("- Audit examples that become equal to a training row of the same task after the 1-bit reduction:")
    tw = V[cifar]["reduced_input_twins_per_run"]
    w(f"  {tw[0]} to {tw[1]} per run of {V[cifar]['audit_examples_per_run']:,}. Audit examples with a raw-pixel twin in their own")
    w(f"  task's training data: {V[cifar]['pixel_twins']}. Audit examples whose image another task trained on: "
      f"{V[cifar]['audit_images_trained_elsewhere']} of {V[cifar]['audit_examples']:,}.")
    w("- Nothing was tuned for CIFAR, and no second configuration was run after seeing the result.")
    w("- Baseline (b) was not run on CIFAR.\n")
    return out, t_table, walls, {"met": met, "two": two, "three": three, "bad1": bad1, "bad2": bad2, "checked": checked, "n_runs": n_runs}


def reproduction_section():
    """Section D: the reproduction check of baseline (b), from lid_reproduction/summary.json
    (written by lid_reproduction/summarize.py from the check's own run files)."""
    r = json.load(open(os.path.join(ROOT4, "lid_reproduction", "summary.json")))
    assert r["reproduced"] == S.BASELINE_B_REPRODUCED, "the scoring code and the reproduction check disagree"
    out = []
    w = out.append
    best = r["best"]
    w("## D. Reproduction check of baseline (b)\n")
    w("Baseline (b) is `lid`, the method of \"Provably Safe Model Updates\" (arXiv 2512.01899). Its code is")
    w("not public, so the harness uses a reimplementation from the paper's text. The owner asked that it")
    w("be checked against the paper's own numbers before any claim of beating it.\n")
    w("- **Target.** The paper reports Split-MNIST results only as a figure (Fig. 3). The values were read")
    w("  from the figure's vector file by script: test accuracy and certificate after each of five tasks,")
    w("  class-incremental, for the method without a buffer and with a small buffer.")
    w("- **Setting.** The paper's own: a small convolutional network, batch 64, 5 epochs, its regularisers,")
    w("  random odd/even digit pairs. This is not the harness's setting, so the check is a separate script")
    w("  (`lid_paper.py`, `run_lid_paper.py`) that uses the same box search as `lid.py`.")
    w(f"- **Procedure, fixed before the runs** (addendum, section D): at most {r['max_configurations']} configurations of the choices the")
    w(f"  paper leaves open, {r['runs_per_configuration']} runs each; the score of a configuration is the largest absolute difference")
    w(f"  from the paper over the 10 no-buffer numbers; the search stops at the first score of {r['tolerance']:.2f} or less.")
    w(f"  Then the closest configuration is run again, with no more tuning, on {len(r['confirmation']['no_buffer_seeds']) if r['confirmation'] else 20} new runs without a buffer and")
    w(f"  {len(r['confirmation']['small_buffer_seeds']) if r['confirmation'] else 15} with the small buffer. Baseline (b) is reproduced only if all 10 means of each are within {r['tolerance']:.2f}.")
    w("- **Verdict: baseline (b) is " + ("reproduced." if r["reproduced"] else "NOT REPRODUCED.") + "** "
      + f"Algorithm 1 (no buffer): {'reproduced' if r['algorithm_1_reproduced'] else 'not reproduced'}. "
      + f"Algorithm 2 (small buffer): {'reproduced' if r['algorithm_2_reproduced'] else 'not reproduced'}.\n")
    spec = importlib.util.spec_from_file_location("lid_reproduction_summarize", os.path.join(ROOT4, "lid_reproduction", "summarize.py"))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    out.extend(mod.lines(r))
    w("All configurations of the search and their scores (means over 5 runs):\n")
    w("| # | Configuration | Largest difference from the paper | Final accuracy | Final certificate |")
    w("|---|---|---|---|---|")
    for i, c in enumerate(r["configurations"], 1):
        w(f"| {i} | `{c['name']}` | {c['score']:.3f} | {c['accuracy'][-1]:.3f} | {c['certificate'][-1]:.3f} |")
    w("")
    for line in r["notes"]:
        w(f"- {line}")
    if not r["reproduced"]:
        w("- **Consequence, as declared:** baseline (b) is marked not reproduced. No claim of beating it is")
        w("  made, on dev or on held-out. The rules are stated against baseline (a) alone. Its dev numbers stay")
        w("  in the tables of part 2 as a record of what this reimplementation does, and are labelled so.")
        w("- This does not show that the paper's results are wrong. It shows that this reimplementation, with")
        w("  the choices tried, does not match them.")
    w("")
    return out


def part_one_end(f, t_table, facts):
    """Wall time, the checks that stayed on, and the limitations the addendum adds."""
    add = f["addendum"]["benchmarks"]
    V = {b: add[b]["variant"] for b in ALL}
    out = []
    w = out.append
    w("## Wall time next to every accuracy and floor\n")
    w("The ledger was not changed: it does not charge test-set inference for any arm. Instead wall seconds")
    w("per run are reported. They cover training, audits and test-set inference. All runs below were made")
    w("one process at a time (`logs/11_addendum_dev_runs.sh`, `logs/12_addendum_timing_baseline_a.sh`).")
    w("Baseline (a) on the two MNIST benchmarks is a rerun of the unchanged round-3 arm, and every rerun")
    w("is identical to its committed round-3 file.\n")
    w(t_table.split("\n\nAll timing reruns")[0])
    w("")
    w("**Where the wall seconds go.** The wall clock of a run covers training, the audits at the end of each")
    w("task, and the harness's own measurement of test accuracy on every test set after every task. The")
    w("audited arms are measured with 12-bit integer inference and the control with the float model. So a")
    w("gap in wall seconds between the control and an audited arm is mostly the price of how test accuracy")
    w("is measured. It is not the price of certifying. One run of each, timed in its parts")
    w("(`logs/16_wall_breakdown.py`; each rerun gives the accuracy of its committed dev run):\n")
    w(open(os.path.join(HERE, "16_wall_breakdown.txt")).read().split("\n\n", 1)[1].strip())
    w("")
    w("## Checks that stayed on\n")
    w(f"- **Audit data stays disjoint from training.** The assertion was on in all {facts['n_runs']} runs of the frozen")
    w(f"  variant and fired in none ({facts['checked']:,} training and buffer rows checked). It was also on in the")
    w("  15 runs of baseline (a) on Split CIFAR-10 and fired in none.")
    w("- **No run is over the compute budget or the memory budget.**")
    w("- **Validity on dev.** Runs of the frozen variant with a per-task floor above that task's test")
    w("  accuracy: " + ", ".join(f"{ALL[b]} {facts['bad1'][b]} of 5" for b in ALL) + ". Runs with F2 above mean old-task test")
    w("  accuracy: " + ", ".join(f"{ALL[b]} {facts['bad2'][b]} of 5" for b in ALL) + ".")
    w("- **One code hash.** Every run of the addendum carries the frozen code hash")
    w(f"  `{S.FROZEN_CODE_SHA256[:8]}` and the addendum's hash.\n")

    w("## Limitations\n")
    reuse = V["permuted"]
    tw = {b: V[b]["reduced_input_twins_per_run"] for b in ALL}
    w("- **The numbers of this part are dev numbers.** On the MNIST benchmarks the variant's design was")
    w("  chosen among five attempts on the same five seeds, and attempt 6 is that design with its memory")
    w("  charged. On Split CIFAR-10 one configuration was run once. The seeds are the same five dev seeds")
    w("  everywhere in this part. The held-out result is at the top of the report.")
    w("- **The floors refer to the 1-bit system**, the one that is tested. They are not floors for a model")
    w("  on raw inputs. 1 bit per value suits MNIST. It is not a general storage method.")
    w(f"- **Permuted-MNIST reuses images.** {reuse['audit_images_trained_elsewhere']:,} of {reuse['audit_examples']:,} audit examples there are images")
    w("  that another task trained on under a different pixel order. Audit examples are disjoint from")
    w("  training as (task, image) pairs, not as images. On Split-MNIST and Split CIFAR-10 the count is 0.")
    w("- **Claim 2 on Permuted-MNIST assumes independent outcomes across tasks**, and two old tasks' audit")
    w("  sets share some images (part 2, limitations). Claim 1 is not affected.")
    w("- **1-bit inputs make a few audit examples equal to a training row of the same task**: per run, "
      + ", ".join(f"{tw[b][0]} to {tw[b][1]} of {V[b]['audit_examples_per_run']:,} on {ALL[b]}" for b in ALL) + ".")
    w("- **Audit pools and test sets are shared between dev and held-out seeds.** A held-out seed draws new")
    w("  audit examples from the same pools.")
    w("- **Optimiser state and the check's lookup tables are not counted as memory**, for any arm.")
    w("- **Baseline (b) is not reproduced** (section D). No claim of beating it is made, and the variant")
    w("  is compared with no method from outside this project.")
    w("- **`lid.py` has an empty-box weakness, and it is not patched.** Its box search can end with no saved")
    w("  box, and the model is then unprotected for the next task. It happened in none of the 1,640 box")
    w("  searches of the committed baseline (b) runs (`lid_reproduction/NOTES.md`).")
    w("- **Floors certify accuracy on the audit-pool (training-file) distribution, not the test file.** On the")
    w("  MNIST benchmarks a classifier tells pool rows from test rows slightly better than chance (the")
    w("  section before part 1).")
    w("- **Small scale.** Three benchmarks, one architecture (an MLP, also on CIFAR), five dev seeds.\n")
    return out


def heldout_records():
    """The result files of the held-out run, by benchmark and arm: 9 runner calls of 20 seeds."""
    out = {}
    for b in ALL:
        a = S.HELDOUT_A[1][b]
        whats = {"variant": os.path.join("runs", S.frozen_run(S.FROZEN, b)),
                 "a": os.path.join("baseline_r3", f"a{a}") if b in B else os.path.join("runs", S.CIFAR_A_RUN.format(a=a)),
                 "control": os.path.join("control", S.CONTROL_RUN[b])}
        for arm, what in whats.items():
            recs = S.load_dir(os.path.join(HELD, what, b), S.HELDOUT_SEEDS)
            assert recs is not None, f"held-out records missing: {what}/{b}"
            out[(b, arm)] = recs
    return out


def heldout_section(add):
    """The lock and the held-out result (LOG.md, notes N21 and N22). Returns the lines and the
    verdict sentence. Every number is from heldout/summary_heldout.json, the held-out records,
    the lock file, logs/19_heldout_run.log or logs/20_check_heldout.txt. Stops if they disagree."""
    summ = json.load(open(os.path.join(HELD, "summary_heldout.json")))
    # the committed summary is what the scoring code gives for the records and the lock file as they are now
    assert json.loads(json.dumps({"frozen": S.FROZEN, **S.heldout_scores(HELD, S.FROZEN)})) == summ, "summary_heldout.json is stale"
    r1 = summ["rule1"]
    assert summ["complete"] is True and summ["claims"] == [1] and summ["rule2"] is None and summ["baseline_b_used"] is False
    assert tuple(S.PREREGISTERED_CLAIMS) == (1,) and not REPRODUCED
    two = list(B)
    met = all(r1["margins"][b]["over_a"] >= S.MARGIN for b in two)
    valid = all(r1["bad_runs"][b] <= S.MAX_BAD_RUNS for b in two)
    assert met is r1["margin_met"] and valid is r1["valid"] and (met and valid) is r1["holds"]
    verdict = "Claim 1 holds on held-out." if r1["holds"] else "Claim 1 does not hold on held-out."

    # the lock file: locked, and the approved draft with its status line changed and nothing else
    lock_text, draft_text = open(LOCK).read(), open(DRAFT).read()
    lock_sha = run_round4.file_sha256(LOCK)
    assert run_round4.is_locked(LOCK) and not run_round4.is_locked(DRAFT)
    assert draft_text.count("\nSTATUS: DRAFT\n") == 1 and draft_text.replace("\nSTATUS: DRAFT\n", "\nSTATUS: LOCKED\n") == lock_text
    lines = lock_text.splitlines()
    title = lines[0]
    assert title.startswith("# ") and "DRAFT, not locked" in title and lines[2] == "STATUS: LOCKED"
    assert lines[4].startswith("This is a draft for the owner. It is not the lock file and nothing here has been run on")
    assert run_round4.file_sha256(os.path.join(CONTINUAL, "summarize_round4.py")) in lock_text, "the scoring code is not the locked one"
    assert S.FROZEN_CODE_SHA256 in lock_text and S.FROZEN_CODE_SHA256 == run_round4.code_sha256()

    # the records: one revision, the frozen code, this lock file, no error, no violation, nothing over a budget
    recs = heldout_records()
    flat = [r for rs in recs.values() for r in rs]
    revs = {r["git_rev"] for r in flat}
    assert len(flat) == 9 * len(S.HELDOUT_SEEDS) and len(revs) == 1
    rev = revs.pop()
    assert all(r["prereg_sha256"] == lock_sha and r["code_sha256"] == S.FROZEN_CODE_SHA256 and r["heldout"] is True
               and r["over_budget"] is False and "error" not in r and "disjointness_violation" not in r for r in flat)
    violations = sum(r["arm_extra"]["disjointness"]["violations"] for (b, arm), rs in recs.items() if arm != "control" for r in rs)
    assert violations == 0
    assert sum(len(fs) for _, _, fs in os.walk(HELD)) == len(flat) + 2, "heldout/ holds the records and the scoring call's two files"
    # that revision is the lock commit: it changes one line of the lock file and nothing else
    repo = os.path.dirname(CONTINUAL)
    numstat = subprocess.run(["git", "show", "--numstat", "--format=", rev], cwd=repo, capture_output=True, text=True, check=True).stdout.split()
    assert numstat == ["1", "1", "continual/" + run_round4.LOCK_FILE], numstat
    at_lock = subprocess.run(["git", "show", f"{rev}:continual/{run_round4.LOCK_FILE}"], cwd=repo, capture_output=True, check=True).stdout
    assert hashlib.sha256(at_lock).hexdigest() == lock_sha

    # the console log of the one run
    log = open(os.path.join(HERE, "19_heldout_run.log")).read().splitlines()
    assert log[0].startswith("start ") and log[1] == rev and log[-2] == "exit 0" and log[-1].startswith("end ")
    assert len(log) == len(flat) + 4
    t0, t1 = (datetime.datetime.strptime(x.split()[1], "%Y-%m-%dT%H:%M:%SZ") for x in (log[0], log[-1]))
    minutes = round((t1 - t0).total_seconds() / 60)

    # the independent check
    check = open(os.path.join(HERE, "20_check_heldout.txt")).read()
    assert "problems: 0\n" in check and f"records read: {len(flat)}; git revisions in them: ['{rev}']" in check and lock_sha in check
    assert f"claim 1 by my recomputation: {'holds' if r1['holds'] else 'does not hold'};" in check
    agree = re.search(r"largest difference between my recomputation and summary_heldout\.json: (\S+)", check).group(1)
    assert float(agree) < 1e-9

    # seed by seed, descriptive: the variant's F1 minus baseline (a)'s, same seed
    seedwise = {}
    for b in ALL:
        a = S.HELDOUT_A[1][b]
        v = [S.score_run(r, S.FROZEN["bound1"], S.FROZEN["bound2"])["F1"] for r in recs[(b, "variant")]]
        ba = [(S.score_r3(r, a) if b in B else S.score_run(r, "cp", "pooled_cp"))["F1"] for r in recs[(b, "a")]]
        d = 100 * (np.array(v) - np.array(ba))
        assert abs(d.mean() - r1["margins"][b]["over_a"]) < 1e-9
        seedwise[b] = {"se": float(d.std(ddof=1) / math.sqrt(len(d))), "min": float(d.min()), "max": float(d.max()),
                       "n_met": int((d >= S.MARGIN).sum()), "n": len(d)}
    reuse = {b: (sum(r["audit_examples_whose_image_was_trained_in_another_task"] for r in recs[(b, "variant")]),
                 sum(r["arm_extra"]["audit_examples_total"] for r in recs[(b, "variant")])) for b in ALL}
    assert all(reuse[b][0] == 0 for b in ALL if b != "permuted")
    n = len(S.HELDOUT_SEEDS)
    cifar = "split_cifar10"
    bm = summ["benchmarks"]

    out = []
    w = out.append
    w("# The held-out result (2026-12-09)\n")
    w("This section was added after the lock and the held-out run. Full record: `LOG.md`, notes N21 and")
    w("N22. Everything after this section is the dev record as it stood before the lock. Its numbers are")
    w("unchanged. A few sentences in it said that the held-out run had not been done; they now point here.\n")
    w("## The lock\n")
    w("- **Lock file:** `continual/PREREG_R4.md`. It is `PREREG_DRAFT.md` as the owner approved it, with one")
    w("  line changed: `STATUS: DRAFT` became `STATUS: LOCKED`. That change is a commit of its own, the lock")
    w(f"  commit `{rev}`.")
    w(f"- **SHA-256 of the lock file:** `{lock_sha}`.")
    w("- **How the lock file reads.** The locked file's title line and opening paragraph still read as a draft.")
    w(f"  The title line is \"{title[2:]}\". The opening paragraph says that the file is a")
    w("  draft and that nothing in it has been run on held-out seeds. They were left as they were: the")
    w("  owner asked that the lock change the status line alone, and that nothing in the file change after")
    w("  the lock. **The status line and the SHA-256 are authoritative.** The status line is `STATUS: LOCKED`,")
    w("  and the runner reads that line and nothing else. Every held-out record stores the SHA-256, and the")
    w("  scoring gives no verdict if the file no longer has it.")
    w("- `PREREG_DRAFT.md` is unchanged and still says `STATUS: DRAFT`.\n")
    w("## The run\n")
    w(f"- `heldout_commands.sh` was run once, as written, at the lock commit: seeds {S.HELDOUT_SEEDS[0]} to {S.HELDOUT_SEEDS[-1]}, 9 runner calls")
    w("  and one scoring call.")
    w(f"- It started at {t0:%Y-%m-%d %H:%M:%S} UTC and ended at {t1:%Y-%m-%d %H:%M:%S} UTC, {minutes // 60} h {minutes % 60} min, with exit code 0")
    w("  (`logs/19_heldout_run.log`).")
    w(f"- It wrote {len(flat)} result files. None is an error record. The disjointness assertion was on in every run")
    w(f"  and recorded {violations} violations. No run is over a budget.")
    w(f"- Every record stores the lock commit, the frozen code hash `{S.FROZEN_CODE_SHA256[:8]}` and the lock file's SHA-256.")
    w("- No run was repeated. The result was not scored with another bound or another rule.\n")
    w("## Result, as the locked rule scores it\n")
    w("The rule (section 5 of the lock file): claim 1 holds on held-out if F1 of the frozen variant is at")
    w(f"least {S.MARGIN:.1f} points above F1 of baseline (a) on Split-MNIST and on Permuted-MNIST, and the validity check")
    w("passes on both. The validity check counts the runs in which a floor of the final system on an old")
    w(f"task is above that task's measured test accuracy. More than {S.MAX_BAD_RUNS} such runs of {n} on a benchmark fail it.")
    w(f"Means are over the {n} seeds and are compared unrounded.\n")
    w("| Benchmark | F1, frozen variant (seed range) | F1, baseline (a) (audit per task) | Margin | Margin, unrounded | Needed | "
      "Runs with a floor above test accuracy | Allowed | On this benchmark |")
    w("|---|---|---|---|---|---|---|---|---|")
    for b in ALL:
        c, m, pb = bm[b], r1["margins"][b]["over_a"], r1["per_benchmark"][b]
        assert list(r1["margins"][b]) == ["over_a"]
        assert pb["margin_met"] is (m >= S.MARGIN) and pb["valid"] is (r1["bad_runs"][b] <= S.MAX_BAD_RUNS)
        w(f"| {ALL[b]}{'' if b in B else ' (secondary)'} | {p(c['frozen']['F1'])} ({p(c['frozen']['F1_range'][0])} to {p(c['frozen']['F1_range'][1])}) | "
          f"{p(c['a_claim1']['F1'])} ({c['a_claim1']['audit_per_task']}) | {sgn(m)} | {m!r} | {S.MARGIN:.1f} | {r1['bad_runs'][b]} of {n} | "
          f"{S.MAX_BAD_RUNS} of {n} | margin {word(pb['margin_met'])}, check {'passed' if pb['valid'] else 'failed'} |")
    w("")
    w(f"- Margin of at least {S.MARGIN:.1f} points on Split-MNIST and Permuted-MNIST: **{'yes' if met else 'no'}**.")
    w(f"- Validity check on both: **{'passed' if valid else 'failed'}**.")
    w(f"- **{verdict}** Split-MNIST and Permuted-MNIST decide it.")
    pc = r1["per_benchmark"][cifar]
    w(f"- **Split CIFAR-10 is secondary and decides nothing.** The same rule there is {word(pc['holds'])}: margin {sgn(r1['margins'][cifar]['over_a'])},")
    w(f"  {r1['bad_runs'][cifar]} of {n} runs with a floor above test accuracy.")
    w("- Baseline (a)'s own runs with a floor above test accuracy: "
      + ", ".join(f"{ALL[b]} {bm[b]['a_claim1']['runs_with_floor_above_test']} of {n}" for b in ALL) + ".")
    w("  They are printed. The validity check is on the frozen variant, whose certificate is the claim.\n")
    w("## Seed by seed (descriptive)\n")
    w("The locked rule compares the two means and nothing else. The figures below only describe the")
    w(f"{n} seeds. The margin of a seed is the variant's F1 minus baseline (a)'s F1 on that seed.\n")
    w(f"| Benchmark | Mean margin | Standard error | Smallest | Largest | Seeds at or above {S.MARGIN:.1f} | Margin on dev (seeds 0 to 4), for comparison |")
    w("|---|---|---|---|---|---|---|")
    for b in ALL:
        sw = seedwise[b]
        w(f"| {ALL[b]} | {sgn(r1['margins'][b]['over_a'])} | {sw['se']:.2f} | {sgn(sw['min'])} | {sgn(sw['max'])} | {sw['n_met']} of {sw['n']} | "
          f"{sgn(add[b]['margin1']['mean'])} |")
    w("")
    w("## Accuracy, wall time and the cost of certification\n")
    w(f"Accuracy is in points. Wall seconds are per run, means over the {n} seeds, and cover training, audits")
    w("and test-set inference. The cost of certification is the control's accuracy minus the variant's. It")
    w("decides nothing.\n")
    w("| Benchmark | Frozen variant: accuracy, all tasks / wall s | Baseline (a): accuracy, all tasks / wall s | Control: accuracy, all tasks / wall s | "
      "Test accuracy, old tasks: variant / (a) / control | Cost: all tasks / old tasks |")
    w("|---|---|---|---|---|---|")
    for b in ALL:
        c, k = bm[b], summ["cost"][b]
        assert abs(k["acc"] - 100 * (c["control"]["acc"] - c["frozen"]["acc"])) < 1e-9
        w(f"| {ALL[b]} | {p(c['frozen']['acc'])} / {c['frozen']['wall']:.0f} | {p(c['a_claim1']['acc'])} / {c['a_claim1']['wall']:.0f} | "
          f"{p(c['control']['acc'])} / {c['control']['wall']:.0f} | {p(c['frozen']['test_old'])} / {p(c['a_claim1']['test_old'])} / {p(c['control']['test_old'])} | "
          f"{sgn(k['acc'])} / {sgn(k['test_old'])} |")
    w("")
    w("The control is uncertified 1-bit replay. It certifies nothing and is not a baseline in the rule.\n")
    w("## What the result is, and what it is not\n")
    w("- **Floors certify accuracy on the audit-pool (training-file) distribution, not the test file.** The")
    w("  audit pool is held back from the training file. The validity check compares each floor with")
    w("  measured test accuracy: that is a check across the two distributions, not what a floor certifies.")
    w("- **The comparison is with baseline (a), the project's own round-3 arm.** Baseline (b), the prior-art")
    w("  method `lid`, is NOT REPRODUCED (part 1, section D). It was not run on held-out seeds. No claim of")
    w("  beating it is made, and the variant is compared with no method from outside this project.")
    w(f"- **Permuted-MNIST reuses images.** {reuse['permuted'][0]:,} of {reuse['permuted'][1]:,} audit examples of the frozen variant's held-out")
    w("  runs there are images that another task trained on under a different pixel order. Audit examples")
    w("  are disjoint from training as (task, image) pairs, not as images. On Split-MNIST and Split")
    w("  CIFAR-10 the count is 0.")
    w(f"- **The audit pools and the test sets are those of the dev seeds.** A held-out seed draws new audit")
    w(f"  examples from the same pools and trains with new randomness. So the {n} runs are not {n} independent")
    w("  trials of the validity check.")
    w(f"- **On Split CIFAR-10 accuracy is low for every arm** (chance is 10.00), and the floors are low with it.")
    w(f"  Seed by seed, the margin there is at or above {S.MARGIN:.1f} on {seedwise[cifar]['n_met']} of {seedwise[cifar]['n']} seeds. It is secondary.")
    w("- **The floors refer to the 1-bit system**, not to a model on raw inputs.")
    w("- **The memory count leaves out optimiser state** and the lookup tables of the disjointness check, for")
    w("  every arm.")
    w("- **`lid.py` has an empty-box weakness, and it is not patched** (part 1, limitations).")
    w("- **Small scale**: three benchmarks, one architecture.\n")
    w("## Independent check\n")
    w("`logs/20_check_heldout.py` uses the standard library only and none of the round-4 code. It read all")
    w(f"{len(flat)} records, checked what each one stores, and recomputed F1, the margins and the validity counts with")
    w(f"its own Clopper-Pearson floor. It found 0 problems. Its numbers differ from `summary_heldout.json`")
    w(f"by at most {agree}. Output: `logs/20_check_heldout.txt`.\n")
    return out, {"verdict": verdict, "lock_text": lock_text, "lock_sha": lock_sha, "records": flat}


def check_owner_reason_after_lock(t14, add, cov):
    """What check_owner_reason of logs/14_build_prereg_draft.py checks, for the time after the
    lock. That function's last line says that no held-out folder exists: while the draft was
    being built, that was what "before any held-out run" rested on. It cannot hold now, and
    logs/14 is left as it was when it built the approved draft. Here the same facts are checked
    against the same files, and "before any held-out run" rests on this instead: the locked
    file holds the owner's words, and every held-out record names that file's hash."""
    reason = t14.OWNER_REASON
    assert S.SEEDS == [0, 1, 2, 3, 4] and "dev results (seeds 0-4)" in reason
    margins = [add[b]["margin2"] for b in S.BENCHMARKS]
    assert all(len(m["per_seed"]) == len(S.SEEDS) and m["met"] is False for m in margins), "rule 2 on the deciding benchmarks"
    named = "(" + " and ".join(f"{m['mean']:+.2f}" for m in margins) + f" vs {S.MARGIN:.2f} required)"
    assert named in reason, f"the result files give {named}"
    assert cov["passes"] is True and cov["smoke"] is False and cov["worst_miss_rate"]["claim2"] <= 0.05, "coverage of the claim-2 bound"
    lock_sha = run_round4.file_sha256(LOCK)
    assert run_round4.is_locked(LOCK) and " ".join(open(LOCK).read().split()).count(reason) == 2
    records = glob.glob(os.path.join(HELD, "*", "*", "*", "s[0-9]*.json"))
    assert len(records) == 9 * len(S.HELDOUT_SEEDS) and {json.load(open(f))["prereg_sha256"] for f in records} == {lock_sha}


def before_locking(add, ALL, B):
    """The checks of 2026-12-09 (LOG.md, note N16) and the owner's decision (note N17)."""
    cov = json.load(open(os.path.join(HERE, "17_bound_coverage.json")))
    avt = json.load(open(os.path.join(HERE, "18_audit_vs_test.json")))
    assert cov["passes"] and not cov["smoke"] and tuple(S.PREREGISTERED_CLAIMS) == (1,)
    # the owner's words of 2026-12-09 are kept in one place, the builder of the draft, and checked there
    spec = importlib.util.spec_from_file_location("t14", os.path.join(HERE, "14_build_prereg_draft.py"))
    t14 = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(t14)
    check_owner_reason_after_lock(t14, add, cov)
    ra, ch = avt["A"], cov["chance"]
    out = []
    w = out.append
    w("# Before locking: the checks and the owner's decision (2026-12-09)\n")
    w("In one dev run, Split CIFAR-10 seed 4, the claim-2 bound of the frozen variant was above the measured")
    w(f"old-task test accuracy: {100 * ra['f2']:.2f} against {100 * ra['test_old']:.2f}, a difference of {100 * (ra['f2'] - ra['test_old']):.3f} points. The owner asked")
    w("for a coverage test of the bound code and a comparison of audit and test data before locking. Both")
    w("scripts were committed before their runs (`05228d6`). Full record: `LOG.md`, note N16.\n")
    w(f"1. **The bound code passes a brute-force coverage test** (`logs/17_bound_coverage.txt`). Audit outcomes were")
    w(f"   simulated from known accuracies and put through the harness's own bound functions, in {cov['scenarios']} settings.")
    w("   A miss is a bound above the truth, and at most 5% of runs may miss. The largest observed share of misses")
    w(f"   was {100 * cov['worst_miss_rate']['claim1']:.2f}% for claim 1 (any floor of a run) and {100 * cov['worst_miss_rate']['claim2']:.2f}% for claim 2. "
      f"{cov['scenarios_passing']} of {cov['scenarios']} settings pass the rule fixed before the run.")
    w(f"2. **The dev run is what chance gives.** Its audit accuracy was {100 * (ra['audit_old'] - ra['test_old']):.2f} points above its test accuracy,")
    w(f"   {ra['z']:.2f} standard errors of that difference. Test accuracy is measured on a finite test set, so a correct")
    w(f"   bound can be above it. In the simulation this happens to the claim-2 bound in {100 * ch['claim2_cifar_like_per_run']:.1f}% of runs with")
    w(f"   CIFAR-like accuracies, so at least once in five runs with a chance of {100 * ch['claim2_at_least_one_of_5']:.0f}%.")
    w("3. **Audit pool against test set** (`logs/18_audit_vs_test.txt`). By the rule fixed before the run, a")
    w("   difference in distribution is "
      + "; ".join(f"{'detected' if avt['CD'][b]['detected'] else 'not detected'} on {ALL[b]}" for b in ALL) + ".")
    w("   On the MNIST benchmarks a classifier tells pool rows from test rows with "
      + " and ".join(f"{100 * avt['CD'][b]['D']['1-bit']['mean']:.1f}%" for b in B) + " accuracy on 1-bit inputs,")
    w("   where 50% is chance. A reference model is not more accurate on the pool than on the test set on any")
    w("   benchmark: the gaps are "
      + ", ".join(f"{100 * avt['CD'][b]['C']['1-bit']['mean_gap']:+.2f} points on {ALL[b]}" for b in ALL) + ", all within noise.\n")
    w("**The owner's decision, made before any held-out run:**\n")
    w("- **Only claim 1 is preregistered.** The reason, in the owner's words (`LOG.md`, note N19):")
    out.extend(t14.wrapped("  ", '"' + t14.OWNER_REASON + '"', "  "))
    w("  The two numbers are F2 minus baseline (a) on " + " and on ".join(ALL[b] for b in B) + ", in points.")
    w("  The held-out scoring now computes nothing for claim 2.")
    w("- **Split-MNIST and Permuted-MNIST decide claim 1.** Split CIFAR-10 is reported as secondary.")
    w("- **`lid.py` is not patched.** Its empty-box weakness and the non-reproduced baseline (b) are listed as")
    w("  limitations.\n")
    w("Everything below is the dev record, with both claims, as it was measured. It is kept unchanged.\n")
    return out


def main():
    f = json.load(open(os.path.join(ROOT4, "summary_round4.json")))
    out, t_table, walls, facts = part_one(f)
    out += reproduction_section()
    out += part_one_end(f, t_table, facts)
    w = out.append
    w("# Part 2. Round 4 up to attempt 5, as reported before addendum 1\n")
    w("This part is the report as it stood at commit `28037c9`. Its numbers have not changed. Three things")
    w("in it are out of date and are marked: the frozen variant is now attempt 6, its uncharged bytes are")
    w("now charged, and baseline (b) carries the result of its reproduction check. After the lock two")
    w("sentences in it were brought up to date: the one that said the held-out run had not been done, and")
    w("the one that said the draft still listed open points.\n")
    w("\n".join(old_body(f)))
    w("")
    w("# Not done\n")
    w("- Claim 2 was not preregistered and was not scored on held-out. Baseline (b) was not run on")
    w("  held-out seeds.")
    w("- No held-out seed was used for anything but the one run reported at the top. No run was")
    w("  repeated, and the result was not scored with another bound or another rule.")
    w("- Direction 4 as written (replay plus distillation) was not tried. Neither were other audit sizes")
    w("  or other reductions. Rule 2 would need a learner that forgets less.")
    w("- Nothing was tuned for Split CIFAR-10, and no convolutional model was tried there.")
    w("- Nothing was merged. `ROADMAP.md` and `docs/PAPER_OUTLINE.md` were not edited.\n")
    w("# Files\n")
    w("| File | What it is |")
    w("|---|---|")
    w("| `DECLARATION.md` | Metric, budget, seeds, baselines, rules, stop and held-out protocol, fixed first |")
    w("| `DECLARATION_ADDENDUM_1.md` | Charged memory, the control, Split CIFAR-10 and the reproduction check, fixed before their runs |")
    w("| `LOG.md` | Notes, one entry per attempt (six), the stop, the freezes, the lock (N21) and the held-out result (N22) |")
    w("| `SUMMARY.md`, `summary_round4.json` | Every dev number, from `summarize_round4.py` |")
    w("| `PREREG_DRAFT.md`, `heldout_commands.sh` | The draft the owner approved (claim 1 only, still marked DRAFT) and the held-out commands, run once |")
    w("| `../../PREREG_R4.md` | The lock file: the approved draft with its status line set to `STATUS: LOCKED` |")
    w("| `heldout/` | One JSON per held-out run, and `summary_heldout.json` and `SUMMARY_HELDOUT.md` from the scoring call |")
    w("| `runs/`, `control/`, `baseline_lid/`, `timing/`, `timing_addendum/` | One JSON per run |")
    w("| `lid_reproduction/` | The reproduction check of baseline (b): notes, runs, the paper's values |")
    w("| `logs/` | The scripts that produced the runs and their output, with the coverage test (17), the audit-versus-test checks (18), "
      "the console log of the held-out run (19) and the independent check of its records (20) |")
    w("| `../../LID_NOTES.md` | How the prior-art baseline was built |")
    w("")
    with open(os.path.join(ROOT4, "REPORT.md"), "w") as fh:
        fh.write("\n".join(out))
    print("wrote REPORT.md")


if __name__ == "__main__":
    main()
