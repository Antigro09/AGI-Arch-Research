# Round 2 declaration (written and committed before any round-2 code or result)

Date written: 2026-12-08. Base revision: `b8d617d` (round-1 dev results, harness unchanged).
Dev seeds 0-4 only. Held-out seeds are not touched and `PREREG_S1.md` is not created.
This file is not edited after any round-2 result exists.

## 1. What round 1 showed (the reason for round 2)

The round-1 candidate (`cbr`, certified backtracking replay) trailed plain replay (`er`) at
matched memory by 7 to 31 points on every budget and benchmark. Three causes were visible
in the logs: the gate rejected 75-88% of checks and a rejected block of updates was thrown
away; the Hoeffding floors were far below real accuracy; half of the memory was spent on
audit examples that were never trained on.

## 2. The arms

Every arm is the round-1 `cbr` arm with one change switched on, plus one arm with all three.
All other code paths are the round-1 ones. `er`, the other baselines, the compute ledger,
the memory accounting, `gate.py`, `data.py` and `run_dev.py` are not modified; the new
arms live in new files.

### A. Fallback (`cbrA_fallback`)

Round 1: every K steps the gate checks the working weights. On a reject it halves the step
toward the last accepted weights up to 3 times; if all are rejected it reverts the working
weights to the last accepted weights, so the K replay steps are discarded ("skipped").

Change A: only that last branch changes. If the check and all blended retries are rejected,
the working weights keep the K plain replay steps instead of being reverted. The deployed
model is still the last accepted weights, evaluated with exact integer inference, and the
reported accuracy is the deployed model's. So the gate decides what is deployed, and it no
longer erases what the learner learned.

Details fixed now:
- If the first check or a blended retry is accepted, behaviour is exactly round 1 (the
  accepted weights become both the deployed and the working weights).
- At the end of a task the floor for the new task is set from the deployed model, as in
  round 1. The working weights are not reset to the deployed weights at a task boundary.
- Only the deployed model carries the certificate. The working model's final test accuracy
  is recorded as an uncertified diagnostic and is not used in any rule below.

### B. Tighter bound (`cbrB_cp`)

The gate's bound is switched from Hoeffding to the exact one-sided binomial
(Clopper-Pearson) lower bound, `clopper_pearson_lb` in `gate.py`, for both the floors and
the checks. Same `delta`, same `max_evaluations`, so the same `delta_each = 2.5e-6`.

Empirical Bernstein (the optional second variant) is not run. For 0/1 outcomes the
Maurer-Pontil form has an additive term `7 ln(2/delta_each) / (3 (n - 1))`, which is 0.159
at n = 200, 0.320 at n = 100 and above 1 at n = 20. That term alone is larger than the
whole gap of the Clopper-Pearson bound when every audit example is correct
(`1 - delta_each^(1/n)`, 0.0625 at n = 200), so it is skipped as not competitive here.

### C. Audit reuse (`cbrC_reuse`)

The memory split is unchanged from round 1: `audit_per_task = floor(0.5 * M / n_tasks)`,
replay capacity = `M - audit_per_task * n_tasks`, total stored examples = M.
Change C: once a task is finished, its audit examples are also replay data. The replay half
of each batch is drawn uniformly from the replay buffer plus the audit sets of all finished
tasks.

Known before running: this breaks the statistical meaning of the floor. The audit examples
are no longer held out from training, so accuracy on them is training accuracy and the
floor is not a valid lower bound on population accuracy for arms C and D. This arm is run
because it was asked for; its floors are reported against test accuracy, and every case
where test accuracy falls below `floor - eps` is counted as a violation.

### D. All three (`cbrD_all`)

A, B and C switched on together.

## 3. Settings (round 1's, not tuned)

`hidden=400, lr=1e-3, batch=128, epochs=2, cbr_K=50, cbr_retries=3, audit_share=0.5,
eps=0.02, delta=0.05, max_evaluations=20000`, `--threads 4`. Bound: Hoeffding for A and C,
Clopper-Pearson for B and D. Memory budgets M = 200, 500, 2000. Benchmarks: `split` and
`permuted` from `data.py`, unchanged. No hyperparameter is changed for any arm, whatever
the results are.

## 4. Comparison and rules (fixed now)

Baseline: the round-1 `er` results in `continual/results/dev/` (commit `b8d617d`), same
benchmark, same M, same seed. Baselines are not rerun.

Metric: final average accuracy (`acc` in the result JSON). The difference for one seed is
arm minus `er`. "Paired mean" is the mean of that difference over seeds 0-4. Points are
percentage points. Rules are applied to unrounded numbers. A cell (benchmark, M) counts
only if all 5 seeds finished; otherwise it is reported as incomplete and cannot count
toward "works".

- **Works:** there is a memory budget M at which the paired mean is -2.0 points or better
  on both benchmarks (the same M on both).
- **Fails:** the paired mean is below -5.0 points in all six cells (3 budgets x 2
  benchmarks).
- **Neither:** anything else. Reported as "neither works nor fails".
- **Kill rule:** if arm D fails (below -5.0 points in all six cells), the track is closed.

Reading note: "at a memory budget, on both benchmarks" is read as the same budget on both.
The looser reading (some budget on each benchmark, not necessarily the same) is also
reported, labelled as such, but the verdict uses the stricter one.

Certificate validity is reported beside every verdict: the number of violations (test
accuracy below `floor - eps`) per arm. An arm that meets the accuracy rule with violations
is reported as "works on accuracy, certificate violated", not as a clean pass.

## 5. What will be reported for every arm

- Paired mean difference against `er`, with the per-seed range, at every M on both
  benchmarks; the round-1 `cbr` numbers beside them.
- Gate rejection rate, number of full rejections (reverts or fallbacks), floors against
  measured test accuracy, number of floors at or below zero, violations.
- Compute used against budget, and wall time.
- Ablation: for A, B and C, the paired mean difference against round-1 `cbr` in each cell
  and averaged over the six cells with equal weight. "Helped most" means the largest
  six-cell average. Floor tightness is reported separately, since B is aimed at the floor
  and not at accuracy.

## 6. Procedure

1. Implement; add unit tests for each change and for the soundness of the Clopper-Pearson
   bound; run all tests. Fix only new code if a test fails.
2. Smoke test: arm D, `split`, seed 0. Up to 3 fix attempts if it crashes or exceeds the
   compute budget; if it still fails, record why, skip D and run the rest.
3. Full grid: A, B, C, D at M = 200, 500, 2000, seeds 0-4, `split` first, then `permuted`.
   Results committed after each benchmark.
4. `MORNING_REPORT.md`.

Runs are never deleted or rerun to get a different number. If a bug in new code is found
after results exist, the affected results are kept under a separate folder, the fix is
described, and all arms that share the fixed code are rerun.
