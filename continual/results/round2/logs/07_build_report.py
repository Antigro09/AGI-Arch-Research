"""Assemble MORNING_REPORT.md: narrative below + tables cut from SUMMARY_ROUND2.md.
Usage: python build_report.py <SUMMARY_ROUND2.md> <MORNING_REPORT.md>"""
import sys

summary_path, out_path = sys.argv[1], sys.argv[2]
sections, cur = {}, None
for line in open(summary_path):
    line = line.rstrip("\n")
    if line.startswith("## "):
        cur = line[3:].strip()
        sections[cur] = []
    elif cur and line.startswith("|") and not set(line) <= set("|- "):
        sections[cur].append([c.strip() for c in line.strip("|").split("|")])


def find(prefix):
    keys = [k for k in sections if k.startswith(prefix)]
    return sections[keys[0]] if keys else None


def table(prefix, cols, rename=None, where=None, drop=None):
    rows = find(prefix)
    if not rows:
        return "_(not available)_"
    head, body = rows[0], rows[1:]
    idx = [head.index(c) for c in cols]
    if where:
        body = [r for r in body if where(dict(zip(head, r)))]
    names = [(rename or {}).get(c, c) for c in cols]
    out = ["| " + " | ".join(names) + " |", "|" + "---|" * len(names)]
    out += ["| " + " | ".join(r[i] for i in idx) + " |" for r in body]
    return "\n".join(out)


def bench(b):
    return lambda r: r["benchmark"] == b


has_perm_gap = any(r[0] == "permuted" for r in (find("Diagnostic") or [])[1:])
gap_note = ("" if has_perm_gap else
            "\n\nThe Permuted-MNIST half of this diagnostic was still running when this version of the report was "
            "written; the table shows Split only.")
n_gap = sum(int(r[3].split("/")[1]) for r in (find("Diagnostic") or [])[1:])
n_gap_ok = sum(int(r[3].split("/")[0]) for r in (find("Diagnostic") or [])[1:])

AGAINST = ["M", "arm", "arm ACC %", "replay ACC %", "paired mean", "range", "seeds ahead of replay"]
REN = {"paired mean": "paired mean diff", "range": "seed range", "seeds ahead of replay": "seeds ahead"}
GATE = ["benchmark", "M", "arm", "audit/task", "reject rate", "mean floor", "floors <= 0", "mean acc at finish",
        "mean (acc at finish - floor)", "min margin", "violations"]
GREN = {"mean (acc at finish - floor)": "acc at finish minus floor", "mean acc at finish": "acc at finish",
        "audit/task": "audit per task"}

text = f"""# Round 2 morning report

Written 2026-12-08. Branch `claude/project-thread-6cclqc` (PR 2), not merged. Dev seeds 0-4 only;
held-out seeds untouched; `PREREG_S1.md` not created. Rules and arm definitions were committed in
[DECLARATION.md](DECLARATION.md) (commit `1021b3b`) before any code, and that file has not been
edited since. Full tables: [SUMMARY_ROUND2.md](SUMMARY_ROUND2.md).

## 1. Verdict

**By the declared rule, D works (within 2 points of replay at M=200 and M=500 on both benchmarks), so
the kill rule is not triggered; C also works (M=500); A and B fail.**

Read this before acting on it. C and D reach replay for two reasons: they get more replay data, and
the model is trained on its own audit examples, so the gate mostly stops rejecting (on
Permuted-MNIST, 0 to 10 rejections in about 800 checks per cell). The second reason is also what
makes their certificate invalid (stated in the declaration before the run, confirmed by the
numbers in section 3). Among
the arms whose audit examples are still held out (round 1, A, B), every one trails replay by more
than 5 points in all six cells. So the result is: accuracy can be recovered or the certificate
can be kept, and round 2 found no arm that does both.

{table("Verdicts", ["arm", "verdict", "budgets within 2 points on both benchmarks", "cells below -5 points", "certificate violations"],
       {"certificate violations": "counted violations"})}

"Counted violations" is the harness's measure (test accuracy below floor minus eps). It is 0
everywhere, including for C and D, because the floors are far below real accuracy. It does not
show that the C and D certificates are sound; see section 3.

## 2. Every arm against replay at matched memory

Arm minus replay, percentage points, paired by seed, 5 seeds per cell. Seed range is the lowest
and highest per-seed difference.

**Split-MNIST**

{table("Every arm", AGAINST, REN, bench("split"))}

**Permuted-MNIST**

{table("Every arm", AGAINST, REN, bench("permuted"))}

## 3. Gate rejection rate, floors against real accuracy, floors at or below zero

Floors are over all (seed, task) pairs. "Acc at finish" is the deployed model's test accuracy on a
task right after that task; the next column is how far below it the certified floor sits.

{table("Gate and certificate", GATE, GREN)}

What these numbers say:

- **B tightens the floor but makes the gate stricter.** The gap between real accuracy and the floor
  shrinks (Split: 0.565 to 0.229, 0.358 to 0.171, 0.179 to 0.068; Permuted: 0.794 to 0.558, 0.501 to
  0.330, 0.258 to 0.157, for M = 200, 500, 2000). But the Clopper-Pearson bound falls faster per
  audit error near 100%, so with the same eps it tolerates fewer errors than Hoeffding (table
  below, computed from `gate.py`). At M=2000 accuracy dropped 11 to 13 points against round 1.
  Clopper-Pearson floors cannot go below zero; the zero floors for B are tasks the deployed model
  had not learned at all (0 audit examples correct).
- **A does not change what gets deployed.** The reject rate stays at 0.79 to 0.90 and the deployed
  model stays stale. The learner's own weights are much better than what the gate lets through
  (next table), but they are not certified.
- **C and D: the gate stops rejecting.** On Permuted-MNIST the gate rejected 0 of 805, 10 of 810 and
  1 of 776 checks for C, and 0 of 805, 10 of 810 and 4 of 779 for D (M = 200, 500, 2000). On Split
  the reject rate falls to 0.23 to 0.54 at M=200 and M=500; at M=2000 it is 0.58 for C and 0.75
  for D.

**Audit errors the gate tolerates** (starting from all audit examples correct, eps = 0.02,
`delta_each` = 2.5e-6; computed from the bound functions, not from runs):

| audit examples per task | 10 | 20 | 25 | 50 | 100 | 200 |
|---|---|---|---|---|---|---|
| Hoeffding | 0 | 0 | 0 | 1 | 2 | 4 |
| Clopper-Pearson | 0 | 0 | 0 | 0 | 0 | 1 |

**Forgetting.** On Permuted-MNIST at every budget, and on Split at M=200, C and D forget as much as
plain replay: the worst task drops 6 to 41 points, where the gate is meant to hold the drop on the
audit examples to about 2. On Split at M=500 and M=2000 they forget less than replay. BWT is final
accuracy minus accuracy right after the task, averaged over old tasks; both columns in percentage
points.

{table("Forgetting", ["benchmark", "M", "arm", "BWT", "max forgetting"])}

**Why C and D keep passing the gate (diagnostic added after the Split results, not in the
declaration, used in no rule).** Each cell was run again ({n_gap_ok} of {n_gap} reruns reproduce the
grid result exactly) and the deployed model was scored on its stored audit examples and on the test
set at the end of the stream, for old tasks. With audit reuse (C, D) the deployed model scores
100.00% on its audit examples in every Permuted cell and 88 to 100% on Split, while its test
accuracy on the same tasks is 73 to 94%. Without reuse (A, B) the mean gap is much smaller: -0.6 to
+2.5 points on Split and +0.3 to +5.8 on Permuted.{gap_note}

{table("Diagnostic", ["benchmark", "M", "arm", "audit acc %", "test acc %", "mean (audit - test)", "largest (audit - test)",
                       "pairs with audit acc 100% and test acc below 90%"],
       {"mean (audit - test)": "mean gap", "largest (audit - test)": "largest gap",
        "pairs with audit acc 100% and test acc below 90%": "audit 100% while test below 90%"})}

**A: deployed model against the learner's working weights** (the working weights are uncertified
and used in no rule):

{table("Deployed (certified)", ["benchmark", "M", "arm", "deployed ACC %", "working ACC %", "working minus deployed",
                                 "working minus replay (paired mean)"],
       {"working minus replay (paired mean)": "working minus replay"},
       lambda r: r["arm"] == "A fallback")}

So A's learner, which has half the buffer (the other half pays for audit examples) and is not
reverted by the gate, trails replay by 2.6 to 11.0 points. What the gate lets through is a further
11 to 23 points lower.

## 4. Ablation: which single change helped most

**C (audit reuse), by a wide margin: +19.49 points on average against the round-1 candidate, better
in 6 of 6 cells.** A averaged -2.80 (better in 1 of 6) and B averaged -3.43 (better in 2 of 6, equal
in 2). D is C plus about half a point (+19.93).

{table("Ablation", ["arm", "split M=200", "split M=500", "split M=2000", "permuted M=200", "permuted M=500",
                    "permuted M=2000", "six-cell average", "cells improved"])}

The caveat is the one above: C helps for two reasons that these runs cannot fully separate. It
gives the learner more replay data, and it lets the model memorise the audit examples so the gate
stops binding. The second is not a real improvement. B's contribution is to the floor, not to
accuracy: floors are tighter by 0.10 to 0.34, at the cost of a stricter gate.

## 5. Deviations, errors and judgment calls

Judgment calls (all made before results unless marked):

1. **What "fallback" means.** Read as: after a full reject, the learner keeps its plain replay
   steps instead of having them reverted; the deployed model is still the last accepted one, and
   reported accuracy is the deployed model's. The other reading (deploy the uncertified step) would
   make A plain replay with half the buffer and a certificate that no longer applies. The working
   weights' accuracy is reported so both readings can be seen.
2. **"At a memory budget, on both benchmarks"** read as the same budget on both. The looser reading
   gives the same verdicts here.
3. **"Fails"** read as below -5 points in all six cells.
4. **Audit reuse** draws the replay half of each batch uniformly from the buffer plus the audit
   sets of finished tasks, with the round-1 memory split unchanged. About 31% of replay draws were
   audit examples.
5. **Empirical Bernstein not run.** Its constant term alone is 0.159 at 200 audit examples and
   above 1 at 20, larger than the whole Clopper-Pearson gap.
6. **New arms live in new files** (`arms_round2.py`, `run_round2.py`, `summarize_round2.py`,
   `audit_gap_round2.py`, `tests/test_round2.py`). `arms.py`, `gate.py`, `data.py`, `run_dev.py`,
   `summarize.py`, `tests/test_gate.py` and the round-1 results are byte-identical to `b8d617d`.
   `run_round2.py` has no held-out path and refuses seeds of 100 and above.
7. **Smoke test** output is kept in `smoke/`. The grid then ran those three cells again and got
   identical numbers.
8. **Audit diagnostic** (`audit_gap/`) was added after the Split results were seen. It is labelled
   as such everywhere and feeds no rule.

Deviations:

9. Runs went four processes at a time (one per arm, `--threads 4` each), not one after another as
   in round 1. Results are unaffected (reruns match exactly) but round-2 wall times were measured
   under load.
10. Split results record `git_rev` `aba4512`; Permuted results record `c34902c`, which was HEAD
    when they ran. The arm and runner code is identical in both commits.

Errors:

11. One test failed on first run: a helper class in the new test reused the attribute name `seen`,
    which replay uses as a counter. Fixed in the new test only. All 40 tests pass (6 round-1 gate
    tests, 34 new).
12. `logs/01_tests.log` was committed with a local home path in two lines (commit `aba4512`). It
    was replaced with `<repo>` in `52a8175`, but the old version is still in the branch history. I
    did not rewrite history; that is yours to decide.

Nothing else went wrong: the smoke test passed on the first attempt, 120 of 120 grid runs finished,
none errored, none was infeasible, none went over the compute budget. No hyperparameter was
changed. No run was deleted or repeated to get a different number.

Things that look wrong in the harness (logged, not fixed):

- **The gate has almost no tolerance at these audit sizes** (table in section 3). With 10 to 25
  audit examples per task, one audit error is a reject. Plain replay itself loses 6 to 42 points
  on its worst task at these budgets, and in round 1 unbounded replay lost 1.6 to 4.2 points on
  Split, so a gate that enforces 2 points cannot accept a learner that behaves like replay.
- **The violation count cannot detect a hollow certificate.** It is 0 for C and D even though
  their audit examples are trained on. It is also 0 when a floor is set from a model that never
  learned the task: for B on Split, 30 (seed, task) pairs have floor 0 and accuracy 0, which
  scores as a pass with margin +0.020.
- **Adaptive reuse of the audit set.** The gate divides delta by the number of evaluations, but
  which models get evaluated depends on earlier accept and reject outcomes on the same audit
  data. `PILLAR_PLAN.md` already lists this as a known weak spot. In the diagnostic above, the
  arms with held-out audit examples (A, B) score higher on their audit examples than on test in
  10 of 12 cells, most at the smallest audit sets (+3.3 and +5.8 points at 10 examples per task).
  That is the direction selection on the audit set would produce; it was not tested for
  significance, and round 2 does not resolve it.
- **Wall time is still not matched** though ledger compute is: gated arms take 8 to 12 s per
  Split run against 0.8 s for replay, and 182 to 212 s per Permuted run against about 8 s.

## 6. Recommendation: redesign

Not "continue", because the only arms that match replay do it by giving up the thing the track
exists for. Not "close", because the declared kill rule was not triggered and the runs point at
specific causes instead of a dead idea.

What the evidence supports:

- **Stop S1a in its current form.** With held-out audit examples the price of certification is
  still above 5 points in every cell, also after the two fixes that keep them held out (round 1:
  7 to 31; A: 17 to 32; B: 14 to 39). `PILLAR_PLAN.md` says that above 5 points S1a is weak and
  S1b/S1c take priority.
- **Do not carry C or D forward as a certified method.** They are replay with a gate that no
  longer rejects. If audit reuse is wanted, it needs a certificate that does not rest on those
  examples being held out.
- **The honest finding so far is the trade-off itself**: a statistical certificate needs stored
  examples that are never trained on, those examples cost replay memory (2.6 to 11.0 points here),
  and at 10 to 200 examples per task the bound is either too loose to mean much (Hoeffding) or too
  strict to let learning through (Clopper-Pearson).

If you want a next step inside this track, these are the two I would test, in this order. Neither
has been run:

1. Fix the target before the method: pick eps per benchmark from what unbounded replay achieves
   on dev seeds, and pick the audit size so that eps allows more than a handful of audit errors.
   Then rerun round 1 unchanged. This tests whether the gate is feasible at all.
2. Separate measuring from blocking: let the learner run as replay with held-out audit sets and
   report a Clopper-Pearson floor for whatever is deployed, without reverting anything. That keeps
   the audit examples held out and costs only the memory split (2.6 to 11.0 points for A's
   learner).

## Commands, revisions and timings

```
python -m pytest -q continual/tests                                   # 40 passed
python continual/run_round2.py --benchmark split --arms cbrD_all --seeds 0 --out continual/results/round2/smoke
python continual/run_round2.py --benchmark split    --arms <arm> --skip-existing   # one process per arm
python continual/run_round2.py --benchmark permuted --arms <arm> --skip-existing   # one process per arm
python continual/audit_gap_round2.py --benchmark split
python continual/audit_gap_round2.py --benchmark permuted --arms <arm> --skip-existing
python continual/summarize_round2.py > continual/results/round2/SUMMARY_ROUND2.md
```

| step | commit | wall time |
|---|---|---|
| Declaration | `1021b3b` | |
| Arms and tests | `aba4512` | tests 3 s |
| Smoke test (D, Split, seed 0, three budgets) | in `c34902c` | 32 s |
| Split grid, 60 runs | `c34902c` | 2 min 59 s |
| Permuted grid, 60 runs | `52a8175` | 53 min 45 s |
| Audit diagnostic, Permuted, 60 reruns | this commit | 53 min 37 s |

Environment: Apple M5 Max, CPU, Python 3.12.14, torch 2.15.0, numpy 2.5.5, same venv as round 1.
Logs are in [logs/](logs/).
"""
open(out_path, "w").write(text)
print("written", out_path, "perm gap:", has_perm_gap, "reruns", n_gap_ok, n_gap)
