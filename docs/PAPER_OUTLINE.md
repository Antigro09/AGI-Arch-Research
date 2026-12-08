# Paper outline: three declared gates that could not be passed

Draft outline, written 2026-12-08 on branch `claude/project-thread-6cclqc` (PR 2, not merged).
A negative-results and methods paper. No new experiment was run for this outline.

## How to read the numbers

Every number below is copied from a committed file and cites it. Three source states appear:

- **PR 2**: the file is committed on this branch (tree at `94284c6`). Links are relative.
- **F4 branch**: the file is committed on `research/f4-cg-public-qualification` at `b442c41` and
  is not on this branch. Cited as `b442c41:path`.
- **UNCOMMITTED**: the file exists only in a working tree and is in no commit. **No number is
  given.** The claim and the file that holds the number are named so the gap is visible.

All of HRG-1 and the last F4 cycles are UNCOMMITTED today. Those cells stay empty until the
owner commits the records. This is the largest open item for the paper (section 11).

## Working title

"Declare, then check that it can be won: three machine-learning gates that failed before they
could mislead."

## Thesis

Fixing the gate before the run is not enough. Each of the three tracks also needed a
feasibility check: can any method pass this gate on this benchmark, and can the gate be met
without delivering the thing it stands for? Where that check ran, it stopped an impossible or
hollow claim before held-out data or a confirmatory claim was spent. Where it ran late (F4), a
confirmatory opening was spent on a gate that two of three families could not pass. The
limitations section states how unevenly the three cases support this.

## 1. Introduction

- The failure the paper is about: a gate that is declared in good faith and is either
  unreachable for every method or reachable without the claimed property.
- Three cases, one protocol, three different ways to fail: an impossible margin (F4), an
  infeasible compute cap (HRG-1), a success rule with a leak (continual certified gate).
- Contribution list: (a) the feasibility checks, stated so others can reuse them; (b) three
  worked failures with all records kept; (c) a checklist for declarations (section 7).
- What the paper does not claim: no new method wins anything here.

## 2. Protocol common to the three tracks

- Gate, margins and families fixed before any run; records are append-only.
- Separate gates for formal proof, native audit replay and held-out superiority. Passing one
  never stands in for another.
- Strongest matched controls; a privileged oracle is used only to test feasibility.
- Failed results are kept and never rewritten; thresholds are never moved after numbers exist.
- Sources: [ROADMAP.md](../ROADMAP.md) (PR 2), sections "F4 completion gate amendment ·
  superiority required" and the closure records; [continual/README.md](../continual/README.md).

## 3. Case 1: F4, a superiority gate with no room above the baseline

Gate (PR 2, [audits/f4_amend/PROTOCOL.md](../audits/f4_amend/PROTOCOL.md)): simultaneous 95%
lower bounds must exceed +0.05 on cost benefit and −0.01 on quality and coverage, against every
matched control in every family.

| Claim | Key number | Source | State |
|---|---|---|---|
| The verified method passed its formal and replay gates | Strict build, 15 of 15 named declaration checks; axioms `propext, Classical.choice, Quot.sound` | [audits/f4_amend/FORMAL.txt](../audits/f4_amend/FORMAL.txt); ROADMAP.md "Amended formal gate PASS" | PR 2 |
| It still missed superiority everywhere | 0 of 15 comparisons cleared (0 of 18 with the extra control), on 300 layouts and 144,000 decisions | [audits/f4_amend/RESULTS.md](../audits/f4_amend/RESULTS.md) | PR 2 |
| It was worse than the dependence-aware planner | Cost benefit −0.1013 [−0.1163, −0.0864] compound, −0.0762 [−0.0930, −0.0594] fork, −0.0917 [−0.1094, −0.0740] inspection | [audits/f4_amend/RESULTS.md](../audits/f4_amend/RESULTS.md) | PR 2 |
| The gate was unreachable in two of three families: cost is nonnegative, so the planner's own cost caps any benefit | Ceilings 0.03739 (compound), 0.05103 (fork), 0.04116 (inspection) against a required +0.05 | [audits/f4_amend/RESULTS.md](../audits/f4_amend/RESULTS.md), "Achievable benefit" | PR 2 |
| The ceiling holds in expectation on the generator, not only on that sample | Planner mean cost 0.040012 over 4,096 layouts; one-sided 95% upper limit 0.042157, which is 0.007843 below +0.05 | [audits/f4_history/headroom/RESULTS.md](../audits/f4_history/headroom/RESULTS.md) | PR 2 |
| It survives the admission adjustment | Admission-adjusted 95% upper bound 0.04459026 | [audits/f4_history/method/PERSISTENT_RESULTS.md](../audits/f4_history/method/PERSISTENT_RESULTS.md), "No-go under current scoring" | PR 2 |
| No policy under the inherited certificate could have won either | Best possible benefit over the planner −0.10899, −0.08525, −0.09119; the contender was within 0.00221 of that floor | [audits/f4_amend/development_bound/RESULTS.md](../audits/f4_amend/development_bound/RESULTS.md) | PR 2 |
| Against a Bayes-optimal reference the headroom is also below the margin | Exact optimal Bayes cost against the beam control leaves at most 0.0303790 (persistent) and 0.0364988 (transfer), required > 0.05 | `b442c41:audits/f4_history/causal_public/NETWORK_RESULTS.md` | F4 branch |
| On the original benchmark the control is close to a bound that holds for every policy (persistent and transfer families) | number withheld | `audits/f4_history/causal_public/cycle_m1/RESULTS.md` | UNCOMMITTED |
| Larger gaps found later were gaps to a work-capped planner and closed without the cap | number withheld | `audits/f4_history/causal_public/cycle_n2/` | UNCOMMITTED |
| Owner closure of the original F4 evaluation as a recorded failure | no number | ROADMAP.md working copy on the F4 branch | UNCOMMITTED |

Points to make in the text:

- The "proof" is an argument plus exact computation, not a Lean theorem: nonnegative cost gives
  the ceiling, and an exact Bellman solver gives the Bayes optimum on the stationary fixture.
- Both committed sources scope it: a ceiling in expectation on the declared generator, "not a
  universal population impossibility".
- The switch family was never covered by the exact solver.
- Timeline matters for the thesis: the development ceiling was already below +0.05 before the
  amended opening ([audits/f4_amend/PROTOCOL.md](../audits/f4_amend/PROTOCOL.md), last
  paragraph), and the opening went ahead. This is the case where the check came late.

## 4. Case 2: HRG-1, infeasible under its own compute cap

Every row is UNCOMMITTED. The records are in `audits/hrg1/` in the F4 working tree:
`HRG_F_DECLARATION.md`, `HRG_F_RESULTS.md`, `fz1_sim.cpp`, `fz1_results.tsv`,
`LEARNER_AND_PRIOR_ART.md`, `receipts.sha256`.

| Claim | Key number | Source | State |
|---|---|---|---|
| The cap, class and criteria were hashed before the simulator existed | withheld | `audits/hrg1/HRG_F_DECLARATION.md`, `audits/hrg1/receipts.sha256` | UNCOMMITTED |
| Exact inference does not fit under the cap | withheld | `audits/hrg1/HRG_F_RESULTS.md`, criterion F-a | UNCOMMITTED |
| The oracle-versus-control criterion passes but is vacuous, because the oracle is given the rule | withheld | same file, criterion F-b | UNCOMMITTED |
| No policy within the cap can beat always-wait by the required margin | withheld | same file, criterion F-c and its derivation | UNCOMMITTED |
| The policy the Lean development is about cannot run under the cap | withheld | same file, criterion F-e | UNCOMMITTED |
| Nothing in the method is trained, and it adds no new bound over known results | no number | `audits/hrg1/LEARNER_AND_PRIOR_ART.md` | UNCOMMITTED |
| The Lean blueprint was left unproved at closure | withheld | `audits/f4_history/hidden_rule/`, ROADMAP.md working copy | UNCOMMITTED |

Points to make in the text (wording only, no numbers until committed):

- A privileged oracle's advantage says nothing about what an unprivileged policy can reach, so
  the declaration added a ceiling for policies inside the cap before any number existed.
- The tension is structural on an explicitly listed class: a cap small enough to make exact
  inference infeasible also blinds every capped policy; a larger cap lets the control run exact
  inference.
- The track stopped before any evaluation data was generated.

## 5. Case 3: a certified gate for continual learning

Setting ([continual/README.md](../continual/README.md), PR 2): Split-MNIST and Permuted-MNIST,
memory budgets 200, 500 and 2000, dev seeds 0 to 4, matched ledger compute.

### 5.1 The cost of certification

| Claim | Key number | Source | State |
|---|---|---|---|
| The harness is sane | Split-MNIST seed 0: fine-tune 0.1964, joint 0.9648 | [continual/results/RUN_NOTES.md](../continual/results/RUN_NOTES.md) | PR 2 |
| The certified candidate trails replay at matched memory in every cell | Split: −31.4, −24.2, −27.8 points; Permuted: −13.7, −24.7, −7.2 points (budgets 200, 500, 2000); ahead on 0 of 5 seeds in each | [continual/results/RUN_NOTES.md](../continual/results/RUN_NOTES.md) | PR 2 |
| The gate rejects most updates | Reject rate 0.75 to 0.88 | [continual/results/RUN_NOTES.md](../continual/results/RUN_NOTES.md) | PR 2 |
| The certified floor is far below real accuracy | Mean accuracy at finish minus floor: Split 0.565, 0.358, 0.179; Permuted 0.794, 0.501, 0.258 | [continual/results/RUN_NOTES.md](../continual/results/RUN_NOTES.md) | PR 2 |
| Many floors certify nothing | 36 to 52% of floors at budgets 200 and 500 are at or below zero | [continual/results/RUN_NOTES.md](../continual/results/RUN_NOTES.md) | PR 2 |
| Ledger compute is matched but wall time is not | 170 to 197 s per Permuted run for the candidate against about 8 s for replay | [continual/results/RUN_NOTES.md](../continual/results/RUN_NOTES.md) | PR 2 |
| Two fixes that keep audit data held out do not help | A: −17.2 to −32.4 points; B: −13.7 to −39.2 points against replay | [continual/results/round2/MORNING_REPORT.md](../continual/results/round2/MORNING_REPORT.md), section 2 | PR 2 |
| All honest arms together | 7.2 to 39.2 points behind replay, all six cells | same file, section 2 | PR 2 |
| Holding audit data out costs replay memory by itself | A's ungated learner trails replay by 2.6 to 11.0 points; what the gate lets through is a further 11 to 23 points lower | same file, section 3 | PR 2 |
| A tighter bound makes the gate stricter | From all-correct with 200 audit examples, Clopper-Pearson tolerates 1 error and Hoeffding 4; with 100 or fewer, Clopper-Pearson tolerates 0 | same file, section 3 | PR 2 |
| How the floor tightens with audit size when audit data never touches training | not yet run (round 3, to be declared) | `continual/results/round3/` | not started |

### 5.2 The leakage hole

| Claim | Key number | Source | State |
|---|---|---|---|
| Two variants met the declared success rule | C within 2 points of replay at budget 500; D at 200 and 500, on both benchmarks | [MORNING_REPORT.md](../continual/results/round2/MORNING_REPORT.md), section 1 | PR 2 |
| They met it by training on their own audit examples | About 31% of replay draws were audit examples | same file, section 5, item 4 | PR 2 |
| The gate then stops rejecting | Permuted: 0 of 805, 10 of 810 and 1 of 776 checks rejected for C | same file, section 3 | PR 2 |
| The audit set is memorised | Permuted: 100.00% audit accuracy in every cell against 83.43 to 93.55% test accuracy on the same tasks | same file, section 3, audit diagnostic | PR 2 |
| Forgetting returns to replay levels | Worst task drops 6 to 41 points where the gate is meant to hold about 2 | same file, section 3 | PR 2 |
| The harness's own check cannot see any of this | 0 counted violations for every arm, C and D included | same file, section 1 | PR 2 |
| The rule that allowed it | Success rule on accuracy alone; no disjointness requirement | [continual/results/round2/DECLARATION.md](../continual/results/round2/DECLARATION.md), section 4 | PR 2 |
| Closure | Track closed as a failure; C and D do not count | [ROADMAP.md](../ROADMAP.md), closure record of 2026-12-08 | PR 2 |

Points to make in the text:

- The declaration itself said in advance that C and D would void the certificate, and its
  success rule still let them pass. Naming a risk is not the same as excluding it in the rule.
- The audit-versus-test diagnostic was added after the Split results were seen. It is post hoc
  and fed no rule; the paper must label it so.

## 6. What the three cases share

- F4: the check that was missing was a ceiling on benefit for any policy against the strongest
  control. It needs only the control's own cost.
- HRG-1: the check that mattered was the same ceiling for unprivileged policies inside the
  resource cap. The privileged-oracle check alone would have passed.
- Continual: the check that was missing was a condition on how the success rule may be met
  (audit data disjoint from training data), plus a detector that can actually fail.
- In all three, a formal or procedural pass (Lean build, replay, zero violations) coexisted
  with an empirical or semantic failure.

## 7. Proposed checklist for a declaration

1. State the margin and compute the ceiling for any method against the strongest control
   before building a candidate.
2. Report a privileged oracle only as a feasibility reference, and add a ceiling for policies
   without the privilege.
3. Bind every arm, controls included, to the same resource cap in a deterministic unit.
4. State that audit or evaluation data and training data are disjoint, and enforce it in code.
5. Check that the violation detector can fire: show a case where it does.
6. Say what closes the track, and close it when that happens.

Each item should be tied to the case that motivated it. Items 1 to 3 have committed support
only from F4 until the HRG-1 records are committed.

## 8. Related work

To be written from verified sources. Starting points, none re-checked for this outline:

- Continual learning with certificates: the prior-art survey in
  [continual/PILLAR_PLAN.md](../continual/PILLAR_PLAN.md) (PR 2).
- Active learning, version spaces and KWIK bounds for HRG-1:
  `audits/hrg1/LEARNER_AND_PRIOR_ART.md` (UNCOMMITTED; it states its citations are from memory).
- Preregistration, registered reports and adaptive data analysis: not yet collected.

## 9. Limitations

- **Uneven evidence for "early".** F4's ceiling was measured after the original evaluation had
  already missed, and the amended confirmatory opening went ahead with a development ceiling
  already below the margin. Only HRG-1 (stopped before data) and the continual track (held-out
  seeds never opened) are clean examples of an early stop.
- **The continual track was not formally preregistered.** Its rules were committed before code
  (`1021b3b` for round 2), but the locked preregistration file was never created and only dev
  seeds 0 to 4 were run. Calling it "preregistered" needs this qualifier or a different word.
- **Five seeds, two small benchmarks.** Split-MNIST and Permuted-MNIST with one small network.
  Per-seed spread is wide (for example −52.7 to −5.9 points for the round-1 candidate on Split
  at budget 2000, [MORNING_REPORT.md](../continual/results/round2/MORNING_REPORT.md)).
- **Leakage and extra replay data are confounded.** C helps both by giving the learner more
  replay data and by letting it memorise the audit set; the runs do not separate the two.
- **Adaptive reuse of audit data is unresolved** even for the honest arms
  ([MORNING_REPORT.md](../continual/results/round2/MORNING_REPORT.md), section 5).
- **F4 impossibility is scoped.** Ceilings in expectation on one declared generator and on
  fixed opportunities; the fork family's point ceiling (0.05103) is above the margin; the
  switch family has no exact bound. None of it is a Lean theorem.
- **HRG-1 has no committed record at all** and no independent replay; its key bound is a paper
  argument that models the generated tables as uniformly random.
- **One research group, one codebase, AI-assisted execution.** No external replication.
- **Selection of cases.** These three tracks were chosen after they failed; the paper cannot
  estimate how often the protocol would catch such failures in general.
- **Commit hashes in result files predate a history rewrite.** The mapping is in
  [PROVENANCE_HASH_REWRITE.md](../continual/results/round2/PROVENANCE_HASH_REWRITE.md).

## 10. Reproducibility and artifact map

- F4: commands in each cited `RESULTS.md`; locks in `audits/f4_amend/LOCK.json` (PR 2).
- Continual: commands and environment in
  [RUN_NOTES.md](../continual/results/RUN_NOTES.md) and
  [MORNING_REPORT.md](../continual/results/round2/MORNING_REPORT.md) (PR 2).
- HRG-1: reproduce block in `audits/hrg1/HRG_F_RESULTS.md` (UNCOMMITTED).

## 11. Open items before drafting

1. Commit the HRG-1 records and the F4 cycles M1 to N2 and the F4 closure, then fill every
   UNCOMMITTED cell from the committed files.
2. Decide which branch the paper cites; the F4 and continual records are on different
   branches today.
3. Run or drop the round-3 certification cost curve; section 5.1 has one empty row for it.
4. Verify every prior-art citation against its source.
5. Decide the wording for the continual track's status (declared before code, dev seeds only).
