"""Prints the entries of LOG.md that carry numbers of addendum 1, built from the committed
result files, so that no number in the log is copied by hand.

  python -I continual/results/round4/logs/15_log_entries.py repro   # the reproduction check
  python -I continual/results/round4/logs/15_log_entries.py runs    # attempt 6, control, CIFAR, timing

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


if __name__ == "__main__":
    print({"repro": repro, "runs": runs}[sys.argv[1]]())
