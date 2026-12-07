# Independent audit of public Boolean-junta screen I

**Public rejection only. CG1 qualification OPEN; CG2 UNMET; CG3–CG5 gated;
F4 OPEN; F5 gated.** No holdout, D1/D2 result, architecture theorem or new formal
root is asserted. Historical failures and the strict cost `> +0.05`, quality
`> -0.01` and coverage `> -0.01` requirements remain unchanged.

## Local AND/OR obligations

| Obligation | Public evidence | Status |
|---|---|---|
| I-a: legal decision reversal and contradiction/reset behavior | Independent regressions below | Checked in public fixtures; not a theorem |
| I-b: correct finite posterior and source dependence | 5,120-model enumeration and table-completion checks | Checked |
| I-c: actual large traces, accounting and terminal posteriors | Independent complete v2 replay | Checked within stated scope |
| I-d: actual benefit above +0.05 against the strong control | Stationary tie and switch benefit +0.01171875 | FAILED |
| I-e: matched total computation, memory and original control portability | Estimated primitive caps; incomplete control roster | OPEN |

The conflict-search candidate is an OR strategy rejected by this necessary
public screen. These checks do not propagate a formal or F4 completion claim.

## Independent small reference

`junta_independent.py` imports neither candidate nor control. It enumerates every
complete `(support, truth table)` model for dimension 6: `choose(6,3) * 256 =
5,120` equally weighted models. Lower-order functions have multiple latent
representations, exactly as specified by the common prior. A separate integrated
calculation weights a consistent support by `2^-m`, where `m` is the number of
distinct observed table entries. Counting all compatible supports equally would
be wrong.

The reference checks all 6,561 ternary partial assignments of an eight-entry
truth table, giving 52,488 conditional-count checks. One hundred reproducible
legal histories are checked at all 64 target vectors, giving 6,400 conditional
posterior checks. They contain 200 paid attempts, 400 charged units, 25 erasures
and 525 copied report rows. Source IDs deduplicate identical wrappers; conflicting
wrappers under one source ID are rejected. Erasures provide no likelihood.

Both implemented fitters were then compared with those independent receipts:
100 cases, all 64 targets, two methods, zero failures and maximum posterior error
0. Evidence, full model counts, compatible support counts and completion flags
agree. The source and fixture hashes are in `fixture_comparison_v2.json`.

The decision-reversal regression has the same observed input `x=0`, output 0 and
target `x=1` for two undisclosed mechanisms: coordinate 0 versus coordinate 1.
A legal paid probe at `x=1` returns opposite outputs and reverses the action. The
full-class posterior has 2,560 models before that probe, then 640 or 1,920 models
depending on its reply. The matched exact Bayesian control can use the same
information; this is not a superiority witness.

The independent reset regression preserves an empty full-prefix support under
ordinary packets after `{0}, {1}, {1}`. A charged erasure does not filter support.
An explicit trusted reset opens a new segment while retaining the closed
contradictory segment, cumulative spending and violation history. Duplicate
charges and budget overruns are rejected. This state machine is not a proof of
the candidate implementation.

## Full v2 replay

`junta_replay.py` does not import or execute the screen source. It independently
regenerates the declared `random.Random` draw order, legal paid replies, stale
packet provenance, duplicated wrappers, coordinate layouts and terminal truth.
It checks all **6,144 decision rows in 384 episodes**: 1,080 paid attempts, 2,160
charged units, 19,152 observation wrapper rows, 1,308 erased wrapper rows, 6,192
within-packet dependent copies and 48 stale packets. All budgets, attempt caps,
masked/candidate charge schedules, terminal losses and aggregate scores agree.

Its separate NumPy implementation evaluates every one of the 41,664 parent sets
and integrates complete tables using integer masses. The large prior contains
10,665,984 full models. All **3,052 complete unmasked terminal posteriors** agree
to maximum absolute error `1.1102230246251565e-16`, including the exact mixture
over five possible switch boundaries. The other rows are explicitly separated:
20 censored terminal waits and 3,072 masked/no-probe prior decisions. No claim is
made that a censored fit equals the complete posterior.

The replay cache encountered 58 distinct noiseless constraint sets. It completed
in approximately 0.65 seconds in the recorded environment; that is a verification
timing, not a matched policy benchmark. Nevertheless, this efficient conventional
exact implementation is a concrete counterstrategy to any claim that the
candidate's selected primitive counter establishes computational superiority.

## Preserved result

| Family | Exact control cost | Candidate cost | Benefit | Exact / candidate quality | Exact / candidate coverage |
|---|---:|---:|---:|---:|---:|
| Persistent | 0.08828125 | 0.08828125 | 0 | 0.95703125 / 0.95703125 | 1 / 1 |
| Transfer | 0.08828125 | 0.08828125 | 0 | 0.95703125 / 0.95703125 | 1 / 1 |
| Switch | 0.29218750 | 0.28046875 | 0.01171875 | 0.73828125 / 0.76953125 | 0.9609375 / 1 |

The zero-cost floor leaves loose headroom, but the contender does not realize the
required gain. The stationary families tie. The switch difference is too small
and is associated with the exact fitter's 20 cap-exhaustion waits. Real retained
evidence helps both algorithms compared with the masked and no-probe diagnostics;
that does not distinguish the contender from the strong control.

### Conditional equivalence

When both fitters complete on a history, they integrate the same prior and
likelihood and return the same posterior. With identical acquisition rules and
public inputs, equal posteriors give equal queries and terminal actions. Induction
over ticks and attempts therefore gives equal own trajectories and costs whenever
the relevant fits complete in both arms. A gap can arise here from resource
censoring; it is not evidence that one arm learned a different causal rule class.

## Corrections and limits

The earlier v1 source and its stationary results are preserved separately. Its
policy object received the full world container, although the exercised policy
code used only the public family and dimension. V2 restricts the interface to
those two fields, reports incomplete/zero-evidence fits as explicit waits with
loss 5 and coverage 0, adds a genuine no-probe arm, checks conflicting source
wrappers and refuses nonempty output directories. V2 was independently checked
against the same small fixtures before its scored run. No earlier record was
overwritten or relabeled as a pass.

The first invocation of the independent large replay stopped before checking any
rows because its generator parameter order did not match the family/mode/seed
tuple. That local generator signature was corrected; the pilot evidence was not
changed. The correction is recorded in `independent_replay_v2.json`.

The replay checks chosen probes for legal accounting, not independent acquisition
reoptimization. It does not reproduce the declared operation counter or prove
total compute/memory equality. Prediction, sorting, preprocessing and caches need
complete accounting before such a claim. There is no physical motion model here;
actions change evidence and remaining budget. Original control portability,
full sensor conflicts/drift, broader task families and prospective error control
remain unqualified. No Lean root was added.

## Files and provenance

Executed source bytes are preserved under descriptive archive names. The small
reference still emits its original `pilot_i_*` output filenames when rerun into
a temporary directory; archive filenames below map those unchanged bytes.

- `junta_independent.py`: SHA256 `f7116160d1fe8fbfec3607eba5ea89fc68112453cb12228b6832e6a4b2a2662e`.
- `small_fixtures.json`: SHA256 `3933a3f4a55dcd2ea4aaa30f429bd18423af6e6235eda85ee43d3d9bcf1c67f1`.
- `junta_independent_result.json`: independent small checks and reset/reversal receipt.
- `fixture_comparison_v2.json`: source/fixture identity and cross-implementation comparison.
- `junta_replay.py`: SHA256 `48db3c7ae3c3c3df2802ba99e80d4263a94684c755c644118f7443e90220b934`.
- `independent_replay_v2.json`: full replay receipt, raw evidence hashes and scope.

The checked v2 screen source SHA256 is
`6478e2b93e4ad111ca317b9abcc886e837ca83606826a7823cc08af0653718f8`;
its decision JSONL SHA256 is
`a98af71ba6b7d2d338f5904d866bb40178476422e403fc6f39442444b52d24de`.
