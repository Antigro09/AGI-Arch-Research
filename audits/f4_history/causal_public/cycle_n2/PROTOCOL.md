# N2: at the archived allowance, does any of a small portfolio of standard planners close the many-target schedules?

Declared before execution, 2026-12-07. Public development only. **F4 OPEN; F5
gated; holdout sealed.** No candidate, no superiority run, no threshold change.
This file is append-only once the first declared run starts.

## Why

N1 tested one capped planner. The falsifier then found schedules with many
distinct targets where that planner never buys at one and two times the
archived allowance and sits 0.2250 above the optimum, while the best simple
rule is 0.0600 above. It named what would settle whether that is room: fix the
comparison allowance in advance and run a small portfolio of standard capped
planners on a declared many-target family. N2 does that.

## What is already known when this is written

- The N1 planner's results (both controls) on the 1,526 listed environments,
  and the falsifier's summary counts and top rows for its seven search
  families, including the structure of its counterexample E1.
- Nothing about the new planner below. It has not been written or run on any
  environment. Its design was chosen knowing E1's structure (a current-tick
  parity, a four-bit parity that needs all four checks, several conjunctions),
  so on E1 and its near relatives this is not a blind test. The seven families
  as wholes are the test.

## Allowance (fixed now)

The comparison multiplier is **1**: 295,000 work units per tick, the archived
planning limit. Nothing at a larger allowance enters the decision.

## Environments (fixed now)

Two two-bit blocks `a,b | c,d`, uniform prior, four attempts shared across the
episode, at most two per tick, check then act, loss 10 per wrong action, score
`(loss + charges)/(10 T)`, no passive stream.

| Set | Source | Environments |
|---|---|---:|
| S0 | `cycle_n1/shortlist.tsv`, the rows without a passive stream | 1,501 |
| S1 | `falsifier_n1/counterexample_x2.tsv` and `counterexample_x4.tsv` | 4 + 3 |
| A8, B9, B10, R, C9, C10, R2 | Every environment the falsifier's generator `falsifier_n1/search.py` produces for that family at seed 1: the whole family, not its hits. Regenerated here by `gen_families.py` and compared byte for byte with the falsifier's own lists | 12,960; 30,528; 8,560; 8,000; 40,704; 15,400; 40,000 |

The families are trap schedules: a parity at the first tick, optionally a
four-bit parity repeated, then seven to eleven distinct conjunctions (A8, B9,
B10, C9, C10); and random schedules with five or more distinct targets (R) or
one to four parities followed by eight to eleven distinct conjunctions (R2).
Horizons 8 to 16, prices 1 to 6, reliability .9 to .99, erasure 0 to .15.

The 25 listed environments with a passive stream are not rerun. N1 has both
controls within 0.0025 of the optimum there, so they cannot exceed 0.05.

## Optimum

For an environment without a passive stream the optimum is the N1 planner with
no work limit, which N1 confirmed against the independent solver on all 1,501
listed environments. Check 3 below repeats that comparison on a fixed
subsample of every family.

## The portfolio (fixed now)

Four planners, all standard, all metered per tick at the archived prices.

- **P1.** The N1 planner as declared in `cycle_n1/PROTOCOL.md`, unchanged code.
- **P2.** The N1 tie-break planner (N1 Amendment 3), unchanged code.
- **P3a. Open-loop feedback planner with a time window.** Textbook open-loop
  feedback control: at each purchase opportunity choose the best fixed plan
  from the current belief, carry out its first step, and plan again.
  - A plan is a pair `(A, B)` of disjoint sets of distinct bits: `A` is bought
    now, before this tick's decision, and `B` next tick. `|A|` is at most the
    purchases still allowed this tick, `|B|` at most two, and together at most
    the attempts held. `B` is empty when the planner sees no later decision.
  - Value of a plan: price times the number of checks, plus the expected loss
    of this tick's decision after `A`, plus the expected loss of the later
    decisions it considers after `A` and `B` together. Expectations are over
    the checks' outcomes (right, wrong, erased) from the current belief, with
    the Bayes action.
  - It buys the lowest-numbered bit of the best plan's `A` if that plan is
    better by more than 1e-12 than the best plan with empty `A`. Plans are
    tried by size of `A`, then `A` as a bit mask, then size of `B`, then `B` as
    a mask; a later plan replaces an earlier one only if better by more than
    1e-12.
  - After the first check of a tick it decides the second purchase the same
    way, from the tables it already has: plans with at most one bit now,
    conditioned on what it just read. It does not consider reading the same
    bit twice within one tick; across ticks it can, because it plans afresh
    from the new belief.
  - **Window.** It considers the decisions of the next `L` ticks including
    this one, with `L` the largest value whose work fits the limit.
- **P3b. The same planner with target pruning instead of a window.** It
  considers all remaining ticks but only some of the distinct targets: this
  tick's target, then the others in order of stake (number of remaining ticks
  using the target times its current Bayes risk; earlier first appearance
  wins ties), adding targets while the work fits and stopping at the first
  that does not. Targets left out are treated as unaffected by purchases.

P3a and P3b do one solve per tick. Their work does not depend on the belief,
so each computes in advance whether a given target list fits; the program
aborts if metered work ever differs from that prediction or exceeds the limit.

### Work charges for P3a and P3b (fixed now)

Block posteriors, moments, and one target at one joint state are computed and
charged by N1's own code at N1's prices (300 per block posterior's moments,
160 more if built from the prior by an outcome, 20 + 60 per joint state, the
N1 per-target charge). A joint state is one of none, right-reading,
wrong-reading for each of the four bits; only states touching at most as many
bits as attempts held are evaluated. The rest follows the falsifier's stricter
list where it has an entry:

| Operation | Charge |
|---|---:|
| Start of a solve | 80 |
| Table reset | 8, plus 3 per table entry written in the solve |
| Building the distinct-target list | 30 per distinct target, 10 per comparison |
| P3b only: stake of one distinct target | its N1 target charge + 62 |
| P3b only: ordering the stakes | 10 per pair of distinct targets |
| One entry of a block's outcome law (one block, one set of its bits, one outcome pattern) | 62 per attempted bit |
| One term of an expected current loss (two law reads and a product, one loss read and accumulate) | 186 |
| One term of an expected later loss, computed block by block (inner or outer sum) | 124 |
| One plan valued and compared | 204 |

The second-slot decision is charged as its worst case over which bit was
bought and what was read.

Memory is reported as table entries times eight bytes.

## Evaluation

Exact expected cost by enumerating every outcome sequence, for each planner at
the limit 295,000. As a sensitivity report only, the same at limits 236,000
and 196,667, which is the same as making every charge 25% and 50% dearer.

## Checks that must pass, or no decision is taken

1. On S0 the evaluator used here reproduces N1's stored cost at multiplier 1
   for P1 and for P2 to 1e-12, and N1's stored optimum to 1e-9, on all 1,501.
2. No planner's cost is below the optimum by more than 1e-9 in any
   environment.
3. On every 97th environment of each family (rows 0, 97, 194, ...) the
   optimum equals the value from the falsifier's independent solver
   (`falsifier_m1/n0_probe.cpp`) to 1e-9.
4. Before any declared run, P3a's and P3b's expectation tables agree to 1e-12
   with a direct enumeration of outcomes inside the program on the three N1
   calibration environments without a passive stream (named in
   `cycle_n1/PROTOCOL.md`, check 2). Only those three are used to debug.

## Decision (fixed now)

For each environment and planner, `H = cost at the limit - optimum`.
`H_min` is the smallest `H` over the four planners.

- **If no environment in any set has `H_min > 0.05`:** at the archived
  allowance some standard planner is within 0.05 of the best any policy can do
  on every environment anyone has put forward, including the falsifier's
  counterexamples. They are not room. No candidate is written.
- **If some have `H_min > 0.05`:** they are listed in full and stay
  shortlisted at the archived allowance against this portfolio. Reported with
  them: for each set, each planner's mean `H` over the set and the smallest of
  those means (the most a candidate could show against these planners on that
  set as a family). That is still not CG1, which needs persistent, transfer
  and unannounced-switch families, dependent, conflicting, missing and stale
  observations, and an adversarial review of the controls. No candidate is
  written in this cycle either way.
- The portfolio is four planners. A better one can lower `H_min` on an
  environment; the per-environment minimum can never rise when a planner is
  added.

Reported beside the decision and not part of it: the counts at the two
stricter limits; each P3 planner's largest work as a share of the limit; how
often each planner is the best one.

Nothing here changes a threshold, opens a holdout or advances F5.

## Amendment 1 (2026-12-08 UTC, POST HOC: written after every declared run and the first analysis)

The text above is unchanged and had SHA-256
`d6bf5ccfcb850c7aacfd8177fef702ac9e66f1bffb48a86388745bd4632438b1`. All ten
declared runs (`run1/`) and the first analysis (`run1/summary.json`,
`run1/analyze_stdout.txt`) were made under it, so the results were known when
this was written.

**Check 1 failed as written.** It asked for agreement with N1's stored costs
to 1e-12. N1's files and this cycle's files both store twelve significant
digits, so two correct values can differ by one unit in the last digit, which
is 1e-12. That happened: of 1,501 environments, 1,493 agree in every stored
digit and 8 differ by one unit in the last digit, for P1 and for P2 alike
(largest difference 1.0000056e-12; the first analysis tests "below 1e-12" and
reports failure). The optimum agrees to 1e-12. The check as written could not
separate rounding from disagreement, so by the protocol no decision could be
taken from the first analysis.

Change, made without altering any result:

- **Check 1a (replaces the stored-digit test).** N1's own evaluator, included
  unchanged, and the evaluator used here are run in one process at full
  double precision for the optimum, P1 and P2 at the archived limit, on
  **every** environment of every set (not only S0). They must agree to 1e-13.
  New program mode `check1`; outputs in `run2/check1_*.json`.
- **Check 1b.** The stored-digit comparison stays, with the tolerance the
  storage allows: at most one unit in the twelfth significant digit
  (1.5e-12). The number of rows that differ at all is reported.
- The program gained only the `check1` mode. Every declared run was repeated
  with the new build and compared byte for byte with `run1/` before this
  amendment was used. `analyze.py` was changed to apply checks 1a and 1b and
  to report, for the environments above 0.05, how they stand against the best
  uncapped simple rule; its second run writes to `run2/`. The first analysis
  files stay in `run1/`.

The environments, the portfolio, the charges, the allowance and the decision
rule are unchanged.

## Amendment 2 (2026-12-08 UTC, POST HOC erratum: written after the adversarial review)

The text above is unchanged and had SHA-256
`38041616c238c24cf069cfc3f00ffc6199f43c8629bd5b5589f46bf160ae43b6`. No program,
run or result changes with this amendment.

**One sentence of the portfolio description is wrong about the program that
was run.** Under P3a it says: "It does not consider reading the same bit twice
within one tick". The program does: when the first check of a tick is erased,
the second-slot decision is taken from the plans with at most one bit now, and
that bit can be the one just erased. The falsifier found this by writing the
planner again from this text (`falsifier_n2/p3_indep.cpp`) and comparing.

- The stored results are those of the program as run, not of the sentence.
- The falsifier measured the sentence read literally. The decision counts do
  not move (28 / 2,043 / 12,196 environments above 0.05; largest 0.0552). The
  open-loop planners' mean gap rises: R 0.0041 to 0.0054, S0 0.0045 to 0.0057,
  R2 (P3b) 0.0050 to 0.0053; B9 and C9 are unchanged. Receipt:
  `falsifier_n2/variant_effect.txt`.
- Also not stated above, found in the same review: a few small operations of
  P3a and P3b are not metered (P3b's test of whether the next target fits,
  P3a's search over candidate windows, the plan loop's skip tests; the
  falsifier's estimate is at most about 1,000 units, 0.4% of the limit), and
  the memory figure counts table entries only (it leaves out flags, the target
  list and P3b's stake and order arrays).

The environments, the portfolio as run, the charges, the allowance and the
decision rule are unchanged.
