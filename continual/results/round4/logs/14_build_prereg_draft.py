"""Builds results/round4/PREREG_DRAFT.md after addendum 1. Every number comes from
summary_round4.json (written by summarize_round4.py), from the timing table of the addendum
(logs/13_addendum_timing_table.py) and from the hashes of the files themselves. Nothing is
typed in by hand. The file it writes is a draft: it is not the lock file, and this script
never writes continual/PREREG_R4.md.

Run from the repo root, after summarize_round4.py:
  python -I continual/results/round4/logs/14_build_prereg_draft.py
"""
import hashlib
import json
import os
import sys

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
    a("# 2. Baseline (a) at its dev-best audit size for claim 1 and for claim 2. On the MNIST benchmarks")
    a("#    the unchanged round-3 arm; on Split CIFAR-10 the round-3 recipe on raw 8-bit inputs.")
    for b in S.BENCHMARKS:
        for n in sizes[b]:
            a(f"$PY continual/run_round4.py --benchmark {b} --baseline r3 --audit {n} --seeds $SEEDS --heldout")
    for n in sizes[CIFAR]:
        a(f"$PY continual/run_round4.py --benchmark {CIFAR} --codec u8 --audit {n} --seeds $SEEDS --heldout")
    a("")
    a("# 3. The control: uncertified replay on the same 1-bit rows. Reported, not in any rule.")
    for b in ALL:
        a(f"$PY continual/run_round4.py --benchmark {b} --control --seeds $SEEDS --heldout")
    a("")
    a("# Baseline (b), lid, is not run: it was not reproduced against its paper's numbers, and no")
    a("# claim of beating it is made (addendum 1, section D).")
    a("")
    a("# 4. Score. Prints the two claims separately, each with its rule and its validity check, the")
    a("#    result on Split CIFAR-10 next to them, and the accuracy cost of certification.")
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
    sizes = {b: sorted({S.HELDOUT_A[1][b], S.HELDOUT_A[2][b]}, reverse=True) for b in ALL}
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
    w("This draft replaces the draft of commit `28037c9`. It follows `DECLARATION.md` and")
    w("`DECLARATION_ADDENDUM_1.md`. Section 11 lists what changed and why.\n")

    w("## 1. What is tested\n")
    w("Two claims, each with its own rule. They are never merged.\n")
    w("- **Claim 1 (per-task floors, shared 95%).** For each run, one floor per task seen, after")
    w(f"  every task: {n_floors['split']} floors on Split-MNIST and on Split CIFAR-10, {n_floors['permuted']} on Permuted-MNIST. All floors of a")
    w("  run hold at once with probability at least 95%, each computed at 0.05 divided by the")
    w("  number of floors. **F1** is the mean, over old tasks, of the final system's floors.")
    w("- **Claim 2 (one bound on the average).** One 95% lower bound on the unweighted mean of the")
    w("  final system's true accuracy over old tasks. **F2** is that bound. It is not a per-task")
    w("  floor and says nothing about any single task.\n")
    w("The frozen variant is tested against baseline (a) at matched total memory (2000 examples in")
    w("bytes) on three benchmarks: Split-MNIST and Permuted-MNIST, which the declaration names, and")
    w("Split CIFAR-10, which addendum 1 added. An uncertified control is run next to it and is")
    w("not part of any rule. Baseline (b) is not tested against (section 3).\n")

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
    w("- Bounds: Clopper-Pearson per task for claim 1; pooled Clopper-Pearson (with the guard in")
    w("  `bounds_round4.py`) for claim 2.\n")
    w("| Benchmark | Budget, bytes | Bytes per stored example | Replay slots | Replay rows | Audit examples | Outcome log | Counts | Total charged |")
    w("|---|---|---|---|---|---|---|---|---|")
    for b in ALL:
        by = V[b]["bytes"]
        w(f"| {ALL[b]} | {by['budget']:,} | {by['replay'] // V[b]['replay_slots']} | {V[b]['replay_slots']:,} | {by['replay']:,} | {by['audit']:,} | "
          f"{by['outcome_log']:,} | {by['counts']:,} | {by['total']:,} |")
    w("")

    w("## 3. Baseline, control, and what is not compared\n")
    w("- **Baseline (a): the round-3 arm** at its dev-best audit size for each claim.")
    for b in ALL:
        how = "the unchanged round-3 arm" if b in S.BENCHMARKS else "the round-3 recipe on raw 8-bit inputs through the round-4 arm, because the round-3 arm is fixed to 784 inputs"
        w(f"  - {ALL[b]}: {S.HELDOUT_A[1][b]} audit examples per task for claim 1 and {S.HELDOUT_A[2][b]} for claim 2 ({how}).")
    w("  Baseline (a) is not charged for its example ids (7 bytes per replay slot), as in round 3.")
    w("  That is in its favour.")
    w("- **Control: uncertified replay on the same 1-bit rows.** The same learner, every byte of the")
    w("  budget in replay rows, no audit examples, no ids, no log, no floors. It is run on every")
    w("  benchmark and reported as the accuracy cost of certification. It is not in any rule.")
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
    w("- **No verdict.** Scoring gives no verdict, and neither claim is established, if any run is")
    w("  missing, ended with an error, or recorded a disjointness violation, or if any record is")
    w("  not a held-out run of the frozen code under the declaration, the addendum and one lock")
    w("  file (section 7). This includes the runs on Split CIFAR-10 and the control runs.")
    w("  A run that was interrupted before it wrote its file may be run. A run that wrote an error")
    w("  record is not run again.\n")

    w("## 5. Rules\n")
    w("Means are over the 20 held-out seeds, unrounded.\n")
    w("- **Claim 1 holds on held-out** if F1 of the frozen variant is at least 3.0 points above F1")
    w(f"  of baseline (a) on {TWO}, **and** the validity check for claim 1")
    w("  passes on both. These are the two benchmarks of the declaration.")
    w("- **Claim 2 holds on held-out** if the same is true with F2 and the validity check for")
    w("  claim 2.")
    w("- **Split CIFAR-10 is stated next to each verdict**, whichever way it comes out: whether the")
    w("  same rule is met there, and whether it is met on all three benchmarks. The addendum says")
    w("  the CIFAR result does not replace the declared verdict. Whether a claim should need all")
    w("  three is an open point for the owner (section 10, point 1).")
    w("- **Validity check.** Claim 1: per benchmark, count the runs in which a floor of the final")
    w("  system on an old task is above that task's test accuracy. Claim 2: count the runs in")
    w("  which F2 is above the mean test accuracy on old tasks. More than 3 such runs out of 20 on")
    w("  a benchmark means the certificate failed there, and the claim is reported as failed there")
    w("  whatever its margin.")
    w("- **Cost of certification** is reported per benchmark: the control's accuracy minus the")
    w("  variant's, over all tasks and over old tasks. It decides nothing.")
    w("- Each claim is reported on its own, with its own verdict. A result for claim 2 is never")
    w("  presented as a per-task floor.")
    w("- No rerun, no re-scoring with another bound, no change to the frozen variant afterwards.\n")

    w("## 6. Dev results this draft rests on (optimistic)\n")
    w("Means over dev seeds 0 to 4, in points. Wall seconds are per run, from runs made one process")
    w("at a time. They include the harness measuring test accuracy after every task, which is slower")
    w("for the audited arms (integer inference) than for the control (`logs/16_wall_breakdown.txt`).\n")
    w("| Benchmark | What | F1 | F2 | Test accuracy, old tasks | Accuracy, all tasks | Wall s |")
    w("|---|---|---|---|---|---|---|")
    for b in ALL:
        w(f"| {ALL[b]} | frozen variant | {p(V[b]['F1'])} | {p(V[b]['F2'])} | {p(V[b]['test_old'])} | {p(V[b]['acc'])} | {walls[(b, 'variant')]:.1f} |")
        for c in ("1", "2"):
            a = A[b][c]
            w(f"| {ALL[b]} | baseline (a) for claim {c}, {a['audit_per_task']} audit examples per task | {p(a['F1'])} | {p(a['F2'])} | "
              f"{p(a['test_old'])} | {p(a['acc'])} | {walls[a_what(b, a['audit_per_task'])]:.1f} |")
        w(f"| {ALL[b]} | control (certifies nothing) | none | none | {p(C[b]['test_old'])} | {p(C[b]['acc'])} | {walls[(b, 'control')]:.1f} |")
    w("")
    for c, key in ((1, "F1"), (2, "F2")):
        w(f"- **Rule {c} against baseline (a) on dev: {word(two[c])} on the two declared benchmarks; {word(met[c][CIFAR])} on Split")
        w(f"  CIFAR-10; {word(three[c])} on all three.** {key} minus baseline (a), seed by seed:")
        for b in ALL:
            mg = add[b][f"margin{c}"]
            z = (mg["mean"] - S.MARGIN) / mg["se"]
            w(f"  - {ALL[b]}: {seeds(mg['per_seed'])}. Mean {mg['mean']:.2f}, standard error {mg['se']:.2f}: "
              f"{abs(z):.1f} standard errors {'above' if z >= 0 else 'below'} 3.00.")
    w("- Certification costs this much accuracy over all tasks (control minus variant): "
      + "; ".join(f"{ALL[b]} {sgn(add[b]['cost_acc']['mean'])}" for b in ALL) + ".")
    w("- Runs in which a floor of the frozen variant is above test accuracy on dev: "
      + ", ".join(f"{ALL[b]} {V[b]['runs_with_floor_above_test']} of 5" for b in ALL) + ".")
    w("  Runs with F2 above mean old-task test accuracy: "
      + ", ".join(f"{ALL[b]} {V[b]['runs_with_f2_above_test']} of 5" for b in ALL) + ".")
    w(f"- The disjointness assertion fired in 0 of {5 * len(ALL)} runs of the frozen variant.\n")
    w("These numbers are optimistic. On the MNIST benchmarks the variant's design was chosen among")
    w("five attempts on the same five seeds, and attempt 6 is that design with its memory charged.")
    w("On Split CIFAR-10 one configuration was run, with nothing tuned.\n")

    w("## 7. Code that is fixed\n")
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

    w("## 8. Cost\n")
    w("No paid compute. CPU only. One seed takes about "
      + ", ".join(f"{per_seed[b]:.0f} s on {ALL[b]}" for b in ALL) + ",")
    w(f"so the 20 held-out seeds take about {hours:.1f} hours on the machine used here, one process at a time.\n")

    w("## 9. Limitations to carry into any report of the result\n")
    reuse = V["permuted"]
    w("- **Permuted-MNIST reuses images.** Every task uses the same MNIST images under its own")
    w("  pixel order. An audit example of one task is the same image, differently permuted, as a")
    w(f"  training example of the other tasks ({reuse['audit_images_trained_elsewhere']:,} of {reuse['audit_examples']:,} audit examples in the dev runs of")
    w("  the frozen variant). Audit examples are disjoint from training as (task, image) pairs,")
    w("  not as images. On Split-MNIST and Split CIFAR-10 there is no such reuse.")
    w("- **Claim 2 on Permuted-MNIST assumes independent audit outcomes across tasks**, but two old")
    w("  tasks' audit sets share images (207 to 216 pairs of outcomes among 5,400 on dev seeds;")
    w("  `logs/07_audit_image_overlap.txt`, which depends only on the seed and the audit size). If")
    w("  the two outcomes of one image were perfectly correlated, the 5% would be at most 5.67%;")
    w("  lowering F2 by 0.04 points would restore it. Claim 1 is not affected.")
    w("- **The audit pools are the same for dev and held-out seeds.** A held-out seed draws new")
    w("  audit examples from the pools the dev seeds drew from, and trains with new randomness. It")
    w("  does not test new pools. The test splits are also the same.")
    w("- **The floors refer to the 1-bit system**, not to a model on raw inputs.")
    w("- **The control shows what certification costs in accuracy** (section 6). The control")
    w("  certifies nothing, so this is the price of having floors at all.")
    w("- **The memory count leaves out optimiser state** (Adam's moments) and the two lookup tables")
    w("  of the disjointness check ("
      + ", ".join(f"{V[b]['bytes']['assertion_tables_not_charged']:,} bytes on {ALL[b]}" for b in ALL) + "), for every arm.")
    w("- **Baseline (a) is this project's own earlier arm.** With baseline (b) not reproduced, the")
    w("  held-out run compares the variant with no method from outside the project.")
    w("- **Small scale**: three benchmarks, one architecture. On Split CIFAR-10 the model is an MLP.")
    w(f"  Accuracy over all tasks on dev there: frozen variant {p(V[CIFAR]['acc'])}, control {p(add[CIFAR]['control']['acc'])},")
    w("  baseline (a) " + " and ".join(f"{p(add[CIFAR]['a_cells'][str(a)]['acc'])} ({a} audit examples per task)" for a in sizes[CIFAR])
      + "; chance is 10.00.\n")

    w("## 10. Open points for the owner before locking\n")
    w("Each is a choice the declaration and the addendum do not settle. Strike or change any of")
    w("them before locking.\n")
    w("1. **Which benchmarks decide a claim.** This draft keeps the declared verdict on the two MNIST")
    w("   benchmarks and states Split CIFAR-10 next to it. On dev, rule 1 is "
      f"{word(two[1])} on the two and {word(met[1][CIFAR])} on")
    w(f"   Split CIFAR-10; rule 2 is {word(two[2])} on the two and {word(met[2][CIFAR])} on Split CIFAR-10. The owner may want a claim to need all")
    w("   three. The scoring prints both verdicts, so this is a choice of wording, to be made before locking.")
    w("2. **No outside baseline.** Baseline (b) is not reproduced and is left out of the held-out")
    w("   run. Options: accept that; keep it in the run as a labelled record with no claim; or")
    w("   wait for the authors' code or another published method.")
    w("3. **The disjointness check's lookup tables are not charged** (addendum, section A). Charging")
    w("   them would put every audited arm over the budget, baseline (a) included. An exact check")
    w("   that needs no table is possible, because ids are stored with the examples, and is slower.")
    w("4. **Baseline (a) is not charged for its ids.** Charged, it would lose replay slots. Leaving")
    w("   it as it is favours the baseline.")
    w("5. **Validity check on the frozen variant only.** The baselines' counts are printed next to")
    w("   their floors but do not decide anything.")
    thin = []
    for c in (1, 2):
        for b in ALL:
            mg = add[b][f"margin{c}"]
            z = (mg["mean"] - S.MARGIN) / mg["se"]
            if abs(z) < 2.0:
                thin.append(f"rule {c} on {ALL[b]} ({mg['mean']:+.2f}, {abs(z):.1f} standard errors {'above' if z >= 0 else 'below'} 3.00)")
    w("6. **Margins within two standard errors of the 3.00 bar on dev**: " + ("; ".join(thin) if thin else "none") + ".")
    w("   A held-out result on the other side of the bar is a realistic outcome for these.")
    if two[2]:
        w("7. **Both claims are in the run.** Rule 2 is met on dev on the two declared benchmarks.")
        w("   The owner may still prefer to preregister one claim only.")
    else:
        w("7. **Claim 2 is not expected to hold.** Rule 2 is not met on dev on the two declared benchmarks.")
        w("   The owner may prefer to preregister claim 1 only.")
    w("8. **A weak spot in `lid.py` is reported and not patched.** A box search can end with no saved")
    w("   box, and the model is then unprotected for the next task. No committed run met it. A patch")
    w("   is proposed in `lid_reproduction/NOTES.md`. With baseline (b) out of the run it decides")
    w("   nothing here; whether to patch the baseline is the owner's call.")
    w("9. **The ids of stored audit examples are charged, though nothing reads them.** The")
    w("   disjointness check uses its lookup tables. The charge is 4 bytes for each of the 600 audit")
    w("   examples per task and it only costs the frozen variant replay rows. Dropping the charge")
    w("   would be a new variant, so it is kept.")
    w("10. **A margin of exactly 3.00 points.** The rule is \"at least 3.0\". A margin that is 3.00 on")
    w("    paper can come out a hair under 3.00 in floating point and read as not met. The rule code")
    w("    is unchanged since the declaration. The owner may want to say how such a tie is read.\n")

    w("## 11. What changed since the draft of commit `28037c9`\n")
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
