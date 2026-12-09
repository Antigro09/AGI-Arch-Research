"""Prints the lines of note N22 of LOG.md that carry numbers of the held-out run, from
heldout/summary_heldout.json (written by the locked scoring code), the held-out records and
20_check_heldout.txt, so that no number in the log is copied by hand. Standard library only.

  python -I continual/results/round4/logs/21_heldout_log_entry.py

The output was appended to ../LOG.md as it is. It changes no file.
"""
import json
import os

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT4 = os.path.dirname(HERE)
HELD = os.path.join(ROOT4, "heldout")
NAMES = {"split": "Split-MNIST", "permuted": "Permuted-MNIST", "split_cifar10": "Split CIFAR-10"}
DECIDING = ("split", "permuted")
FROZEN_DIR = {"split": "runs/b1_a600_r99_charged", "permuted": "runs/b1_a600_r99_charged",
              "split_cifar10": "runs/b1_a600_r385_charged"}
SEEDS = range(100, 120)

s = json.load(open(os.path.join(HELD, "summary_heldout.json")))
text = open(os.path.join(HELD, "SUMMARY_HELDOUT.md")).read()
r1 = s["rule1"]
assert s["complete"] is True and s["missing"] == [] and s["provenance"] == [] and s["claims"] == [1] and s["rule2"] is None
assert s["baseline_b_used"] is False


def p(x):
    return f"{100 * x:.2f}"


def line(b):
    c = s["benchmarks"][b]
    m = r1["margins"][b]["over_a"]
    assert list(r1["margins"][b]) == ["over_a"]
    assert f"{m:+.2f} points over baseline (a)" in text, b  # the printed summary says the same
    return (f"{NAMES[b]}: F1 {p(c['frozen']['F1'])} (over seeds: {p(c['frozen']['F1_range'][0])} to {p(c['frozen']['F1_range'][1])}) "
            f"against {p(c['a_claim1']['F1'])} for baseline (a) with {c['a_claim1']['audit_per_task']} audit examples per task. "
            f"Margin {m:+.2f} points (unrounded {m!r}). Runs with a floor above test accuracy: {r1['bad_runs'][b]} of 20.")


print("- **As the locked rule scores it** (`summary_heldout.json`: complete, no run missing, no record refused):")
for b in DECIDING:
    print(f"  - {line(b)}")
met = all(r1["margins"][b]["over_a"] >= 3.0 for b in DECIDING)
valid = all(r1["bad_runs"][b] <= 3 for b in DECIDING)
assert met is r1["margin_met"] and valid is r1["valid"] and (met and valid) is r1["holds"]
print(f"  - Margin of at least 3.0 points on both: {'yes' if met else 'no'}. Validity check (at most 3 such runs of 20) on both: "
      f"{'passed' if valid else 'failed'}.")
verdict = "**Claim 1 holds on held-out.**" if r1["holds"] else "**Claim 1 does not hold on held-out.**"
assert verdict in text
print(f"  - {verdict}")
pb = r1["per_benchmark"]["split_cifar10"]
print(f"  - Secondary, decides nothing. {line('split_cifar10')} The same rule there: {'met' if pb['holds'] else 'not met'}.")

print("- **Accuracy over all tasks with wall time per run next to it** (means over the 20 seeds; points and seconds):")
for b in NAMES:
    c = s["benchmarks"][b]
    print(f"  - {NAMES[b]}: frozen variant {p(c['frozen']['acc'])} in {c['frozen']['wall']:.0f} s; baseline (a) {p(c['a_claim1']['acc'])} "
          f"in {c['a_claim1']['wall']:.0f} s; uncertified control {p(c['control']['acc'])} in {c['control']['wall']:.0f} s.")
print("- **Test accuracy on old tasks** (what the validity check compares the floors with; points):")
for b in NAMES:
    c = s["benchmarks"][b]
    print(f"  - {NAMES[b]}: frozen variant {p(c['frozen']['test_old'])}; baseline (a) {p(c['a_claim1']['test_old'])}; control {p(c['control']['test_old'])}.")
print("- **Cost of certification** (control minus frozen variant, points; decides nothing):")
for b in NAMES:
    k = s["cost"][b]
    print(f"  - {NAMES[b]}: {k['acc']:+.2f} over all tasks, {k['test_old']:+.2f} over old tasks.")
print("- **Baseline (a)'s own runs with a floor above test accuracy** (printed; the validity check is on the frozen variant): "
      + ", ".join(f"{NAMES[b]} {s['benchmarks'][b]['a_claim1']['runs_with_floor_above_test']} of 20" for b in NAMES) + ".")

reuse, drawn, viol, n = {}, {}, 0, 0
for b in NAMES:
    recs = [json.load(open(os.path.join(HELD, FROZEN_DIR[b], b, f"s{seed}.json"))) for seed in SEEDS]
    reuse[b] = sum(r["audit_examples_whose_image_was_trained_in_another_task"] for r in recs)
    drawn[b] = sum(r["arm_extra"]["audit_examples_total"] for r in recs)
for dirpath, _, files in os.walk(HELD):
    for f in files:
        if f.startswith("s1") and f.endswith(".json"):
            r = json.load(open(os.path.join(dirpath, f)))
            n += 1
            viol += r.get("arm_extra", {}).get("disjointness", {}).get("violations", 0)
print(f"- **Disjointness assertion:** on in every run; violations recorded in the {n} records: {viol}.")
print("- **Image reuse in the frozen variant's held-out runs** (audit examples whose image was trained in another task, of those drawn): "
      + "; ".join(f"{NAMES[b]} {reuse[b]:,} of {drawn[b]:,}" for b in NAMES) + ".")

print("- **Independent check** (`logs/20_check_heldout.py`, standard library only, its own Clopper-Pearson floor; output in "
      "`logs/20_check_heldout.txt`):")
for ln in open(os.path.join(HERE, "20_check_heldout.txt")).read().splitlines():
    if ln.strip():
        print(f"      {ln.strip()}")
