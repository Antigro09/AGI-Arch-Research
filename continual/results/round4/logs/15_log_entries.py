"""Prints the entries of LOG.md that carry numbers of addendum 1, built from the committed
result files, so that no number in the log is copied by hand.

  python -I continual/results/round4/logs/15_log_entries.py repro   # the reproduction check
  python -I continual/results/round4/logs/15_log_entries.py runs    # attempt 6, control, CIFAR, timing
  python -I continual/results/round4/logs/15_log_entries.py checks N   # notes N16 and N17; N is the
                                                                       # number of tests that passed

The output was appended to ../LOG.md as it is. The log is never rewritten; if a number here
were ever to change, the change would go into the log as a new dated entry.
"""
import importlib.util
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.dirname(HERE)
CONTINUAL = os.path.dirname(os.path.dirname(ROOT4))
sys.path.insert(0, CONTINUAL)

import summarize_round4 as S  # noqa: E402

ALL = {b: S.ALL_BENCHMARKS[b][0] for b in S.ALL_BENCHMARKS}
CIFAR = "split_cifar10"


def p(x):
    return f"{100 * x:.2f}"


def rng(c, key):
    lo, hi = c[f"{key}_range"]
    return f"{p(c[key])} ({p(lo)} to {p(hi)})"


def word(met):
    return "met" if met else "not met"


def seeds(xs):
    return ", ".join(f"{x:+.2f}" for x in xs)


def repro():
    r = json.load(open(os.path.join(ROOT4, "lid_reproduction", "summary.json")))
    assert r["reproduced"] is False and S.BASELINE_B_REPRODUCED is False, "this note is written for a baseline that was not reproduced"
    spec = importlib.util.spec_from_file_location("lid_reproduction_summarize", os.path.join(ROOT4, "lid_reproduction", "summarize.py"))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    L = []
    w = L.append
    w("### N10. Reproduction check of baseline (b) against its paper's numbers (2026-12-08)\n")
    w("- **What.** Section D of the addendum. The check runs in the paper's own Split-MNIST setting")
    w("  (`lid_paper.py`, `run_lid_paper.py`), not in the harness, with the same box search as `lid.py`.")
    w("  It was made by a separate session of the same assistant. Plan, batches and findings were")
    w("  written to `lid_reproduction/NOTES.md` as the work went, each batch listed before it was run.")
    w("  The numbers below are scored from the run files by `lid_reproduction/summarize.py`, which uses")
    w("  none of the check's code. The check's own scorer gives the same means and the same verdict.")
    w("- **Verdict: baseline (b) is NOT REPRODUCED.** "
      f"Algorithm 1 (no buffer): {'reproduced' if r['algorithm_1_reproduced'] else 'not reproduced'}. "
      f"Algorithm 2 (small buffer): {'reproduced' if r['algorithm_2_reproduced'] else 'not reproduced'}.\n")
    L.extend(mod.lines(r))
    for line in r["notes"]:
        w(f"- {line}")
    w("- **Decision, as declared.** Baseline (b) is marked not reproduced in the report and the draft.")
    w("  No claim of beating it is made anywhere, on dev or on held-out. The rules are stated against")
    w("  baseline (a) alone. The dev numbers of note N4 and the margins \"over baseline (b)\" in attempts")
    w("  1 to 5 above stay as they were written. They are numbers of this reimplementation in the")
    w("  harness's setting, not of the paper's method, and from here on they support no claim.")
    w("- **On item 5 of the declared procedure** (\"a bug found in `lid.py` on the way is fixed\"): no bug")
    w("  was found, so nothing was fixed and no baseline (b) run was redone. The weak spot above is")
    w("  documented behaviour that no committed run met. Whether to patch it is left to the owner,")
    w("  because the owner asked that baselines be reported on, not changed.")
    w("- This does not show the paper's results are wrong. It shows that this reimplementation, with")
    w("  the choices tried, does not match them.")
    w(f"- **Compute.** The {r['wall']['all']['run_files']} run files of the check sum to {r['wall']['all']['hours']:.1f} hours of wall time, one thread per run")
    w(f"  (search {r['wall']['search']['hours']:.1f}, confirmation {r['wall']['confirm']['hours']:.1f}, trial runs and reruns {r['wall']['smoke']['hours'] + r['wall']['checks']['hours']:.1f}).")
    w("")
    return "\n".join(L)


def runs():
    f = json.load(open(os.path.join(ROOT4, "summary_round4.json")))
    add = f["addendum"]["benchmarks"]
    V = {b: add[b]["variant"] for b in ALL}
    att5 = [a for a in f["attempts"] if str(a["id"]) == "5"][0]["scores"]
    spec = importlib.util.spec_from_file_location("t13", os.path.join(HERE, "13_addendum_timing_table.py"))
    t13 = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(t13)
    walls = t13.walls()
    reruns = [src for _, _, _, _, _, src in t13.rows() if src.startswith("timing rerun")]
    reruns_same = all(src.endswith("yes") for src in reruns)
    revs = sorted({r[:7] for b in ALL for r in V[b]["git_rev"]})
    hashes = sorted({h for b in ALL for h in V[b]["code_sha256"]})
    assert hashes == [S.FROZEN_CODE_SHA256], hashes
    L = []
    w = L.append

    # ---- attempt 6
    w("### Attempt 6. Attempt 5's variant with the outcome log and the ids charged (addendum 1, section A)\n")
    w("- **Idea.** Not a new idea: the owner's instruction. The variant of attempt 5, with every stored")
    w("  byte charged to the same budget: 4 id bytes per stored example (audit and replay), 1 bit per")
    w("  audit example and floor for the outcome log, 2 bytes per floor for its count. The arm holds")
    w("  exactly these bytes. Replay slots: "
      + ", ".join(f"{V[b]['replay_slots']:,} on {ALL[b]}" for b in S.BENCHMARKS) + " (attempt 5: 12,858 and 9,858).")
    w("  Nothing else changed and nothing was tuned. It counts as an attempt because a variant with")
    w("  fewer replay slots is a different variant.")
    w(f"- **Run.** `{S.FROZEN['run']}`, 10 runs under commit `{', '.join(revs)}`, code hash `{S.FROZEN_CODE_SHA256[:8]}`, one process")
    w("  at a time. Script and log: `logs/11_addendum_dev_runs.*`.")
    w("- **Dev numbers.** Baseline (a) is the round-3 arm at its dev-best audit size for the claim.\n")
    w("| Benchmark | Audit per task | Replay slots | Bytes charged of 1,570,000 | F1 (range over seeds) | F1 minus baseline (a) (standard error) | F2 (range over seeds) | F2 minus baseline (a) (standard error) | Test accuracy, old tasks | Accuracy, all tasks | Wall s |")
    w("|---|---|---|---|---|---|---|---|---|---|---|")
    for b in S.BENCHMARKS:
        v, m1, m2 = V[b], add[b]["margin1"], add[b]["margin2"]
        w(f"| {ALL[b]} | {v['audit_per_task']} | {v['replay_slots']:,} | {v['bytes']['total']:,} | {rng(v, 'F1')} | {m1['mean']:+.2f} ({m1['se']:.2f}) | "
          f"{rng(v, 'F2')} | {m2['mean']:+.2f} ({m2['se']:.2f}) | {p(v['test_old'])} | {p(v['acc'])} | {v['wall']:.0f} |")
    w("")
    for c in (1, 2):
        ms = {b: add[b][f"margin{c}"] for b in S.BENCHMARKS}
        both = all(ms[b]["met"] for b in S.BENCHMARKS)
        w(f"- **Rule {c} (claim {c}) against baseline (a): {word(both)}** on the two declared benchmarks. Margins: "
          + "; ".join(f"{ALL[b]} {ms[b]['mean']:+.2f} ({word(ms[b]['met'])}; per seed {seeds(ms[b]['per_seed'])})" for b in S.BENCHMARKS) + ".")
    w("- **Against attempt 5** (same variant, ids and log not charged): "
      + "; ".join(f"{ALL[b]} F1 {p(att5[b]['F1'])} then {p(V[b]['F1'])}, F2 {p(att5[b]['F2'])} then {p(V[b]['F2'])}, "
                  f"accuracy over all tasks {p(att5[b]['acc'])} then {p(V[b]['acc'])}" for b in S.BENCHMARKS) + ".")
    w("- **No comparison with baseline (b)** is made (note N10).")
    n = 5 * len(S.BENCHMARKS)
    w(f"- **Checks.** Disjointness assertion fired in 0 of {n} runs ("
      + f"{sum(V[b]['training_rows_checked'] for b in S.BENCHMARKS):,} training rows and "
      + f"{sum(V[b]['buffer_rows_checked'] for b in S.BENCHMARKS):,} buffer rows checked). Floors above test accuracy: "
      + ", ".join(f"{V[b]['runs_with_floor_above_test']} of 5 runs on {ALL[b]}" for b in S.BENCHMARKS) + ". F2 above mean old-task test accuracy: "
      + ", ".join(f"{V[b]['runs_with_f2_above_test']} of 5 on {ALL[b]}" for b in S.BENCHMARKS) + f". Over a budget: {sum(V[b]['over_budget'] for b in S.BENCHMARKS)} of {n}.")
    w("  Bytes held equal bytes charged for every item in every run (the arm fails a run otherwise).")
    w("- **Decision: this is the frozen variant, whatever its numbers.** The addendum fixed that before")
    w("  the run (section A). Attempts used: 6 of 15. No further attempt is made in this round.")
    w("- **Caveats.** Dev numbers, on the seeds the design was chosen on. Baseline (a) is not charged")
    w("  for its ids, which favours the baseline. The two lookup tables of the disjointness check and")
    w("  optimiser state are not charged for any arm.")
    w("")

    # ---- control
    w("### N12. The uncertified control (addendum 1, section B; not an attempt)\n")
    w("- **What.** The harness's replay learner on the same 1-bit inputs, every byte of the budget in")
    w("  replay rows, no audit examples, no ids, no log. It certifies nothing and is in no rule.")
    w("  Runs: `control/`, 5 per benchmark, same commit and code hash, in `logs/11_addendum_dev_runs.*`.")
    w("- **Cost of certification** (control minus variant, seed by seed, in points):\n")
    w("| Benchmark | Replay slots: control / variant | Accuracy, all tasks: control / variant | Cost (standard error) | Per seed | Accuracy, old tasks: control / variant | Cost (standard error) | Per seed | Wall s: control / variant |")
    w("|---|---|---|---|---|---|---|---|---|")
    for b in ALL:
        c, v, ca, co = add[b]["control"], V[b], add[b]["cost_acc"], add[b]["cost_test_old"]
        w(f"| {ALL[b]} | {c['replay_slots']:,} / {v['replay_slots']:,} | {p(c['acc'])} / {p(v['acc'])} | {ca['mean']:+.2f} ({ca['se']:.2f}) | {seeds(ca['per_seed'])} | "
          f"{p(c['test_old'])} / {p(v['test_old'])} | {co['mean']:+.2f} ({co['se']:.2f}) | {seeds(co['per_seed'])} | {c['wall']:.0f} / {v['wall']:.0f} |")
    w("")
    w("- The variant predicts with 12-bit integer inference, the control with the float model. The")
    w("  variant's own weights with the float forward pass score, over all tasks: "
      + "; ".join(f"{ALL[b]} {p(V[b]['acc_float'])} (integer {p(V[b]['acc'])})" for b in ALL) + ".")
    w("")

    # ---- CIFAR
    v, m1, m2 = V[CIFAR], add[CIFAR]["margin1"], add[CIFAR]["margin2"]
    w("### N13. Split CIFAR-10 (addendum 1, section C; one configuration, run once)\n")
    w("- **What.** Declared before it was run. Five tasks of two classes, MLP with 3,072 inputs, budget")
    w(f"  2000 x 3,073 bytes, every setting the MNIST one, nothing tuned. Variant `{S.FROZEN['run_cifar']}`:")
    w(f"  {v['replay_slots']:,} replay slots, {v['bytes']['total']:,} bytes charged. Baseline (a) there is the round-3 recipe on raw")
    w("  8-bit inputs at 50, 100 and 200 audit examples per task; the best of the three is taken for each claim.")
    w("- **Dev numbers.**\n")
    w("| What | Audit per task | Replay slots | F1 (range over seeds) | F2 (range over seeds) | Test accuracy, old tasks | Accuracy, all tasks | Wall s | Runs with a floor above test accuracy | Runs with F2 above test accuracy |")
    w("|---|---|---|---|---|---|---|---|---|---|")
    w(f"| frozen variant (attempt 6) | {v['audit_per_task']} | {v['replay_slots']:,} | {rng(v, 'F1')} | {rng(v, 'F2')} | {p(v['test_old'])} | {p(v['acc'])} | {v['wall']:.0f} | "
      f"{v['runs_with_floor_above_test']} of 5 | {v['runs_with_f2_above_test']} of 5 |")
    for a, c in add[CIFAR]["a_cells"].items():
        w(f"| baseline (a) recipe, {a} audit examples per task | {a} | {c['replay_slots']:,} | {rng(c, 'F1')} | {rng(c, 'F2')} | {p(c['test_old'])} | {p(c['acc'])} | {c['wall']:.0f} | "
          f"{c['runs_with_floor_above_test']} of 5 | {c['runs_with_f2_above_test']} of 5 |")
    c = add[CIFAR]["control"]
    w(f"| control: uncertified 1-bit replay | none | {c['replay_slots']:,} | none | none | {p(c['test_old'])} | {p(c['acc'])} | {c['wall']:.0f} | | |")
    w("")
    for k, m in ((1, m1), (2, m2)):
        a = add[CIFAR]["a"][str(k)]
        key = f"F{k}"
        w(f"- **Claim {k}: it {'helps' if m['met'] else 'hurts'}.** {key} {p(v[key])} against {p(a[key])} for baseline (a) at {a['audit_per_task']} audit examples per task. "
          f"Margin {m['mean']:+.2f} (standard error {m['se']:.2f}; per seed {seeds(m['per_seed'])}), needed +3.00: rule {k} is {word(m['met'])} on Split CIFAR-10.")
    w("- \"Helps\" means the rule is met on this benchmark too; \"hurts\" means it is not. Both are reported as they came out.")
    for k in (1, 2):
        three = all(add[b][f"margin{k}"]["met"] for b in ALL)
        two = all(add[b][f"margin{k}"]["met"] for b in S.BENCHMARKS)
        w(f"- Rule {k} against baseline (a) on dev: {word(two)} on the two declared benchmarks, {word(add[CIFAR][f'margin{k}']['met'])} on Split CIFAR-10, {word(three)} on all three.")
    w(f"- **Checks.** Disjointness assertion fired in 0 of 5 runs of the variant and 0 of 15 runs of baseline (a). Over a budget: "
      f"{v['over_budget'] + sum(x['over_budget'] for x in add[CIFAR]['a_cells'].values()) + c['over_budget']} of 25 runs.")
    w("- **No second configuration was run after seeing the result.** Baseline (b) was not run on CIFAR.")
    w("")

    # ---- timing
    w("### N14. Wall time: reruns of baseline (a) and where the seconds go (not an attempt)\n")
    w("- **What.** The dev runs of the addendum were made one process at a time, so their wall seconds are")
    w("  the reported ones. Baseline (a) on the two MNIST benchmarks was rerun the same way")
    w("  (`logs/12_addendum_timing_baseline_a.*`, results in `timing_addendum/`). "
      + (f"Each of the {len(reruns)} reruns gives the same" if reruns_same else "NOT every rerun gives the same"))
    w("  accuracies, units and audit counts as its committed round-3 file (`logs/13_addendum_timing_table.txt`).")
    w("- **Wall seconds per run** (mean over dev seeds): "
      + "; ".join(f"{ALL[b]}: variant {walls[(b, 'variant')]:.0f}, control {walls[(b, 'control')]:.0f}, baseline (a) "
                  + ", ".join(f"{walls[(b, k)]:.0f} ({k[1:]} audit examples per task)"
                              for (bb, k) in sorted(walls, key=lambda x: (x[0], x[1][0], int(x[1][1:]) if x[1][0] == "a" else 0)) if bb == b and k[0] == "a" and k[1:].isdigit())
                  for b in ALL) + ".")
    w("- **Where the seconds go.** The wall clock covers training, the audits, and the harness measuring test")
    w("  accuracy on every test set after every task. The audited arms are measured with integer inference,")
    w("  the control with the float model. One run of each on dev seed 0, timed in its parts")
    w("  (`logs/16_wall_breakdown.*`; each rerun gives the accuracy of its committed dev run):\n")
    w(open(os.path.join(HERE, "16_wall_breakdown.txt")).read().split("\n\n", 1)[1].strip())
    w("")
    w("- So the gap in wall seconds between the control and the variant is mostly the price of how test")
    w("  accuracy is measured, not the price of certifying.")
    w("")
    return "\n".join(L)


def checks():
    """Notes N16 (the diagnosis) and N17 (the owner's decision), from the two result files."""
    import run_round4
    cov = json.load(open(os.path.join(HERE, "17_bound_coverage.json")))
    avt = json.load(open(os.path.join(HERE, "18_audit_vs_test.json")))
    add = json.load(open(os.path.join(ROOT4, "summary_round4.json")))["addendum"]["benchmarks"]
    n_tests = int(sys.argv[2])
    assert cov["smoke"] is False and tuple(S.PREREGISTERED_CLAIMS) == (1,)
    ra, ch = avt["A"], cov["chance"]
    T5, T10 = "T = 5 (Split-MNIST, Split CIFAR-10)", "T = 10 (Permuted-MNIST)"
    c1, c2 = cov["claim1"], cov["claim2"]
    count = {k: sum(len(v["named"]) + len(v["random"]) for v in c.values()) for k, c in (("claim1", c1), ("claim2", c2))}
    assert count["claim1"] + count["claim2"] == cov["scenarios"]
    L = []
    w = L.append
    w("### N16. The CIFAR run with the claim-2 bound above its test accuracy: diagnosis (2026-12-09; not an attempt)\n")
    w("- **Asked by the owner before locking:** diagnose the run; test the bound code by brute-force Monte")
    w("  Carlo coverage for both claims; check whether audit and test sets differ in distribution; log it")
    w("  either way.")
    w("- **Declared first.** `logs/17_bound_coverage.py` and `logs/18_audit_vs_test.py` were committed as")
    w("  `05228d6` before their runs, with the pass rule and the reading rule written in the files. Before")
    w("  that commit each script was tried once in a small trial mode (1% of the simulated runs on another")
    w("  seed; one repetition on another seed). A trial writes no file, and no trial number is used here.")
    w("- **The run.** Split CIFAR-10, frozen variant, dev seed 4, from its committed record:\n")
    w("| Old task | Audit: correct of 600 | Audit accuracy | Test accuracy (2,000 test images) | Audit minus test, points |")
    w("|---|---|---|---|---|")
    for j in range(4):
        w(f"| {j + 1} | {ra['audit_correct'][j]} | {100 * ra['audit_correct'][j] / 600:.2f} | {100 * ra['test'][j]:.2f} | {100 * (ra['audit_correct'][j] / 600 - ra['test'][j]):+.2f} |")
    w("")
    w(f"  Old tasks together: audit accuracy {100 * ra['audit_old']:.2f} ({sum(ra['audit_correct'][:4])} of 2400), test accuracy {100 * ra['test_old']:.2f}")
    w(f"  (8,000 test images). The claim-2 bound is {100 * ra['f2']:.4f} and the measured test accuracy {100 * ra['test_old']:.4f}: the bound")
    w(f"  is above it by {100 * (ra['f2'] - ra['test_old']):.4f} points. The audit examples came out {100 * (ra['audit_old'] - ra['test_old']):.2f} points easier than the test")
    w(f"  set, which is {ra['z']:.2f} standard errors of that difference. No claim-1 floor of the run is above its")
    w("  task's test accuracy.")
    w("- **Coverage test of the bound code: PASSED** (`logs/17_bound_coverage.txt`, `.json`).")
    w("  - What: audit outcomes are simulated from known true accuracies, 600 per task, and put through the")
    w("    harness's own functions `task_floor` (claim 1) and `avg_pooled_cp` (claim 2) of `bounds_round4.py`.")
    w("    A miss is a bound above the true value. The claims allow misses in at most 5% of runs.")
    w(f"  - Settings: {cov['scenarios']} in all, for 5 tasks and for 10 tasks. Claim 2: {count['claim2']} patterns of old-task accuracy")
    w("    (equal accuracies from 0.02 to 0.97, the accuracies of this CIFAR run, tasks forgotten, one task")
    w(f"    carrying the mean, a mean below 1/n, and 80 random patterns). Claim 1: {count['claim1']} settings (five patterns")
    w("    of accuracy over time for each task count, each once with outcomes independent over time and once")
    w("    with the same examples reused over time, and 80 random patterns). 400,000 simulated runs per")
    w("    named pattern for claim 2, 200,000 for claim 1, 50,000 per random pattern.")
    w(f"  - Pass rule, fixed before the run: {cov['pass_rule']}, in every setting.")
    w(f"  - Result: {cov['scenarios_passing']} of {cov['scenarios']} settings pass, and {cov['scenarios_at_or_under_5_percent']} of {cov['scenarios']} have an observed miss rate at or under 5%.")
    w(f"    Largest observed miss rate: claim 1 {100 * cov['worst_miss_rate']['claim1']:.2f}% (a run counts as a miss if any of its floors is above the")
    w(f"    truth), claim 2 {100 * cov['worst_miss_rate']['claim2']:.2f}%.")
    e = c2[T5]["named"]
    w("  - Where an exact value can be computed (equal accuracies, claim 2), it agrees with the simulation: "
      + "; ".join(f"{k}: exact {100 * e[k]['exact_miss_rate']:.2f}%, simulated {100 * e[k]['miss_rate']:.2f}%" for k in ("all 0.02", "all 0.50", "all 0.97")) + ".")
    k = "CIFAR-like, as dev seed 4 (0.01, 0.07, 0.21, 0.21)"
    w(f"  - With the accuracies of this CIFAR run as the truth, the claim-2 bound misses in {100 * e[k]['miss_rate']:.2f}% of runs.")
    w("  - What this test covers: the arithmetic and the levels of the bound code. It does not test the")
    w("    assumption behind the bounds, that audit outcomes are independent draws from the distribution the")
    w("    claim is about.")
    w("- **A correct bound can still be above MEASURED test accuracy**, because test accuracy is measured on a")
    w("  finite test set. In the same simulation, with audit and test examples from one distribution:")
    w(f"  - Claim 2, CIFAR-like accuracies, 2,000 test images per task: in {100 * ch['claim2_cifar_like_per_run']:.1f}% of runs. At least one such run")
    w(f"    among 5: {100 * ch['claim2_at_least_one_of_5']:.0f}%. More than 3 among 20, which is the validity check: {100 * ch['claim2_more_than_3_of_20']:.1f}%.")
    w(f"  - Claim 1, CIFAR-like accuracies: a final old-task floor is above its measured test accuracy in {100 * ch['claim1_cifar_like_per_run']:.2f}%")
    w(f"    of runs. At least one among 5: {100 * ch['claim1_at_least_one_of_5']:.1f}%. More than 3 among 20: {100 * ch['claim1_more_than_3_of_20']:.2f}%.")
    w("  - These chances assume independent runs. They are not: see the next point.")
    w("- **Audit set against test set** (`logs/18_audit_vs_test.txt`, `.json`).")
    w("  - How the data is laid out: the audit pool of a task is 10% of the task's rows in the training")
    w("    file, held back and never trained on. The test set is the task's rows in the test file. Both are")
    w("    fixed by the benchmark and are the same in every run, dev or held-out. Only which 600 pool rows")
    w("    are audited depends on the run's seed.")
    fin = [x for x in avt["B"] if x["arm"].startswith("frozen variant")]
    over = sum(sum(z > 1.645 for z in x["z"]) for x in avt["B"])
    total = sum(len(x["z"]) for x in avt["B"])
    w("  - Final model, audit accuracy minus test accuracy over all tasks, mean over the five dev seeds: "
      + ", ".join(f"{100 * sum(x['diff']) / len(x['diff']):+.2f} points on {ALL[x['benchmark']]}" for x in fin) + " for the frozen variant.")
    w(f"    Over all {total} audited dev runs (variant and baseline (a)), {over} have a gap more than 1.645 standard errors")
    w(f"    above zero. Chance alone gives {0.05 * total:.1f} on average. The gaps of every arm are in the file.")
    w("  - A reference model (the harness's MLP, trained on all training rows, 5 repetitions), accuracy on")
    w("    all pool rows minus on all test rows, and a classifier trained to tell pool rows from test rows")
    w("    (50% is chance). Standard errors are those of one repetition, because the repetitions share rows:\n")
    w("| Benchmark | Inputs | Reference model: pool minus test, points | Standard errors from 0 | Smallest gap it could detect | Classifier accuracy | Standard errors above 50% |")
    w("|---|---|---|---|---|---|---|")
    for b in ALL:
        for form in ("raw 8-bit", "1-bit"):
            c, d = avt["CD"][b]["C"][form], avt["CD"][b]["D"][form]
            w(f"| {ALL[b]}{' (task 1 only)' if b == 'permuted' else ''} | {form} | {100 * c['mean_gap']:+.2f} | {c['z']:+.2f} | {100 * c['smallest_detectable_gap']:.2f} | {100 * d['mean']:.2f} | {d['z']:+.2f} |")
    w("")
    w("  - Reading rule, fixed before the run: a difference is detected on a benchmark if, for either input")
    w("    form, one of the two numbers is more than 3.09 standard errors from what equal distributions give.")
    w("    Result: " + "; ".join(f"**{'DETECTED' if avt['CD'][b]['detected'] else 'not detected'}** on {ALL[b]}" for b in ALL) + ".")
    w("  - What the detection is: on the MNIST benchmarks a classifier tells pool rows from test rows with")
    w("    about 52% accuracy. The pool comes from MNIST's training file and the test set from its test file,")
    w("    and the two files differ slightly. Why they differ was not examined here. The difference does not")
    w("    show as an accuracy gap: the reference model is not more accurate on the pool on any benchmark.")
    w(f"  - What \"not detected\" on Split CIFAR-10 is worth: the reference check there could only have detected a gap of about")
    w(f"    {100 * avt['CD'][CIFAR]['C']['1-bit']['smallest_detectable_gap']:.1f} points. The run in question has a gap of {100 * (ra['audit_old'] - ra['test_old']):.2f}. So a small difference on CIFAR is not excluded;")
    w("    none was found.")
    w("- **Diagnosis.** The bound code is correct by this test. The run is the kind of event a correct bound")
    w(f"  gives in about {100 * ch['claim2_cifar_like_per_run']:.0f} of 100 runs with these accuracies: its 600 audit examples per task happened to be")
    w(f"  easier than the test set by {ra['z']:.2f} standard errors, and the bound is above the measured test accuracy by")
    w(f"  {100 * (ra['f2'] - ra['test_old']):.3f} points. No sign was found that the CIFAR audit pool is easier than the CIFAR test set.")
    w("- **Carried forward as limitations:** a floor is a statement about the pool's distribution, which on")
    w("  MNIST is slightly different from the test file's; all runs share one pool and one test set per")
    w("  benchmark, so the validity check's count over 20 held-out runs is not a count of 20 independent trials.")
    w("- **Nothing was changed by this note:** no bound, no setting, no result file, no hashed code file.\n")

    w("### N17. The owner's decision: claim 1 only. What changed in the scoring, the draft and the tests (2026-12-09)\n")
    w("- **The instruction, in the owner's words:** \"If the bounds pass coverage: edit PREREG_DRAFT.md to")
    w("  preregister claim 1 only, MNIST benchmarks decide, CIFAR reported as secondary. State in the draft")
    w("  that claim 2 was dropped before any held-out run, and why.\" And: \"Note lid.py's empty-box weakness")
    w("  and the non-reproduced baseline (b) as limitations. Don't patch lid.py.\" And: \"Don't run held-out")
    w("  until I approve the final draft.\"")
    w("- **The condition is met:** the bounds passed the coverage test (note N16).")
    w("- **When.** At the time of this decision no held-out seed had been run. There is no `heldout/` folder")
    w("  and no lock file.")
    w("- **The reason given in the draft for dropping claim 2:** on dev its rule was not met on either deciding")
    w("  benchmark, " + " and ".join(f"{add[b]['margin2']['mean']:+.2f} points on {ALL[b]}" for b in S.BENCHMARKS) + " against the 3.00 needed. It was not dropped for a")
    w("  faulty bound. The wording of this reason is this session's, taken from the dev numbers and from open")
    w("  point 7 of the earlier draft. The owner may correct it before locking.")
    w("- **Scoring** (`summarize_round4.py`, which is not one of the hashed code files):")
    w("  - New constant `PREREGISTERED_CLAIMS = (1,)`. The held-out scoring scores only these claims.")
    w("  - For claim 2 it now loads no baseline runs, computes no rule and no validity check, and removes")
    w("    F2 from what it saves and prints.")
    w("  - Split CIFAR-10 is printed as secondary. The verdict \"on all three benchmarks\" is gone.")
    w("  - The rule of claim 1 is unchanged: F1 at least 3.00 points above baseline (a) on Split-MNIST and on")
    w(f"    Permuted-MNIST, and at most {S.MAX_BAD_RUNS} of 20 runs per benchmark with a floor above test accuracy.")
    w("  - The dev scoring is unchanged: `SUMMARY.md` and `summary_round4.json` come out byte for byte as committed.")
    w(f"  - The frozen code hash is unchanged (`{S.FROZEN_CODE_SHA256[:8]}`). The scoring file's own hash changed and is")
    w(f"    named in the draft (`{run_round4.file_sha256(os.path.join(CONTINUAL, 'summarize_round4.py'))[:8]}`).")
    w("- **Commands** (`heldout_commands.sh`, never run): 9 runner calls, was 11. Baseline (a) is no longer run")
    w("  at its claim-2 audit size (50 per task) on Split-MNIST and Permuted-MNIST.")
    w("- **Draft** (`PREREG_DRAFT.md`, built by `logs/14_build_prereg_draft.py`): one claim; the two MNIST")
    w("  benchmarks decide; Split CIFAR-10 secondary; claim 2 dropped before any held-out run, with the reason;")
    w("  the checks of note N16; new limitations (baseline (b) not reproduced, the empty-box weakness of")
    w("  `lid.py`, the pool against the test file, shared pools). The generator stops if the coverage result")
    w("  is not a pass.")
    w("- **`lid.py` was not patched.** It is unchanged since commit `28037c9`.")
    w("- **Report** (`REPORT.md`): a section before part 1 with the checks and the decision, and three")
    w("  limitations. The dev record below it keeps both claims as measured.")
    w("- **Tests, this session's own only** (no test of rounds 1 to 3 and no harness test was touched):")
    w("  - Held-out scoring tests in `tests/test_round4.py`: the tests of the two-claim machinery now ask for")
    w("    both claims through a fixture and check what they checked. The test of the CIFAR result was")
    w("    renamed and now also checks that CIFAR cannot rescue a miss on a deciding benchmark. The checks")
    w("    of the verdict on all three benchmarks went with that verdict. Two tests were added: claim 2 is")
    w("    neither scored, saved nor printed; a dropped claim needs no runs.")
    w("  - `tests/test_round4_documents.py`: the command file is checked against the preregistered claims,")
    w("    and a new test checks the draft's statements and that the coverage result is a pass.")
    w(f"  - All {n_tests} tests pass.")
    w("- **Not done, on purpose:** no held-out seed was run, nothing is locked, nothing is merged. The held-out")
    w("  run waits for the owner's approval of the draft.")
    w("")
    return "\n".join(L)


if __name__ == "__main__":
    print({"repro": repro, "runs": runs, "checks": checks}[sys.argv[1]]())
