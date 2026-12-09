"""Builds results/round4/PREREG_DRAFT.md after addendum 1. Every number comes from
summary_round4.json (written by summarize_round4.py), from the timing table of the addendum
(logs/13_addendum_timing_table.py) and from the hashes of the files themselves. No number is
typed in by hand. The file it writes is a draft: it is not the lock file, and this script
never writes continual/PREREG_R4.md.

Two pieces of text are the owner's own words of 2026-12-09 and are kept word for word
(OWNER_REASON and OWNER_FLOORS below; LOG.md, note N19). The reason names numbers. main()
checks each of them against the result files and stops if one does not hold.

Run from the repo root, after summarize_round4.py:
  python -I continual/results/round4/logs/14_build_prereg_draft.py
"""
import hashlib
import json
import os
import sys
import textwrap

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.abspath(os.path.join(HERE, ".."))
CONTINUAL = os.path.abspath(os.path.join(ROOT4, "..", ".."))
sys.path.insert(0, CONTINUAL)
sys.path.insert(0, HERE)

import data_cifar  # noqa: E402
import run_round4  # noqa: E402
import summarize_round4 as S  # noqa: E402

ALL = {b: S.ALL_BENCHMARKS[b][0] for b in S.ALL_BENCHMARKS}
TWO = "Split-MNIST and Permuted-MNIST"
CIFAR = "split_cifar10"

# The owner's words of 2026-12-09, word for word (LOG.md, note N19). OWNER_REASON is the reason
# this draft gives for dropping claim 2. It replaces the reason the earlier draft gave, which
# this session had worded. OWNER_FLOORS says what a floor certifies; it goes into the wording of
# claim 1 and into the limitations.
OWNER_REASON = ("Claim 2 was dropped after inspecting dev results (seeds 0-4), before any held-out run: "
                "its rule was not met on either deciding benchmark (+2.55 and +2.93 vs 3.00 required). "
                "The claim-2 bound itself passed the coverage test; the drop reflects insufficient margin, "
                "not a defect. This decision was informed by dev data and is disclosed as such.")
OWNER_FLOORS = "floors certify accuracy on the audit-pool (training-file) distribution, not the test file"


def wrapped(first, text, indent):
    """One bullet: `first` and then `text`, wrapped like the rest of the draft. Only the line
    breaks are new; no word of `text` is changed."""
    lines = textwrap.wrap(text, width=100, initial_indent=first, subsequent_indent=indent, break_on_hyphens=False, break_long_words=False)
    assert " ".join(ln.strip() for ln in lines) == (first + text).strip(), "wrapping changed the text"
    return lines


# The two sentences of DECLARATION.md, section 7, from which a margin of exactly 3.0 is read
# (LOG.md, note N20). check_tie_reading() finds both in the declaration and checks the scoring code.
DECL_AT_LEAST = "its F1 is at least 3.0 points above the F1 of baseline (a)"
DECL_UNROUNDED = "Means are compared unrounded."


def check_tie_reading():
    """The quoted sentences are in the declaration, and the held-out scoring compares the way
    section 5 of the draft says it does. Stops if not."""
    import inspect
    declaration = " ".join(open(os.path.join(ROOT4, "DECLARATION.md"), encoding="utf-8").read().split())
    assert sha(os.path.join(ROOT4, "DECLARATION.md")) == S.DECLARATION_SHA256
    assert DECL_AT_LEAST in declaration and DECL_UNROUNDED in declaration, "the quoted rule is not in the declaration"
    source = inspect.getsource(S.heldout_scores)
    assert S.MARGIN == 3.0 and "met = all(m >= MARGIN for b in names for m in margins[b].values())" in source
    assert 'margins[b] = {"over_a": 100 * (res["frozen"][key] - res[f"a_claim{claim}"][key])}' in source
    assert "float(np.mean(" in inspect.getsource(S.agg), "the means are not rounded before they are compared"
    assert 'summary_heldout.json' in commands({b: [] for b in ALL})


def check_owner_reason(add, cov):
    """Every fact the owner's reason names, against the result files. Stops if one does not hold."""
    assert S.SEEDS == [0, 1, 2, 3, 4] and "dev results (seeds 0-4)" in OWNER_REASON
    margins = [add[b]["margin2"] for b in S.BENCHMARKS]
    assert all(len(m["per_seed"]) == len(S.SEEDS) and m["met"] is False for m in margins), "rule 2 on the deciding benchmarks"
    named = "(" + " and ".join(f"{m['mean']:+.2f}" for m in margins) + f" vs {S.MARGIN:.2f} required)"
    assert named in OWNER_REASON, f"the result files give {named}"
    assert cov["passes"] is True and cov["smoke"] is False and cov["worst_miss_rate"]["claim2"] <= 0.05, "coverage of the claim-2 bound"
    assert not os.path.exists(os.path.join(ROOT4, "heldout")), "a held-out result exists"


def p(x):
    return f"{100 * x:.2f}"


def sgn(x):
    return f"{x:+.2f}"


def word(met):
    return "met" if met else "not met"


def seeds(xs):
    return ", ".join(f"{x:.2f}" for x in xs)


def sha(path):
    return hashlib.sha256(open(path, "rb").read()).hexdigest()


def a_what(b, a):
    """Where the timing table has baseline (a) at audit size a."""
    return (b, f"a{a}")


def commands(sizes):
    """The held-out commands, from the frozen settings. Written to a file; never run here."""
    L = []
    a = L.append
    a("#!/bin/sh")
    a("# Round 4 held-out run. NOT run in round 4, and not to be run before the owner has locked the")
    a("# preregistration: every command below is refused by the runner until continual/PREREG_R4.md")
    a("# exists with its status line set to locked (see results/round4/PREREG_DRAFT.md).")
    a("#")
    a("# Written by logs/14_build_prereg_draft.py from the frozen settings in summarize_round4.py.")
    a("# Run from the repo root, once, with nothing else on the machine. A held-out result file that")
    a("# exists is never replaced: the runner stops instead. If the run is interrupted, rerun only")
    a("# the commands and seeds that have no result file yet.")
    a("set -e")
    a('PY=".venv-continual/bin/python -I"')
    a('SEEDS="' + " ".join(str(x) for x in S.HELDOUT_SEEDS) + '"')
    a("")
    a("# 1. The frozen variant (attempt 6): 1-bit inputs, 600 audit examples per task, 1-bit replay")
    a("#    rows, with example ids, the outcome log and the counts charged to the budget.")
    for b in S.BENCHMARKS:
        a(f"$PY continual/run_round4.py --benchmark {b} --codec b1 --audit 600 --replay-bytes 99 --charged --seeds $SEEDS --heldout")
    a(f"$PY continual/run_round4.py --benchmark {CIFAR} --codec b1 --audit 600 --replay-bytes 385 --charged --seeds $SEEDS --heldout")
    a("")
    a("# 2. Baseline (a) at its dev-best audit size for claim 1, the only preregistered claim. On the")
    a("#    MNIST benchmarks the unchanged round-3 arm; on Split CIFAR-10 (secondary) the round-3 recipe")
    a("#    on raw 8-bit inputs.")
    for b in S.BENCHMARKS:
        for n in sizes[b]:
            a(f"$PY continual/run_round4.py --benchmark {b} --baseline r3 --audit {n} --seeds $SEEDS --heldout")
    for n in sizes[CIFAR]:
        a(f"$PY continual/run_round4.py --benchmark {CIFAR} --codec u8 --audit {n} --seeds $SEEDS --heldout")
    a("")
    a("# 3. The control: uncertified replay on the same 1-bit rows. Reported, not in the rule.")
    for b in ALL:
        a(f"$PY continual/run_round4.py --benchmark {b} --control --seeds $SEEDS --heldout")
    a("")
    a("# Baseline (b), lid, is not run: it was not reproduced against its paper's numbers, and no")
    a("# claim of beating it is made (addendum 1, section D).")
    a("")
    a("# Claim 2 was dropped before any held-out run. Baseline (a) is not run at its claim-2 audit")
    a("# sizes, and the scoring computes nothing for claim 2.")
    a("")
    a("# 4. Score. Prints claim 1 with its rule and its validity check on Split-MNIST and")
    a("#    Permuted-MNIST, which decide it, Split CIFAR-10 as secondary, and the accuracy cost of")
    a("#    certification.")
    a("$PY continual/summarize_round4.py --heldout --json continual/results/round4/heldout/summary_heldout.json \\")
    a("  > continual/results/round4/heldout/SUMMARY_HELDOUT.md")
    a("")
    return "\n".join(L)


def main():
    if S.BASELINE_B_REPRODUCED is not False:
        sys.exit("this draft is written for a baseline (b) that was not reproduced; the other case needs its own text")
    f = json.load(open(os.path.join(ROOT4, "summary_round4.json")))
    add = f["addendum"]["benchmarks"]
    spec = __import__("importlib.util").util.spec_from_file_location("t13", os.path.join(HERE, "13_addendum_timing_table.py"))
    t13 = __import__("importlib.util").util.module_from_spec(spec)
    spec.loader.exec_module(t13)
    walls = t13.walls()
    V = {b: add[b]["variant"] for b in ALL}
    C = {b: add[b]["control"] for b in ALL}
    A = {b: add[b]["a"] for b in ALL}
    met = {c: {b: add[b][f"margin{c}"]["met"] for b in ALL} for c in (1, 2)}
    two = {c: all(met[c][b] for b in S.BENCHMARKS) for c in (1, 2)}
    three = {c: all(met[c].values()) for c in (1, 2)}
    for c in (1, 2):  # the held-out protocol uses the dev-best audit sizes
        for b in ALL:
            assert S.HELDOUT_A[c][b] == A[b][str(c)]["audit_per_task"], (c, b)
    revs = sorted({r for b in ALL for r in V[b]["git_rev"] + C[b].get("git_rev", [])})
    envs = sorted({e for b in ALL for e in V[b]["environment"]})
    assert len(revs) == 1 and len(envs) == 1, (revs, envs)
    assert all(V[b]["code_sha256"] == [S.FROZEN_CODE_SHA256] for b in ALL)
    n_floors = {b: S.ALL_BENCHMARKS[b][1] * (S.ALL_BENCHMARKS[b][1] + 1) // 2 for b in ALL}

    # runner calls of the held-out run, per benchmark: the variant, baseline (a) at one or two sizes, the control
    if tuple(S.PREREGISTERED_CLAIMS) != (1,):
        sys.exit("this draft is written for claim 1 only")
    cov = json.load(open(os.path.join(HERE, "17_bound_coverage.json")))
    avt = json.load(open(os.path.join(HERE, "18_audit_vs_test.json")))
    repro = json.load(open(os.path.join(ROOT4, "lid_reproduction", "summary.json")))
    assert repro["reproduced"] is False
    if not cov["passes"] or cov["smoke"]:
        sys.exit("the bounds did not pass the coverage test: the owner's instruction for this draft does not apply")
    check_owner_reason(add, cov)
    sizes = {b: sorted({S.HELDOUT_A[c][b] for c in S.PREREGISTERED_CLAIMS}, reverse=True) for b in ALL}
    like = "MNIST-like: 0.99 when learned, 0.02 lower after each later task / independent"
    mnist_like = {T: cov["claim1"][k]["named"][like]["a_final_floor_above_measured_test"]
                  for T, k in ((5, "T = 5 (Split-MNIST, Split CIFAR-10)"), (10, "T = 10 (Permuted-MNIST)"))}
    n_calls = sum(2 + len(sizes[b]) for b in ALL)
    per_seed = {b: walls[(b, "variant")] + walls[(b, "control")] + sum(walls[a_what(b, a)] for a in sizes[b]) for b in ALL}
    hours = 20 * sum(per_seed.values()) / 3600

    out = []
    w = out.append
    w("# Round 4 preregistration (DRAFT, not locked)\n")
    w("STATUS: DRAFT\n")
    w("This is a draft for the owner. It is not the lock file and nothing here has been run on")
    w("held-out seeds. To approve it, the owner copies this file to `continual/PREREG_R4.md`,")
    w("reviews it, and in a separate commit replaces the status line above with a line that reads")
    w("exactly `STATUS: LOCKED` and nothing else. The runner refuses held-out seeds until such a")
    w("line exists. A sentence that mentions the phrase, like this one, does not count.\n")
    w("Nothing below may change after locking. A miss is reported as a miss.\n")
    w("This draft replaces the drafts of commits `28037c9`, `cd84f6c`, `2077631` and `fd95a03`. It follows")
    w("`DECLARATION.md`, `DECLARATION_ADDENDUM_1.md` and the owner's decisions of 2026-12-09 (sections 1")
    w("and 11). Section 12 lists what changed and why.\n")

    w("## 1. What is tested\n")
    w("**One claim: claim 1.**\n")
    w("- **Claim 1 (per-task floors, shared 95%).** For each run, one floor per task seen, after")
    w(f"  every task: {n_floors['split']} floors on Split-MNIST and on Split CIFAR-10, {n_floors['permuted']} on Permuted-MNIST. All floors of a")
    w("  run hold at once with probability at least 95%, each computed at 0.05 divided by the")
    w("  number of floors. **F1** is the mean, over old tasks, of the final system's floors.")
    w(f"  **The {OWNER_FLOORS}.**")
    w("  A task's audit pool is held back from the training file. Nothing is certified about accuracy")
    w("  on the test file (section 10).")
    w(f"- **{TWO} decide the claim.** They are the two benchmarks of the declaration.")
    w("- **Split CIFAR-10 is secondary.** It is run and reported, whichever way it comes out. It")
    w("  decides nothing: it can neither establish the claim nor fail it.\n")
    w("**Claim 2 was dropped before any held-out run.** Claim 2 was one 95% lower bound on the average")
    w("accuracy over old tasks (F2). It is not preregistered, by the owner's decision of 2026-12-09.")
    w("At that time no held-out seed had been run, and none has been run since.\n")
    out.extend(wrapped("- **Why.** ", OWNER_REASON, "  "))
    w("- **About these words.** They are the owner's, of 2026-12-09 (section 11, point 1). The two numbers")
    w("  in them are F2 minus baseline (a) on " + " and on ".join(ALL[b] for b in S.BENCHMARKS) + ", in points: means over")
    w("  the five dev seeds (section 6).")
    w(f"- **The coverage test** (section 7). In {cov['scenarios']} simulated settings with known accuracies, the largest")
    w(f"  share of runs with a bound above the truth was {100 * cov['worst_miss_rate']['claim2']:.2f}% for claim 2 and {100 * cov['worst_miss_rate']['claim1']:.2f}% for claim 1,")
    w("  against the 5% allowed.")
    w("- **What follows.** The held-out scoring computes and prints nothing for claim 2. Baseline (a)")
    w("  is not run at its claim-2 audit sizes. The run records keep the audit counts, as claim 1")
    w("  needs them, but no claim-2 bound is computed from them and none is reported. The dev")
    w("  numbers of claim 2 stay in `SUMMARY.md`, `REPORT.md` and `LOG.md` as a record. A result for")
    w("  claim 2 is never presented as a per-task floor, on dev or anywhere else.\n")
    w("The frozen variant is tested against baseline (a) at matched total memory (2000 examples in")
    w("bytes). An uncertified control is run next to it and is not part of the rule. Baseline (b) is")
    w("not tested against (section 3).\n")

    w("## 2. Frozen variant\n")
    w(f"Run configuration `{S.FROZEN['run']}` on the two MNIST benchmarks and `{S.FROZEN['run_cifar']}` on")
    w("Split CIFAR-10: one recipe, two input sizes. Frozen on 2026-12-08 after attempt 6 of the round-4 log.\n")
    w("- The system reduces every input to 1 bit per value (value at least 128) before the model")
    w("  sees it: training rows, replayed rows, audit rows and test rows.")
    w("- Learner: the harness's unchanged replay learner. MLP with 784 inputs on MNIST and 3,072")
    w("  on CIFAR, then 400-400-10. Adam, learning rate 0.001, batch 128, 2 epochs per task, the")
    w("  harness's compute budget.")
    w("- Measured model: the current weights, 12-bit quantised, exact integer inference.")
    w("- 600 held-out audit examples per task, drawn once from the task's audit pool by a")
    w("  generator that does not depend on the learner, never trained on, only counted. The")
    w("  disjointness assertion is on. A run in which it fires records the violation in place of a")
    w("  result, and the command stops; scoring then gives no verdict.")
    w("- **Every stored byte is charged.** A stored example, audit or replay, costs its packed")
    w("  values, 1 label byte and 4 bytes for its example id. The outcome log costs 1 bit per audit")
    w("  example and floor, and each floor's count 2 bytes. The arm holds exactly these bytes and")
    w("  a run fails if it holds more.")
    w("- Bound: Clopper-Pearson per task, at 0.05 divided by the number of floors of the run.\n")
    w("| Benchmark | Budget, bytes | Bytes per stored example | Replay slots | Replay rows | Audit examples | Outcome log | Counts | Total charged |")
    w("|---|---|---|---|---|---|---|---|---|")
    for b in ALL:
        by = V[b]["bytes"]
        w(f"| {ALL[b]} | {by['budget']:,} | {by['replay'] // V[b]['replay_slots']} | {V[b]['replay_slots']:,} | {by['replay']:,} | {by['audit']:,} | "
          f"{by['outcome_log']:,} | {by['counts']:,} | {by['total']:,} |")
    w("")

    w("## 3. Baseline, control, and what is not compared\n")
    w("- **Baseline (a): the round-3 arm** at its dev-best audit size for claim 1.")
    for b in ALL:
        how = "the unchanged round-3 arm" if b in S.BENCHMARKS else "the round-3 recipe on raw 8-bit inputs through the round-4 arm, because the round-3 arm is fixed to 784 inputs"
        w(f"  - {ALL[b]}: {S.HELDOUT_A[1][b]} audit examples per task ({how}).")
    w("  Baseline (a) is not charged for its example ids (7 bytes per replay slot), as in round 3.")
    w("  That is in its favour.")
    w("- **Control: uncertified replay on the same 1-bit rows.** The same learner, every byte of the")
    w("  budget in replay rows, no audit examples, no ids, no log, no floors. It is run on every")
    w("  benchmark and reported as the accuracy cost of certification. It is not in the rule.")
    w("- **Baseline (b), `lid` (arXiv 2512.01899), is NOT REPRODUCED and is not run on held-out.**")
    w("  The reimplementation could not be brought to the numbers the paper reports")
    w("  (`lid_reproduction/NOTES.md`). No claim of beating it is made, on dev or on held-out.")
    w("  Its dev numbers stay in `SUMMARY.md` as a record of the reimplementation.\n")

    w("## 4. Seeds and commands\n")
    w("Held-out seeds 100 to 119 (20 seeds), each run once. The exact commands are in")
    w(f"`continual/results/round4/heldout_commands.sh`: {n_calls} runner calls and one scoring call.\n")
    w("- Results go to `continual/results/round4/heldout/`. An existing held-out result is never")
    w("  replaced; the runner stops instead.")
    w("- Every result file records the git revision, the code hash, the hashes of the declaration")
    w("  and of the addendum, and the lock file's hash.")
    w(f"- Scoring: `python continual/summarize_round4.py --heldout`. It needs all 20 seeds of all {n_calls}")
    w("  runner calls.")
    w("- **No verdict.** Scoring gives no verdict, and the claim is not established, if any run is")
    w("  missing, ended with an error, or recorded a disjointness violation, or if any record is")
    w("  not a held-out run of the frozen code under the declaration, the addendum and one lock")
    w("  file (section 8). This includes the runs on Split CIFAR-10 and the control runs.")
    w("  A run that was interrupted before it wrote its file may be run. A run that wrote an error")
    w("  record is not run again.\n")

    w("## 5. Rule\n")
    w("Means are over the 20 held-out seeds, unrounded.\n")
    w("- **Claim 1 holds on held-out** if F1 of the frozen variant is at least 3.0 points above F1")
    w(f"  of baseline (a) on {TWO}, **and** the validity check passes on both.")
    check_tie_reading()
    out.extend(wrapped("- **A margin of exactly 3.0 points.** ", (
        f"The declaration's rule 1 says \"{DECL_AT_LEAST}\", and then \"{DECL_UNROUNDED}\" (`DECLARATION.md`, section 7). "
        "Read from that text: a margin of exactly 3.0 meets the rule, and the printed two-decimal figure decides nothing. "
        "A margin that prints as 3.00 and is below 3.0 unrounded is a miss. "
        "The value compared is the one the scoring code computes: 100 times the difference of the two means over the 20 seeds, "
        "tested with `>=` against 3.0. No tolerance and no rounding step is added. "
        "The unrounded margins are saved in `heldout/summary_heldout.json`. "
        "The owner accepted this reading on 2026-12-09 (section 11, point 8). The rule and the rule code are unchanged."), "  "))
    w("- **Validity check.** Per benchmark, count the runs in which a floor of the final system on")
    w("  an old task is above that task's measured test accuracy. More than 3 such runs out of 20")
    w("  on a benchmark means the certificate failed there, and the claim is reported as failed")
    w("  there whatever its margin.")
    w(f"  A correct floor can be above measured test accuracy by chance, because test accuracy is itself measured on a")
    w(f"  finite test set. In the simulation of section 7 this happens in {100 * cov['chance']['claim1_cifar_like_per_run']:.1f}% of runs with CIFAR-like accuracies, and")
    w(f"  more than 3 times in 20 with a chance of {100 * cov['chance']['claim1_more_than_3_of_20']:.2f}%, if runs were independent. With MNIST-like accuracies")
    w(f"  it happens in {100 * mnist_like[5]:.1f}% of runs with 5 tasks and {100 * mnist_like[10]:.1f}% with 10 tasks.")
    w("- **Split CIFAR-10 is reported as secondary**: its margin, its count for the validity check,")
    w("  and whether the same rule is met there. This is stated next to the verdict and does not")
    w("  change it.")
    w("- **Cost of certification** is reported per benchmark: the control's accuracy minus the")
    w("  variant's, over all tasks and over old tasks. It decides nothing.")
    w("- No rerun, no re-scoring with another bound, no added claim, no change to the frozen variant")
    w("  afterwards.\n")

    w("## 6. Dev results this draft rests on (optimistic)\n")
    w("Means over dev seeds 0 to 4, in points. Wall seconds are per run, from runs made one process")
    w("at a time. They include the harness measuring test accuracy after every task, which is slower")
    w("for the audited arms (integer inference) than for the control (`logs/16_wall_breakdown.txt`).\n")
    w("| Benchmark | What | F1 | Test accuracy, old tasks | Accuracy, all tasks | Wall s |")
    w("|---|---|---|---|---|---|")
    for b in ALL:
        tag = "" if b in S.BENCHMARKS else " (secondary)"
        w(f"| {ALL[b]}{tag} | frozen variant | {p(V[b]['F1'])} | {p(V[b]['test_old'])} | {p(V[b]['acc'])} | {walls[(b, 'variant')]:.1f} |")
        a = A[b]["1"]
        w(f"| {ALL[b]}{tag} | baseline (a), {a['audit_per_task']} audit examples per task | {p(a['F1'])} | "
          f"{p(a['test_old'])} | {p(a['acc'])} | {walls[a_what(b, a['audit_per_task'])]:.1f} |")
        w(f"| {ALL[b]}{tag} | control (certifies nothing) | none | {p(C[b]['test_old'])} | {p(C[b]['acc'])} | {walls[(b, 'control')]:.1f} |")
    w("")
    w(f"- **Rule 1 against baseline (a) on dev: {word(two[1])} on the two deciding benchmarks.** F1 minus baseline (a), seed by seed:")
    for b in ALL:
        mg = add[b]["margin1"]
        z = (mg["mean"] - S.MARGIN) / mg["se"]
        w(f"  - {ALL[b]}{'' if b in S.BENCHMARKS else ' (secondary)'}: {seeds(mg['per_seed'])}. Mean {mg['mean']:.2f}, standard error {mg['se']:.2f}: "
          f"{abs(z):.1f} standard errors {'above' if z >= 0 else 'below'} 3.00.")
    w("- Certification costs this much accuracy over all tasks (control minus variant): "
      + "; ".join(f"{ALL[b]} {sgn(add[b]['cost_acc']['mean'])}" for b in ALL) + ".")
    w("- Runs in which a floor of the frozen variant is above test accuracy on dev: "
      + ", ".join(f"{ALL[b]} {V[b]['runs_with_floor_above_test']} of 5" for b in ALL) + ".")
    w(f"- The disjointness assertion fired in 0 of {5 * len(ALL)} runs of the frozen variant.")
    w("- For the record, the dropped claim on dev: F2 minus baseline (a) was "
      + ", ".join(f"{add[b]['margin2']['mean']:+.2f} on {ALL[b]}" for b in ALL)
      + f". Rule 2 was {word(two[2])} on the two deciding benchmarks.\n")
    w("These numbers are optimistic. On the MNIST benchmarks the variant's design was chosen among")
    w("five attempts on the same five seeds, and attempt 6 is that design with its memory charged.")
    w("On Split CIFAR-10 one configuration was run, with nothing tuned.\n")

    w("## 7. Checks made before locking\n")
    w("The owner asked for these on 2026-12-09, because in one dev run on Split CIFAR-10 (seed 4) the")
    w("claim-2 bound was above the measured old-task test accuracy. Both scripts were committed before")
    w("they were run (`05228d6`). Full record: `LOG.md`, note N16.\n")
    ra = avt["A"]
    w(f"- **The run.** The bound was {100 * ra['f2']:.2f} and the measured test accuracy {100 * ra['test_old']:.2f}: above by {100 * (ra['f2'] - ra['test_old']):.3f} points.")
    w(f"  The run's audit accuracy was {100 * ra['audit_old']:.2f}, {100 * (ra['audit_old'] - ra['test_old']):.2f} points above its test accuracy, which is {ra['z']:.2f} standard errors of")
    w("  that difference. No claim-1 floor of that run is above its test accuracy.")
    w(f"- **Coverage of the bound code** (`logs/17_bound_coverage.txt`). Audit outcomes were simulated from known accuracies")
    w(f"  and put through the harness's own bound functions, in {cov['scenarios']} settings with 50,000 to 400,000 simulated runs each.")
    w(f"  A miss is a bound above the truth; at most 5% of runs may miss. Largest observed share of misses: claim 1")
    w(f"  {100 * cov['worst_miss_rate']['claim1']:.2f}% (any of a run's floors), claim 2 {100 * cov['worst_miss_rate']['claim2']:.2f}%. "
      f"{cov['scenarios_passing']} of {cov['scenarios']} settings pass the rule fixed before the run. **The bounds pass.**")
    w(f"- **How often a correct bound is above measured test accuracy.** In the same simulation, with audit and test examples")
    w(f"  from one distribution and CIFAR-like accuracies, the claim-2 bound is above the measured test accuracy in {100 * cov['chance']['claim2_cifar_like_per_run']:.1f}% of")
    w(f"  runs, so at least once in five runs with a chance of {100 * cov['chance']['claim2_at_least_one_of_5']:.0f}%. The dev run is that kind of event.")
    w("- **Audit pool against test set** (`logs/18_audit_vs_test.txt`). Audit examples come from a pool held back from the")
    w("  training file; test accuracy is measured on the test file.")
    w("  Two input forms were checked: raw 8-bit values and the 1-bit values the frozen variant uses.")
    w("  The rule fixed before the run: a difference is detected on a benchmark if, for either form, a")
    w("  number below is more than 3.09 standard errors from what equal distributions give.\n")
    w("  | Benchmark | Inputs | A classifier told to tell pool rows from test rows: accuracy (50% is chance) | Standard errors above 50% | A reference model's accuracy on the pool minus on the test set, points | Standard errors from 0 | Difference on this benchmark (either form) |")
    w("  |---|---|---|---|---|---|---|")
    for b in ALL:
        r = avt["CD"][b]
        for form in ("raw 8-bit", "1-bit"):
            c1, d1 = r["C"][form], r["D"][form]
            w(f"  | {ALL[b]}{' (task 1 only)' if b == 'permuted' else ''} | {form} | {100 * d1['mean']:.2f} | {d1['z']:+.2f} | {100 * c1['mean_gap']:+.2f} | {c1['z']:+.2f} | "
              f"{'**detected**' if r['detected'] else 'not detected'} |")
    w("")
    fin = [x for x in avt["B"] if x["arm"].startswith("frozen variant")]
    assert [x["benchmark"] for x in fin] == list(ALL)
    for b in ALL:  # which rows carry a detection, so that no row is read as more than it is
        r = avt["CD"][b]
        over = [form for form in ("raw 8-bit", "1-bit") if r["D"][form]["z"] > 3.09 or abs(r["C"][form]["z"]) > 3.09]
        assert bool(over) == r["detected"], b
        if r["detected"] and len(over) < 2:
            under = [form for form in ("raw 8-bit", "1-bit") if form not in over][0]
            w(f"  On {ALL[b]} the {under} row alone ({r['D'][under]['z']:+.2f}) is under the 3.09 of the rule. The benchmark counts as")
            w(f"  detected through its {over[0]} row. The frozen variant uses 1-bit inputs.")
    w("  On the MNIST benchmarks a classifier tells the pool from the test set slightly better than chance.")
    w("  That is a real, small difference between MNIST's training file and its test file. It does not")
    w("  show up as an accuracy gap: the reference model is not more accurate on the pool than on the")
    w("  test set, on any benchmark or input form. On Split CIFAR-10 nothing was detected.")
    w("  In the dev runs of the frozen variant, audit accuracy minus test accuracy of the final model was, on average over")
    w("  the five seeds, " + ", ".join(f"{100 * float(sum(x['diff']) / len(x['diff'])):+.2f} points on {ALL[x['benchmark']]}" for x in fin) + ".")
    w("  Section 10 carries the detected difference as a limitation.\n")

    w("## 8. Code that is fixed\n")
    w(f"- Git revision of the dev runs of the frozen variant: `{revs[0][:7]}` (branch `claude/project-thread-6cclqc`).")
    w("- Code hash recorded by the runner (`code_sha256` over " + ", ".join(f"`{n}`" for n in run_round4.CODE_FILES) + "):")
    w(f"  `{S.FROZEN_CODE_SHA256}`.")
    w("  Every held-out result must carry this hash. The scoring code checks it in every record,")
    w("  with the hashes of the declaration and the addendum, and the hash of the lock file as it")
    w("  is when the scoring runs. It also checks that each record is the run its folder says it")
    w("  is and that no run is over a budget. It gives no verdict otherwise. So the lock file must")
    w("  not change after the held-out run.")
    w("- Scoring code `summarize_round4.py`, SHA-256")
    w(f"  `{sha(os.path.join(CONTINUAL, 'summarize_round4.py'))}`.")
    w("- Declaration `results/round4/DECLARATION.md`, SHA-256")
    w(f"  `{S.DECLARATION_SHA256}`.")
    w("- Addendum `results/round4/DECLARATION_ADDENDUM_1.md`, SHA-256")
    w(f"  `{S.ADDENDUM_SHA256}`.")
    w(f"- CIFAR-10 data file `cifar-10-binary.tar.gz`: {data_cifar.ARCHIVE_BYTES:,} bytes, MD5 `{data_cifar.ARCHIVE_MD5}`,")
    w(f"  SHA-256 `{data_cifar.ARCHIVE_SHA256}`. The loader refuses any other file.")
    w(f"- Environment of the dev runs: {envs[0]}, CPU.\n")

    w("## 9. Cost\n")
    w("No paid compute. CPU only. One seed takes about "
      + ", ".join(f"{per_seed[b]:.0f} s on {ALL[b]}" for b in ALL) + ",")
    w(f"so the 20 held-out seeds take about {hours:.1f} hours on the machine used here, one process at a time.\n")

    w("## 10. Limitations to carry into any report of the result\n")
    w("- **Baseline (b), the prior-art method `lid`, is NOT REPRODUCED.** The reimplementation was checked")
    w("  against the numbers of its paper (arXiv 2512.01899, Fig. 3) and missed them: largest difference")
    w(f"  {repro['confirmation']['no_buffer']['score']:.3f} without a buffer and {repro['confirmation']['small_buffer']['score']:.3f} with the small buffer, against a tolerance of {repro['tolerance']:.2f}.")
    w("  No claim of beating it is made. The held-out run therefore compares the variant with no method")
    w("  from outside this project: baseline (a) is the project's own earlier arm.")
    w("- **`lid.py` has an empty-box weakness, and it is not patched.** Its box search can end with no")
    w("  saved box. The model is then unprotected for the next task. It happened in none of the 1,640")
    w("  box searches of the committed baseline (b) runs, so no committed number is affected. The owner")
    w("  decided not to patch it. Any later use of `lid.py` as a baseline carries this weakness.")
    w(f"- **F{OWNER_FLOORS[1:]}.**")
    w("  The audit pool is held back from the training file. Test accuracy is measured on the test")
    w("  file. On the MNIST benchmarks a classifier tells the two apart slightly better than chance")
    w("  (section 7). So a floor is not a statement about accuracy on the test file. The validity")
    w("  check still compares each floor with measured test accuracy: that is a check across the two")
    w("  distributions, not what a floor certifies.")
    reuse = V["permuted"]
    w("- **Permuted-MNIST reuses images.** Every task uses the same MNIST images under its own")
    w("  pixel order. An audit example of one task is the same image, differently permuted, as a")
    w(f"  training example of the other tasks ({reuse['audit_images_trained_elsewhere']:,} of {reuse['audit_examples']:,} audit examples in the dev runs of")
    w("  the frozen variant). Audit examples are disjoint from training as (task, image) pairs,")
    w("  not as images. On Split-MNIST and Split CIFAR-10 there is no such reuse.")
    w("- **The audit pools are the same for dev and held-out seeds.** A held-out seed draws new")
    w("  audit examples from the pools the dev seeds drew from, and trains with new randomness. It")
    w("  does not test new pools. The test splits are also the same. So the 20 held-out runs are not")
    w("  independent in how the pool compares with the test set, and the validity check's count is not")
    w("  a count of 20 independent trials.")
    w("- **The floors refer to the 1-bit system**, not to a model on raw inputs.")
    w("- **The control shows what certification costs in accuracy** (section 6). The control")
    w("  certifies nothing, so this is the price of having floors at all.")
    w("- **The memory count leaves out optimiser state** (Adam's moments) and the two lookup tables")
    w("  of the disjointness check ("
      + ", ".join(f"{V[b]['bytes']['assertion_tables_not_charged']:,} bytes on {ALL[b]}" for b in ALL) + "), for every arm.")
    w("- **Small scale**: three benchmarks, one architecture. On Split CIFAR-10 the model is an MLP.")
    w(f"  Accuracy over all tasks on dev there: frozen variant {p(V[CIFAR]['acc'])}, control {p(add[CIFAR]['control']['acc'])},")
    w("  baseline (a) " + " and ".join(f"{p(add[CIFAR]['a_cells'][str(a)]['acc'])} ({a} audit examples per task)" for a in sizes[CIFAR])
      + "; chance is 10.00.\n")

    w("## 11. Points put to the owner before locking (all settled)\n")
    w("Nothing is open. Decided by the owner on 2026-12-09: claim 1 only is preregistered; the two")
    w("MNIST benchmarks decide and Split CIFAR-10 is secondary; `lid.py` is not patched; the reason for")
    w("dropping claim 2 (point 1). Points 2 to 8 were settled the same day: the session that built this")
    w("draft recommended a resolution for each, and the owner accepted all of them. Every one keeps the")
    w("draft as it was; no setting, no code and no number changed. The points keep their numbers for")
    w("the record.\n")
    w("1. **Settled: the reason for dropping claim 2.** The owner gave it on 2026-12-09, in these words:")
    out.extend(wrapped("   ", '"' + OWNER_REASON + '"', "   "))
    w("   Section 1 carries them word for word. They replace the reason of the earlier draft, which the")
    w("   session that built that draft had worded. Nothing is open here.")
    w("2. **No outside baseline.** Baseline (b) is not reproduced and is left out of the held-out")
    w("   run. This draft accepts that and lists it as a limitation.")
    w("   **Settled: accepted.** Addendum 1 states the rules against baseline (a) only when baseline (b)")
    w("   is not reproduced. The result is to be reported as above the project's own round-3 arm, never")
    w("   as beating prior art.")
    w("3. **The disjointness check's lookup tables are not charged** (addendum, section A). Charging")
    w("   them would put every audited arm over the budget, baseline (a) included. An exact check")
    w("   that needs no table is possible, because ids are stored with the examples, and is slower.")
    w("   **Settled: they stay uncharged**, and the limitation stays (section 10). The addendum reads")
    w("   them as the checker, not the system. Baseline (a) holds the same tables. Charging them would")
    w("   need a new variant and new dev runs.")
    w("4. **Baseline (a) is not charged for its ids.** Charged, it would lose replay slots. Leaving")
    w("   it as it is favours the baseline.")
    w("   **Settled: kept as it is.** It favours the baseline, so it can only make the claim harder to")
    w("   meet.")
    w("5. **Validity check on the frozen variant only.** The baseline's counts are printed next to")
    w("   its floors but do not decide anything.")
    w("   **Settled: kept.** The declaration's check is on the certificate of the claim, which is the")
    w("   frozen variant's. The baseline's counts are printed. Floors of the baseline that were too high")
    w("   would only raise the bar.")
    thin, near = [], []
    for b in S.BENCHMARKS:
        mg = add[b]["margin1"]
        z = (mg["mean"] - S.MARGIN) / mg["se"]
        near.append(f"{ALL[b]} {mg['mean']:+.2f}, {abs(z):.1f} standard errors {'above' if z >= 0 else 'below'} 3.00")
        if abs(z) < 2.0:
            thin.append(f"{ALL[b]} ({mg['mean']:+.2f}, {abs(z):.1f} standard errors {'above' if z >= 0 else 'below'} 3.00)")
    w("6. **Rule-1 margins within two standard errors of the 3.00 bar on dev, deciding benchmarks**: " + ("; ".join(thin) if thin else "none") + ".")
    if thin:
        sys.exit("a dev margin is within two standard errors of the bar: point 6 is not settled by the owner's answer")
    out.extend(wrapped("   ", "**Settled: nothing to decide.** On dev: " + "; ".join(near) + ".", "   "))
    w("7. **The ids of stored audit examples are charged, though nothing reads them.** The")
    w("   disjointness check uses its lookup tables. The charge is 4 bytes for each of the 600 audit")
    w("   examples per task and it only costs the frozen variant replay rows. Dropping the charge")
    w("   would be a new variant, so it is kept.")
    w("   **Settled: the charge is kept.** It costs only the frozen variant, and dropping it would make")
    w("   a new variant.")
    w("8. **A margin of exactly 3.00 points.** The rule is \"at least 3.0\". A margin that is 3.00 on")
    w("   paper can come out a hair under 3.00 in floating point and read as not met. The rule code")
    w("   is unchanged since the declaration.")
    w("   **Settled: read from the declaration's own text** (section 5). A margin of exactly 3.0 meets")
    w("   the rule. Means are compared unrounded, so the printed figure decides nothing. The value the")
    w("   scoring code computes stands, with no tolerance and no rounding step.\n")

    w("## 12. What changed since the earlier drafts\n")
    w("**Since the draft of commit `fd95a03`** (the owner's acceptance of 2026-12-09):\n")
    w("1. **Points 2 to 8 of section 11 are settled.** Each keeps the draft as it was. The section's")
    w("   title and opening lines say that nothing is open.")
    w("2. **Section 5 now says how a margin of exactly 3.0 is read**, from the declaration's own text.")
    w("   The rule and the rule code are unchanged.")
    w("3. Nothing else changed. The frozen variant, its code hash, the scoring code and its hash, the")
    w("   rule, the seeds, the commands and every number are as in that draft. No run of any kind was")
    w("   made for this change.\n")
    w("**Since the draft of commit `2077631`** (the owner's answer of 2026-12-09, after reading that draft):\n")
    w("1. **The reason for dropping claim 2 is now the owner's, word for word** (section 1). The earlier")
    w("   draft's reason was worded by the session that built it. Its sentence \"It was not expected to")
    w("   hold on held-out.\" is gone.")
    w("2. **The wording of claim 1 and section 10 now say what a floor certifies**: accuracy on the")
    w("   audit-pool (training-file) distribution, not the test file.")
    w("3. **Open point 1 of section 11 is settled.**")
    w("4. Nothing else changed. The frozen variant, its code hash, the scoring code and its hash, the")
    w("   rule, the seeds, the commands and every number are as in that draft. No run of any kind was")
    w("   made for this change.\n")
    w("**Since the draft of commit `cd84f6c`** (the owner's instruction of 2026-12-09):\n")
    w("1. **Claim 2 was dropped**, before any held-out run (section 1). The scoring and the command")
    w("   file no longer contain it. Baseline (a) is run at its claim-1 audit size only.")
    w("2. **The two MNIST benchmarks decide; Split CIFAR-10 is secondary.** The earlier draft also")
    w("   printed a verdict on all three benchmarks together. That is gone.")
    w("3. **The bound code was tested for coverage and the audit pool was compared with the test")
    w("   set** (section 7). The bounds passed. No bound and no setting was changed.")
    w("4. **Two limitations were added** (section 10): baseline (b) is not reproduced, and `lid.py`")
    w("   has an empty-box weakness that is not patched.")
    w("5. The frozen variant, its code hash and its dev runs are unchanged. The scoring code's hash")
    w("   changed, because the scoring now scores claim 1 only.\n")
    w("**Since the draft of commit `28037c9`** (addendum 1):\n")
    w("The owner asked for four things before locking. Each was declared in")
    w("`DECLARATION_ADDENDUM_1.md` before its runs.\n")
    w("1. **The outcome log and the id bytes are charged** (old open points 1 and 2). The frozen")
    w("   variant is now attempt 6. It has fewer replay slots than attempt 5 had.")
    w("2. **A control arm was added**: uncertified replay on the same 1-bit rows at the same total")
    w("   memory. It is in the held-out run and in no rule.")
    w("3. **Split CIFAR-10 was added** to the dev runs and to the held-out run, with the same rules")
    w("   and nothing tuned.")
    w("4. **Baseline (b) was checked against its paper's numbers and could not be reproduced.** It is")
    w("   marked not reproduced, taken out of the held-out run, and no claim of beating it is made.")
    w("   Old open points 3 and 4, which were about its configurations, no longer apply.")
    w("5. The code hash, the scoring hash and the commands changed with the above. No held-out seed")
    w("   was run under either draft.")
    w("")
    path = os.path.join(ROOT4, "PREREG_DRAFT.md")
    text = "\n".join(out)
    assert "STATUS: LOCKED\n" not in text.replace("`STATUS: LOCKED`", "") and not os.path.exists(os.path.join(CONTINUAL, run_round4.LOCK_FILE))
    open(path, "w").write(text)
    assert not run_round4.is_locked(path)
    script = commands(sizes)
    assert script.count("run_round4.py") == n_calls and script.count("--heldout") == n_calls + 1
    open(os.path.join(ROOT4, "heldout_commands.sh"), "w").write(script)
    print("wrote PREREG_DRAFT.md and heldout_commands.sh (neither was run)")


if __name__ == "__main__":
    main()
