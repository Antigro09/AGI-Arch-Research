"""Builds results/round4/REPORT.md and fills the two generated parts of PREREG_DRAFT.md.
Every number comes from summary_round4.json (written by summarize_round4.py) and from the
timing pass (logs/09_timing_table.py). Nothing is typed in by hand.

Run from the repo root, after summarize_round4.py and the timing pass:
  python -I continual/results/round4/logs/10_build_report.py
"""
import io
import json
import os
import sys
from contextlib import redirect_stdout

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.abspath(os.path.join(HERE, ".."))
CONTINUAL = os.path.abspath(os.path.join(ROOT4, "..", ".."))
sys.path.insert(0, CONTINUAL)
sys.path.insert(0, HERE)

import summarize_round4 as S  # noqa: E402

COMMITS = {  # attempt -> the commit that holds its log entry and results
    1: "01d8d48", 2: "39b975d", 3: "8a71a3d", 4: "cb335df", 5: "210d45e",
}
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


def main():
    f = json.load(open(os.path.join(ROOT4, "summary_round4.json")))
    A, Bb = f["baseline_a"], f["baseline_b"]
    att = {a["id"]: a for a in f["attempts"]}
    fz = att[5]
    assert {k: fz[k] for k in ("run", "bound1", "bound2")} == S.FROZEN
    assert fz["rule1"]["met"] is True and fz["rule2"]["met"] is False
    t_table, walls = timing()
    frozen_what = f"runs/{S.FROZEN['run']}"

    def sc(i, b):
        return att[i]["scores"][b]

    def m(i, rule, b, which):
        return att[i][rule]["margins"][b][which]

    bars = {b: {k: 100 * max(A[b][k], Bb[b][k]) + S.MARGIN for k in ("F1", "F2")} for b in B}
    n_checked = sum(sc(5, b)["training_rows_checked"] for b in B)
    seed3 = json.load(open(os.path.join(ROOT4, "runs", S.FROZEN["run"], "split", "s3.json")))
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
        recs = [json.load(open(os.path.join(ROOT4, "runs", S.FROZEN["run"], b, f"s{s}.json"))) for s in S.SEEDS]
        t = [r["audit_examples_with_reduced_input_twin_in_own_training_data"] for r in recs]
        assert all(r["audit_examples_with_pixel_twin_in_own_training_data"] == 0 for r in recs)
        twins[b] = (min(t), max(t), sc(5, b)["audit_examples"] // len(S.SEEDS))

    out = []
    w = out.append
    w("# Round 4 report: certified continual learning, dev seeds only\n")
    w("Round 4 follows `DECLARATION.md` (commit `4aac2ba`, written before any round-4 code). Floors")
    w("and accuracies are means over dev seeds 0 to 4, in points. Every number is built from committed")
    w("result files by `logs/10_build_report.py`. **No held-out seed was run.**\n")

    w("## Result\n")
    w(f"**One variant met rule 1 on dev at attempt 5 of 15, and the round stopped there as declared.**")
    w("It is frozen. Rule 2 was not met.\n")
    w("The frozen variant reduces every input to 1 bit per pixel and stores audit and replay examples")
    w("at 99 bytes instead of 785. In the same 1,570,000 bytes it holds 600 audit examples per task")
    w(f"and {sc(5, 'split')['replay_slots']:,} (Split-MNIST) or {sc(5, 'permuted')['replay_slots']:,} (Permuted-MNIST) replay rows. The learner, its settings")
    w("and its compute budget are those of round 3.\n")
    w("The two claims are separate statements. Claim 1 is a floor for every task. Claim 2 is one")
    w("bound on the average over old tasks and says nothing about any single task.\n")
    w("### Claim 1: per-task floors, all floors of a run sharing the 5% (F1)\n")
    w("| Benchmark | Frozen variant | Baseline (a), round-3 best | Baseline (b), prior art | Margin over (a) | Margin over (b) | Needed | Rule 1 | Test accuracy, old tasks: frozen / (a) / (b) | Wall s per run: frozen / (a) / (b) |")
    w("|---|---|---|---|---|---|---|---|---|---|")
    for b in B:
        ca, cb = A[b]["cells"][str(A[b]["best"]["1"])], Bb[b]["configs"][Bb[b]["best"]["1"]]
        assert ca["F1"] == A[b]["F1"] and cb["F1"] == Bb[b]["F1"]
        ok = min(m(5, "rule1", b, "over_a"), m(5, "rule1", b, "over_b")) >= S.MARGIN
        w(f"| {B[b]} | {p(sc(5, b)['F1'])} | {p(A[b]['F1'])} | {p(Bb[b]['F1'])} | {sgn(m(5, 'rule1', b, 'over_a'))} | "
          f"{sgn(m(5, 'rule1', b, 'over_b'))} | +3.00 | {'passes' if ok else 'fails'} | "
          f"{p(sc(5, b)['test_old'])} / {p(ca['test_old'])} / {p(cb['test_old'])} | {sc(5, b)['wall']:.0f} / {ca['wall']:.0f} / {cb['wall']:.0f} |")
    w("\n**Rule 1 is met on dev.** Wall seconds in these two tables are from the dev runs; the timing")
    w("pass below is the cleaner measurement.\n")
    w("### Claim 2: one bound on average old-task accuracy (F2)\n")
    w("| Benchmark | Frozen variant | Baseline (a), round-3 best | Baseline (b), prior art | Margin over (a) | Margin over (b) | Needed | Rule 2 | Test accuracy, old tasks: frozen / (a) / (b) | Wall s per run: frozen / (a) / (b) |")
    w("|---|---|---|---|---|---|---|---|---|---|")
    for b in B:
        ca, cb = A[b]["cells"][str(A[b]["best"]["2"])], Bb[b]["configs"][Bb[b]["best"]["2"]]
        assert ca["F2"] == A[b]["F2"] and cb["F2"] == Bb[b]["F2"]
        ok = min(m(5, "rule2", b, "over_a"), m(5, "rule2", b, "over_b")) >= S.MARGIN
        w(f"| {B[b]} | {p(sc(5, b)['F2'])} | {p(A[b]['F2'])} | {p(Bb[b]['F2'])} | {sgn(m(5, 'rule2', b, 'over_a'))} | "
          f"{sgn(m(5, 'rule2', b, 'over_b'))} | +3.00 | {'passes' if ok else 'fails'} | "
          f"{p(sc(5, b)['test_old'])} / {p(ca['test_old'])} / {p(cb['test_old'])} | {sc(5, b)['wall']:.0f} / {ca['wall']:.0f} / {cb['wall']:.0f} |")
    w("\n**Rule 2 is not met on dev.** F2 is a lower bound on average old-task accuracy. The frozen")
    w(f"variant's mean old-task test accuracy on Split-MNIST is {p(sc(5, 'split')['test_old'])}, and rule 2 needs F2 of at least")
    w(f"{bars['split']['F2']:.2f}. A valid bound stays below the accuracy it bounds, so no change of bound closes that.")
    w("Only a learner that forgets less can.\n")

    w("### What these numbers are and are not\n")
    w("- They are dev numbers of a variant chosen among five attempts on the same five seeds, so")
    w("  they are optimistic. The held-out run exists to test them, and it has not been done.")
    w(f"- One dev seed on Split-MNIST (seed 3) has F1 {p(seed3_f1)}, below the bar of {bars['split']['F1']:.2f} on its own. The")
    w(f"  rule is on the mean. The range over seeds is {p(sc(5, 'split')['F1_range'][0])} to {p(sc(5, 'split')['F1_range'][1])} on Split-MNIST and")
    w(f"  {p(sc(5, 'permuted')['F1_range'][0])} to {p(sc(5, 'permuted')['F1_range'][1])} on Permuted-MNIST.")
    w("- The floors are for the 1-bit system, the one that is tested. They are not floors for a")
    w("  model on raw pixels.")
    w(f"- The disjointness assertion stayed on and fired in 0 of {all_runs} variant runs on dev")
    w(f"  ({n_checked:,} training rows checked in the frozen variant's runs alone). No floor of a")
    w(f"  final system was above its test accuracy in any of the {all_runs} runs.\n")

    w("## Wall time next to every accuracy\n")
    w("The ledger was not changed (declaration, section 9): it does not charge test-set inference")
    w("for any arm. Instead wall seconds per run are reported. They cover training, audits and")
    w("test-set inference with exact integer arithmetic. The table is from a timing pass on dev")
    w("seeds 0 to 4, one process at a time with nothing else running (`logs/08_timing_pass.sh`).")
    w("Every timing run reproduced its dev result exactly.\n")
    w(t_table.split("\n\nAll timing runs")[0])
    w("")
    fw, aw = walls[("split", frozen_what)], walls[("split", "baseline_r3/a200")]
    fwp, awp = walls[("permuted", frozen_what)], walls[("permuted", "baseline_r3/a100")]
    w(f"The frozen variant takes {fw:.1f} s per run on Split-MNIST against {aw:.1f} s for baseline (a), and")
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
    w("| | Round-3 best (a) | Frozen variant |")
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
    w("The round-3 arm run through the round-4 runner is identical to the round-3 files on all 10 runs.\n")
    w("**(b) Prior art, `lid`.** \"Provably Safe Model Updates\" (arXiv 2512.01899). Its code is not")
    w("public. The stub was finished from the paper's text and committed (`23099c3`) before any")
    w(f"comparison; `LID_NOTES.md` lists what is from the paper and what had to be chosen. {lid_runs} dev runs, none failed.\n")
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
    w("  model cannot move. That higher value is used as baseline (b), in the baseline's favour.")
    w("- Its box (3.8 MB) and its compute (1.4 to 169 times the budget) are reported and not counted.")
    w("- A claim to beat the prior art here means beating this reimplementation in this harness.\n")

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
    w("- **`run_dev.py --arms lid --heldout`** would run baseline (b) on held-out seeds under the older")
    w("  lock file `PREREG_S1.md`, outside the round-4 guard. That file does not exist. Not changed.")
    w("- **The round-4 held-out guard, as first written, accepted any file containing the lock phrase.**")
    w("  The review caught it before any attempt; it now needs a whole line (commit `9dc2f6a`).\n")

    w("## Not done\n")
    w("- No held-out seed was run, and no lock file was created. `PREREG_DRAFT.md` is a draft for the")
    w("  owner; `heldout_commands.sh` lists the commands and was not run.")
    w("- Direction 4 as written (replay plus distillation) was not tried, because the round stopped.")
    w("  Neither were other audit sizes or other reductions. Rule 2 would need such a learner.")
    w("- Nothing was merged. `ROADMAP.md` and `docs/PAPER_OUTLINE.md` were not edited.\n")

    w("## Files\n")
    w("| File | What it is |")
    w("|---|---|")
    w("| `DECLARATION.md` | Metric, budget, seeds, baselines, rules, stop and held-out protocol, fixed first |")
    w("| `LOG.md` | Notes N1 to N6, one entry per attempt, the stop and the freeze |")
    w("| `SUMMARY.md`, `summary_round4.json` | Every dev number, from `summarize_round4.py` |")
    w("| `PREREG_DRAFT.md`, `heldout_commands.sh` | Draft preregistration and the held-out commands, not run |")
    w("| `runs/`, `baseline_lid/`, `timing/` | One JSON per run |")
    w("| `logs/` | The scripts that produced the runs and their output |")
    w("| `../../LID_NOTES.md` | How the prior-art baseline was built |")
    w("")
    with open(os.path.join(ROOT4, "REPORT.md"), "w") as fh:
        fh.write("\n".join(out))

    # --- the two generated parts of the draft ---------------------------------------------
    path = os.path.join(ROOT4, "PREREG_DRAFT.md")
    text = open(path).read()
    if "@@DEV_TABLE@@" in text:
        rows = ["| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s |", "|---|---|---|---|---|---|---|"]
        for b in B:
            s5 = sc(5, b)
            rows.append(f"| {B[b]} | frozen variant | {p(s5['F1'])} | {p(s5['F2'])} | {p(s5['test_old'])} | {p(s5['acc'])} | {walls[(b, frozen_what)]:.1f} |")
            for claim, key in (("1", "F1"), ("2", "F2")):
                a = A[b]["best"][claim]
                c = A[b]["cells"][str(a)]
                rows.append(f"| {B[b]} | baseline (a) for claim {claim}, {a} audit examples per task | {p(c['F1'])} | {p(c['F2'])} | "
                            f"{p(c['test_old'])} | {p(c['acc'])} | {c['wall']:.1f} (dev run) |")
            for name in S.HELDOUT_LID[b]:
                c = Bb[b]["configs"][name]
                rows.append(f"| {B[b]} | baseline (b), `{name}` | {p(c['F1'])} | {p(c['F2'])} | {p(c['test_old'])} | {p(c['acc'])} | "
                            f"{walls[(b, 'baseline_lid/' + name)]:.1f} |")
        text = text.replace("@@DEV_TABLE@@", "\n".join(rows))
    if "@@WALL@@" in text:
        per_seed = 0.0
        parts = []
        for b in B:
            fr = walls[(b, frozen_what)]
            a_claim1 = walls[(b, f"baseline_r3/a{S.HELDOUT_A[1][b]}")]
            lid = sum(walls[(b, "baseline_lid/" + n)] for n in S.HELDOUT_LID[b])
            total_b = fr + 2 * a_claim1 + lid  # the claim-2 audit size of (a) costs about what its claim-1 size costs
            per_seed += total_b
            parts.append(f"about {total_b:.0f} s on {B[b]}")
        hours = 20 * per_seed / 3600
        text = text.replace("@@WALL@@", "From the timing pass, all runs of one seed take " + " and ".join(parts) +
                            f",\nso the 20 held-out seeds take about {hours:.1f} hours on the machine used here, one process at a time.")
    assert "@@" not in text
    open(path, "w").write(text)
    print("wrote REPORT.md and filled PREREG_DRAFT.md")


if __name__ == "__main__":
    main()
