# I: unknown Boolean actuator mechanisms — public rejection screen

Declared before scored execution, 2026-12-07. This is another public-development
design, not a selected contender, a confirmatory protocol, or permission to open
D2. The starting branch is `573ffc490daea879681fecf6fb47026cf4d48fd4`.
All original and amended F4 evidence, objectives, thresholds and failures remain
unchanged. F4 is OPEN; F5 is gated.

## Question and disclosed model

Can incremental conflict constraints identify an action-relevant nonlinear
actuator law more efficiently than conventional exact, memory-aware inference?
The law is a Boolean three-parent junta on 64 observable actuator coordinates:
`f(x) = T(x[S])`, with an undisclosed three-element parent set and an undisclosed
eight-bit truth table. Every arm knows the same grammar and uniform prior over
parent sets and all 256 truth tables. The grammar includes constant, affine,
parity, conjunction and other nonlinear functions. The realized parents and
truth table are never passed to a policy. This tests online identification
within a disclosed class, not discovery of an arbitrary out-of-class law.

There is no source-training advantage: all arms have the same empty source
corpus and prior. A small six-coordinate fixture permits independent enumeration
of all `choose(6,3) * 256 = 5,120` models. The large exact reference must integrate
over unobserved truth-table entries, rather than favoring a point estimate or
counting compatible supports equally after different numbers of table entries
have been observed.

## Dynamics, cost and observations

Use 16 decision opportunities, episode budget 8, probe price 2, at most two paid
attempts per opportunity and four in the episode. Each successful probe returns
12 legally generated intervention rows. Erased attempts are charged and consume
an attempt. Correct decisions cost 0, incorrect decisions 10 and abstentions 5;
normalized episode cost is `(regret + all paid charges) / (10 * 16)`. Quality is
the fraction of zero-regret decisions; coverage is the nonabstention fraction.
Every arm is evaluated on its own action/probe-dependent state, using paired
exogenous inputs and noise. A response-masked diagnostic pays for and executes
the same interventions while withholding their informative outputs.

The first rejection screen uses honest paid intervention outputs with erasures,
explicit dependent copies, and no fabricated independent evidence from a copy.
It includes persistent mechanisms, a transfer of observable coordinate layout
with preserved semantic coordinate identity, and an unannounced mechanism switch.
Transfer in this screen is a representation/context transfer, not evidence of
learning a previously undisclosed grammar. Switch-boundary resets supplied by a
diagnostic are privileged diagnostics, never primary controls or candidate input.
The finalized source records the precise public generator, seeds and channel
details before generating scored rows.

These preliminary observations are intentionally only a necessary rejection
test. A positive screen is insufficient for CG1/CG2: qualification also requires
the full dependent, conflicting, missing and stale sensor roster, separate
sensor drift and law changes, off-policy swapped histories, true-boundary reset
diagnostics, and the original five controls with documented semantic portability.

### Source clarification before execution

The four rejection-screen channels are clean, duplicate, row erasure and stale
paid replies. Duplicate wrappers carry the same source ID and must be deduplicated.
The erasure channel independently omits 35% of intervention rows. In the stale
channel, 25% of paid packets repeat a prior intervention bank with its original
timestamp and source IDs. These known provenance fields are available equally to
every arm. The preliminary class does not include false hard labels; noisy and
conflicting modalities remain a qualification requirement if this test survives.

The shared acquisition rule evaluates posterior classification risk on 32 public
unlabelled calibration contexts. It buys when `10 * remaining_ticks * mean_risk > 2`,
subject to the common attempt and remaining-budget caps. Both methods may buy
twice at the first opportunity. Cached posteriors are reused when no new evidence
arrives. An incomplete search must not report a complete posterior or exact
certificate; it waits or buys within the legal cap. Eight public layout seeds per
family and four channel modes are the intended initial roster.

In the preliminary switch implementation, a contradiction can start an explicitly
uncertified local suffix. This cannot restore a valid full-prefix certificate.
Until the shared hidden-hazard/segment posterior is implemented and checked, switch
results are diagnostic only. Neither a favorable switch score nor a local suffix
reset may close a qualification gate. Spending and the contradiction flag persist.

## Candidate and strongest available counterstrategy

The candidate maintains conflicts between intervention rows with different
outputs, using a small-cardinality hitting-set search to propose parent sets and
consistent truth-table entries. This is a conventional constraint-search
formulation, not a claim of algorithmic novelty.

The necessary control is optimized exact bitset enumeration over all 41,664
three-parent sets, integrating all compatible table completions. It retains the
same history and uses the same prior, public forecast and acquisition options.
The conventional control receives the same immediate confidence-driven probe
acquisition as the candidate, including two probes in the first tick when legal;
the candidate cannot win solely because its comparator is forced to delay.
Exact reference acquisition and a no-probe variant are reported separately.
If a positive difference remains, add a generic hitting-set/MILP alternative,
wide beam/exchange, SMC/exchange and affine GF(2) controls before qualification.

Start with 2,000,000 declared inference primitives per fit, and record operations,
history/support storage and elapsed computation. A counter for only selected
primitives is not proof of equal total computation. No compute-qualified claim
is allowed until the complete inference, acquisition, updates, sorting,
preprocessing and memory accounting are specified and checked for all arms.

## Ordered decision and evidence

1. Execute the decision-reversal and contradiction/reset regressions. An empty
   full-prefix support must remain empty without an explicit trusted reset;
   spending and violation history survive that reset.
2. Execute the independent small exact model-count and posterior reference.
3. Screen the strongest exact control and candidate on a small fixed public
   seed roster. Store complete uncompressed JSONL rows, source hashes, parameters
   and per-layout costs. Do not treat repeated ticks or policy copies as
   independent samples.
4. Compute the exact control's mean minus a valid attainable-cost lower bound.
   Nonnegative total cost provides a valid but loose zero-cost floor. A ceiling
   at or below +0.05 rejects the design for that family immediately. Do not scale
   a rejected design or reinterpret loose headroom as demonstrated gain.
5. Independently regenerate observations, all paid attempts, state transitions,
   terminal losses and posterior/count checks. If the public comparison fails,
   preserve the failure and leave qualification OPEN. If it survives, complete
   all missing controls and qualification checks before any CG3 work.

The existing strict superiority thresholds remain cost > +0.05, quality > -0.01
and coverage > -0.01 in every family against every matched control, using
simultaneous 95% lower bounds. This exploratory public screen cannot authorize
a new holdout or mark any formal, D1, D2 or overall F4 gate PASS.
