"""Assemble REPORT.md: narrative below, tables cut from SUMMARY_ROUND3.md, and every number in
the narrative read from summary_round3.json (written by summarize_round3.py --json).
Usage: python 06_build_report.py <SUMMARY_ROUND3.md> <summary_round3.json> <REPORT.md> [<logs dir>]"""
import json
import sys

summary_path, facts_path, out_path = sys.argv[1], sys.argv[2], sys.argv[3]
F = json.load(open(facts_path))
C = F["cells"]

# --- tables from the summary --------------------------------------------------------------
sections, cur, sub = {}, None, None
for line in open(summary_path):
    line = line.rstrip("\n")
    if line.startswith("## "):
        cur, sub = line[3:].strip(), None
    elif line.startswith("### "):
        sub = line[4:].strip()
    elif cur and line.startswith("|") and not set(line) <= set("|- "):
        sections.setdefault((cur, sub), []).append([c.strip() for c in line.strip("|").split("|")])


def find(prefix, sub=None, nth=0):
    keys = [k for k in sections if k[0].startswith(prefix) and k[1] == sub]
    return sections[keys[0]] if keys else None


def split_tables(rows):
    """A section can hold several tables; a new one starts at each header row."""
    return rows


def table(prefix, cols=None, sub=None, rename=None, where=None, first_header=None):
    rows = find(prefix, sub)
    if not rows:
        return "_(not available)_"
    if first_header is not None:  # pick the table whose header starts with this cell
        start = next(i for i, r in enumerate(rows) if r[0] == first_header)
        end = next((i for i in range(start + 1, len(rows)) if rows[i][0] in HEADERS and rows[i][0] != first_header), len(rows))
        rows = rows[start:end]
    head, body = rows[0], rows[1:]
    cols = cols or head
    idx = [head.index(c) for c in cols]
    if where:
        body = [r for r in body if where(dict(zip(head, r)))]
    names = [(rename or {}).get(c, c) for c in cols]
    out = ["| " + " | ".join(names) + " |", "|" + "---|" * len(names)]
    out += ["| " + " | ".join(r[i] for i in idx) + " |" for r in body]
    return "\n".join(out)


HEADERS = {"Benchmark", "Reading", "Audit size", "Total memory"}


# --- numbers for the narrative --------------------------------------------------------------
def c(bench, a, M):
    return C[f"{bench}|{a}|{M}"]


def p(x, signed=False):
    return f"{100 * x:+.2f}" if signed else f"{100 * x:.2f}"


def p1(x):
    return f"{100 * x:.1f}"


def cells_of(bench, max_memory=None, memory=None):
    out = []
    for key, d in C.items():
        b, a, M = key.split("|")
        a, M = int(a), int(M)
        if b == bench and (max_memory is None or M <= max_memory) and (memory is None or M == memory):
            out.append((a, M, d))
    return sorted(out, key=lambda t: (t[1], t[0]))


def best_gap(bench, key="gap_P"):
    return min(cells_of(bench, max_memory=2000), key=lambda t: t[2][key])


def gap_range(a, key="gap_P"):
    v = [d[key] for b in ("split", "permuted") for aa, M, d in cells_of(b) if aa == a]
    return f"{p1(min(v))} to {p1(max(v))}"


NAMES = {"split": "Split-MNIST", "permuted": "Permuted-MNIST"}


def free_ok_early(key):
    return all(F["verdict"][key][b] for b in NAMES)


sa, sM, sd = best_gap("split")
pa, pM, pd = best_gap("permuted")
sA = best_gap("split", "gap_A")
pA = best_gap("permuted", "gap_A")
sE = best_gap("split", "gap_E")
pE = best_gap("permuted", "gap_E")
E100s, E100p = c("split", 100, 2000), c("permuted", 100, 2000)
assert [100, 2000] in F["verdict"]["E"], "section 4 describes reading E at audit 100, memory 2000"
assert not F["verdict"]["A"] and not free_ok_early("A+C") and not F["verdict"]["B"] and not F["verdict"]["D"]
assert sA[2]["gap_A"] <= 0.05 < pA[2]["gap_A"], "section 4 says A passes the gap on Split-MNIST only"
declared = F["verdict"]["declared"]
assert not declared, "the narrative below is written for a negative result; rewrite it if the rule is met"
runs = F["runs"]
n_runs = sum(r["finished"] for r in runs.values())
n_err = sum(r["errors"] for r in runs.values())
n_fired = sum(r["assertion_fired"] for r in runs.values())
n_over = sum(r["over_budget"] for r in runs.values())
rows_checked = sum(d["rows_checked"] for d in C.values())
audit_drawn = sum(d["audit_drawn"] for d in C.values())
floors = sum(d["floors"] for d in C.values())
above = {k: sum(d[f"above_{k}"] for d in C.values()) for k in ("P", "B", "A")}
above_by = {b: {k: sum(d[f"above_{k}"] for key, d in C.items() if key.startswith(b + "|")) for k in ("P", "A")}
            for b in NAMES}
floors_by = {b: sum(d["floors"] for key, d in C.items() if key.startswith(b + "|")) for b in NAMES}
cross = {b: sum(d["cross_task"] for key, d in C.items() if key.startswith(b + "|")) for b in NAMES}
drawn = {b: sum(d["audit_drawn"] for key, d in C.items() if key.startswith(b + "|")) for b in NAMES}
twins = sum(d["twins"] for d in C.values())
shift = {b: [d["test_old"] - d["audit_acc_old"] for key, d in C.items() if key.startswith(b + "|")] for b in NAMES}
shift_big = {b: [d["test_old"] - d["audit_acc_old"] for key, d in C.items()
                 if key.startswith(b + "|") and int(key.split("|")[1]) >= 100] for b in NAMES}
hashes = sorted({h for r in runs.values() for h in r["code_hashes"]})
max_units = max(d["units_ratio"] for d in C.values())
worst_give = max(((key, -d["diff"]) for key, d in C.items() if d["diff"] is not None), key=lambda t: t[1])
wb, wa, wM = worst_give[0].split("|")
free = F["verdict"]


def where(h):
    return ", ".join(f"audit {a} at memory {M}" for a, M in h) if h else "nowhere"


def yes(flag):
    return "yes" if flag else "no"


def free_ok(key):
    return all(free[key][b] for b in NAMES)


def wall(path):
    try:
        secs = int(open(path).read().strip().split()[-1])
    except (OSError, ValueError):
        return "not recorded"
    return f"{secs // 60} min {secs % 60} s"


LOGS = sys.argv[4] if len(sys.argv) > 4 else None
WALL_SPLIT = wall(f"{LOGS}/03_split_wall.txt") if LOGS else "not recorded"
WALL_PERM = wall(f"{LOGS}/05_permuted_wall.txt") if LOGS else "not recorded"
SEVEN = table("Verdict against the declared rule")
CURVE_S = table("The curve: every cell", sub="Split-MNIST")
CURVE_P = table("The curve: every cell", sub="Permuted-MNIST")
PER_S = table("Gap per old task", sub="Split-MNIST")
PER_P = table("Gap per old task", sub="Permuted-MNIST")
SPLITS = table("Where the gap comes from")
READ = table("Other readings", first_header="Benchmark")
READ_V = table("Other readings", first_header="Reading")
DISJ = table("Floors above test accuracy")
COMPUTE = table("Compute and wall time")
BASE = table("Replay baselines used")

text = f"""# Round 3 report: certification cost curve

Written 2026-12-08. Branch `claude/project-thread-6cclqc` (PR 2), not merged. Dev seeds 0 to 4 only;
held-out seeds stay closed; `PREREG_S1.md` not created. The rules were committed in
[DECLARATION.md](DECLARATION.md) before any code (commit `056a7e5`; one line naming the base
revision was corrected in `9aafc5b`, also before any code) and the file has not been edited since.
Full tables: [SUMMARY_ROUND3.md](SUMMARY_ROUND3.md). Values are in points (percentage points of
accuracy), means over seeds 0 to 4, unless stated.

## 1. Verdict

**Negative result.** By the declared rule, no audit size with a total memory of at most 2000 brings
the mean gap between real accuracy and the certified floor to 5 points or less on both benchmarks.
It is not met on either benchmark alone.

- **Closest within total memory 2000**: {p(sd["gap_P"])} points on Split-MNIST ({sa} audit examples per
  task, {sd["replay_slots"]} replay slots) and {p(pd["gap_P"])} points on Permuted-MNIST ({pa} per task,
  {pd["replay_slots"]} replay slots).
- **Accuracy is not what fails.** At those two cells the arm is {p(-sd["diff"])} and {p(-pd["diff"])}
  points behind replay with all 2000 examples in the buffer, inside the 5 points allowed. The gap
  condition fails in every cell with total memory at most 2000.
- **What it takes to get under 5 points**: 500 audit examples per task, {p(c("split", 500, 10000)["gap_P"])}
  points on Split-MNIST and {p(c("permuted", 500, 10000)["gap_P"])} on Permuted-MNIST. That is 2,500 and
  5,000 stored examples for audit alone, more than the whole budget of 2000, so those cells were run at
  total memory 10000 and cannot satisfy the rule.
- **Predicted before any run.** Section 10 of the declaration worked out from the bound alone that the
  rule was out of reach on Permuted-MNIST under this reading. The runs agree.
- **One labelled reading would meet the rule; the other four would not** (section 4). If "the floor"
  is a single bound on the average accuracy over the old tasks (reading E) instead of one floor per
  task, the rule is met in the same cell on both benchmarks
  ({where(free["E"])}). That is a weaker
  certificate: it says nothing about any single task. The declaration fixed the per-task reading for
  the verdict, so the verdict is negative; which certificate is wanted is the owner's call.

The seven cells that exist on both benchmarks with total memory at most 2000:

{SEVEN}

## 2. The curve

![Mean gap against audit size](gap_vs_audit_size.svg)

- **The gap is set by the audit size, hardly by anything else.** Across all budgets and both benchmarks
  the mean gap is {gap_range(10)} points with 10 audit examples per task, {gap_range(25)} with 25,
  {gap_range(50)} with 50, {gap_range(100)} with 100, {gap_range(200)} with 200 and {gap_range(500)}
  with 500.
- **Almost all of the gap is the bound itself**, not a difference between audit examples and test
  set (section 3).
- **Accuracy given up is small while audit takes a small share of memory, and large when it does
  not.** The worst cell is {NAMES[wb]} at total memory {wM} with {wa} audit examples per task
  ({c(wb, int(wa), int(wM))["audit_total"]} of {wM} examples in audit): {p(worst_give[1])} points behind replay.

Split-MNIST (5 tasks):

{CURVE_S}

Permuted-MNIST (10 tasks):

{CURVE_P}

"Accuracy given up" is replay accuracy minus the arm's accuracy, paired by seed; a negative value
means the arm scored higher. "Replay accuracy" is the `er` arm with all of the total memory in its
buffer.

Gap per old task, Split-MNIST:

{PER_S}

Gap per old task, Permuted-MNIST:

{PER_P}

## 3. Where the gap comes from

The mean gap splits exactly into (audit accuracy minus floor), which is what the bound costs at
that audit size, and (test accuracy minus audit accuracy).

{SPLITS}

- With 100 or more audit examples per task the second part is between
  {p(min(shift_big["split"]), True)} and {p(max(shift_big["split"]), True)} points on Split-MNIST and
  between {p(min(shift_big["permuted"]), True)} and {p(max(shift_big["permuted"]), True)} on
  Permuted-MNIST. With fewer examples it is noisier
  ({p(min(shift["split"] + shift["permuted"]), True)} to {p(max(shift["split"] + shift["permuted"]), True)}
  over all cells).

## 4. Other readings (labelled; none of them decides the verdict)

The declaration fixed one reading for the verdict and named five others to report. Mean gap under
each, from the same runs:

{READ}

Would the rule be met?

{READ_V}

- **A (each floor is its own 95% bound, the most literal reading)**: the smallest mean gap within
  total memory 2000 is {p(sA[2]["gap_A"])} on Split-MNIST (audit {sA[0]}, memory {sA[1]}), which is under
  5, and {p(pA[2]["gap_A"])} on Permuted-MNIST (audit {pA[0]}, memory {pA[1]}), which is not. So the rule is
  not met under A, with the declared pairing or with free pairing.
- **B and D** change the numbers by a few points and no outcome.
- **E (one floor for the average over old tasks)** is far tighter because it pools the audit
  examples of all old tasks into one bound. At audit 100 and memory 2000 the mean gap is
  {p(E100s["gap_E"])} on Split-MNIST and {p(E100p["gap_E"])} on Permuted-MNIST, with the arm
  {p(-E100s["diff"])} and {p(-E100p["diff"])} points behind replay, so the rule's two conditions hold on
  both benchmarks.
- **What E does not give.** It certifies the average only. In that same cell the pooled floor is
  {p(E100s["floor_E"])}% on Split-MNIST while the weakest old task tests at {p(min(E100s["per_task_test"]))}%
  (mean of seeds); the test accuracy of a single task is below the pooled floor in
  {E100s["tasks_below_floor_E"]} of {E100s["old_task_floors"]} task-seed pairs on Split-MNIST and
  {E100p["tasks_below_floor_E"]} of {E100p["old_task_floors"]} on Permuted-MNIST.
- **Is E a valid floor for the average?** The declaration cited a result from memory for this. It was
  checked afterwards by exact enumeration over accuracy vectors with unequal per-task accuracies: the
  largest probability that the pooled floor exceeds the true average was at most 5%
  ([logs/07_reading_E_check.txt](logs/07_reading_E_check.txt)). That check is post hoc arithmetic, not a
  run, and it covers the cases it lists, not every case.

## 5. Disjointness

- **The assertion never fired**: {n_fired} of {n_runs} runs. It checked {rows_checked:,} training rows
  (every row of every gradient step, new and replayed) against {audit_drawn:,} audit examples.
- **It can fire.** The unit tests include a learner that replays audit rows; the assertion stops it
  before the gradient step, and the runner then writes a marker and exits with status 3
  ([logs/01_tests.log](logs/01_tests.log)).
- **The audit cannot reach the learner.** A test shows that drawing different audit examples leaves
  the trained weights bit-identical, and another that the learner is bit-identical to the unchanged
  `Replay` class with the same buffer size.
- **Stated in the declaration, now counted**: on Permuted-MNIST the image behind {cross["permuted"]:,} of
  {drawn["permuted"]:,} audit examples was also in the training data of another task, under a different
  pixel order. On Split-MNIST the count is {cross["split"]:,} of {drawn["split"]:,}. This comes from how
  `data.py` builds Permuted-MNIST and was not changed.
- **Pixel twins**: {twins} audit examples have a pixel-identical twin with the same label in the same
  task's training data.

{DISJ}

**Floors above test accuracy.** Under the declared reading, {above["P"]} of {floors:,} floors
{"was" if above["P"] == 1 else "were"} above the test accuracy of the same model on the same task ({above_by["split"]["P"]} on Split-MNIST,
{above_by["permuted"]["P"]} on Permuted-MNIST). Under reading A, where each floor is allowed to fail 5% of
the time, {above["A"]} of {floors:,} were ({above_by["split"]["A"]} of {floors_by["split"]:,} and
{above_by["permuted"]["A"]} of {floors_by["permuted"]:,}). Test accuracy is itself measured on a finite
test set, so a floor slightly above it is not proof that the bound failed.

## 6. What ran, what failed

- **Tests**: 64 of 64 pass (40 from rounds 1 and 2, 24 new).
- **Smoke test**: passed first time ([logs/02_smoke.log](logs/02_smoke.log)).
- **Grid**: {n_runs} of 145 declared runs finished ({runs["split"]["finished"]} Split-MNIST,
  {runs["permuted"]["finished"]} Permuted-MNIST). Errors: {n_err}. Over the compute budget: {n_over}
  (highest use {max_units:.4f} of budget).
- **Baselines**: 10 new `er` runs at total memory 10000, with the unchanged arm through the unchanged
  `run_dev.py`.
- **Harness files** (`arms.py`, `gate.py`, `data.py`, `run_dev.py`, `summarize.py`) and all round-1 and
  round-2 files are byte-identical to before. Every result file records one hash of the code it ran:
  {", ".join("`" + h[:12] + "`" for h in hashes)}.

{COMPUTE}

{BASE}

## 7. Judgment calls, deviations, and things that looked wrong

Readings fixed in the declaration before any code (each was an open point in the instructions):

1. **"Clopper-Pearson at 95%"** is read as every floor of a run holding at once, which is how
   `gate.py` defines the certificate. Each floor then uses `delta_each` = 0.05/15 on Split-MNIST and
   0.05/55 on Permuted-MNIST. The literal per-floor reading is reported as A.
2. **Floors are per task**, and the mean gap is the average of the per-task gaps on the old tasks at
   the end of the stream. A single floor for the average is reported as E.
3. **Total memory budgets** are round 1's 200, 500 and 2000, plus 10000 so that every audit size could
   be run on both benchmarks. Audit sizes that leave no replay slot in a budget are not run there.
4. **"On both benchmarks"** is read as the same audit size and the same total memory on both. Free
   pairing is reported as C.
5. **Nothing is gated.** The measured model is the learner's current weights with the exact integer
   inference of `gate.py`, as for the round-1 candidate. Its accuracy differs from the float forward
   pass by at most {max(abs(d["int_minus_float"]) for d in C.values()) * 100:.2f} points (cell means).
6. **An example's identity** is (task number, MNIST training-image index).

Deviations from the declared procedure:

1. **Declaration, second commit.** Another session's documentation commit (`cd192e7`) landed on the
   branch just before the declaration was committed. The line naming the base revision was corrected
   in `9aafc5b`. No code or result existed at either commit.
2. **Arithmetic before the declaration.** Section 10 of the declaration was computed before the
   declaration was committed, with the unchanged `clopper_pearson_lb` and committed round-1 results.
   The script was committed with the code ([logs/00_feasibility_arithmetic.py](logs/00_feasibility_arithmetic.py)).
3. **Summary script written late.** The procedure listed it with the code. It was written while the
   Split-MNIST grid was running and committed with the Split-MNIST results. Its verdict logic was
   finished before any Permuted-MNIST result existed; the plot layout and the JSON output were added
   after Split-MNIST results were visible. It only reads result files.
4. **Parallel runs.** Split-MNIST ran as four processes, Permuted-MNIST as five (the fifth was started
   3.5 minutes after the others to shorten the slowest block). Results do not depend on this; wall
   seconds do.
5. **Two git revisions in the result files.** Split-MNIST files name `597af3c`, Permuted-MNIST files
   name `b955c7e` (the commit that added the Split-MNIST results). The code hash in every file is the
   same.
6. **One new test failed on its first run** because the test passed the wrong tasks to a helper. The
   test was fixed; no harness or round-2 file was touched.

Things that looked wrong or are worth knowing. None was fixed:

1. **Permuted-MNIST reuses images across tasks** (section 5). The audit examples are disjoint from
   training data as (task, image) pairs, but not as images. The audit-against-test difference in
   section 3 is the place where an effect of this would show.
2. **Wall time is not matched.** A round-3 run takes about {c("split", 100, 2000)["wall"]:.0f} seconds on
   Split-MNIST and {c("permuted", 100, 2000)["wall"]:.0f} on Permuted-MNIST, against
   {F["replay"]["split|2000"]["wall"]:.1f} and {F["replay"]["permuted|2000"]["wall"]:.1f} for replay.
   Nearly all of it is the exact integer inference on the test sets, which the harness does not
   charge to the ledger. Round 1 reported the same thing for its candidate.
3. **The declared rule could not be met on Permuted-MNIST whatever the learner did.** With 100 audit
   examples per task and 55 floors sharing 5%, the floor is 93.2% even when every audit example is
   correct (arithmetic, section 10 of the declaration). The owner's rule was kept as written.
4. **Reading E leans on a result cited from memory** (Hoeffding 1956) for its validity with unequal
   per-task accuracies. The source was not re-read; the claim was checked numerically instead
   (section 4). That check and its script were added after the results were seen.
5. **Five seeds.** The mean gap moves by several points between seeds at small audit sizes (ranges in
   section 2).

## 8. For the paper outline

Row 5.1, "How the floor tightens with audit size when audit data never touches training", can now
be filled from this report. `docs/PAPER_OUTLINE.md` and `ROADMAP.md` were not edited here.

## Commands, revisions and timings

From the repo root, with the venv of the README (Python 3.12.14, torch 2.15.0, numpy 2.5.5):

```bash
python -m pytest -q continual/tests
python -I continual/run_round3.py --benchmark split --audit 10 --memory 200 --seeds 0 --out continual/results/round3/smoke
python -I continual/run_round3.py --benchmark split --skip-existing
python -I continual/run_dev.py --benchmark split --arms er --memory 10000 --out continual/results/round3/baseline_er
python -I continual/run_round3.py --benchmark permuted --skip-existing
python -I continual/run_dev.py --benchmark permuted --arms er --memory 10000 --out continual/results/round3/baseline_er
python -I continual/summarize_round3.py --json continual/results/round3/summary_round3.json > continual/results/round3/SUMMARY_ROUND3.md
python -I continual/results/round3/logs/06_build_report.py continual/results/round3/SUMMARY_ROUND3.md continual/results/round3/summary_round3.json continual/results/round3/REPORT.md continual/results/round3/logs
```

The grids were split over parallel processes by total memory; the exact command of each process is
the first line of its log in [logs/](logs/).

| Step | Wall time |
|---|---|
| Split-MNIST grid, 80 runs, 4 processes | {WALL_SPLIT} |
| Permuted-MNIST grid, 65 runs, 5 processes, with its 5 baseline runs | {WALL_PERM} |

Commits: `056a7e5` declaration, `9aafc5b` base-revision line, `597af3c` code and tests, `b955c7e`
Split-MNIST results, `cca005c` Permuted-MNIST results; this report, the summary and the plot follow
in the next commit.
"""

open(out_path, "w").write(text)
print(f"wrote {out_path}: {len(text.splitlines())} lines")
