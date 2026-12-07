# J: noisy sparse causal posterior — necessary public inference screen

Declared before scored execution, 2026-12-07. This is public development and
cannot itself pass CG1/CG2. It tests whether a different inference method has a
credible advantage before building another full control environment. Original
F4 results, metric definitions and all three thresholds remain unchanged;
F4 OPEN, F5 gated, no holdout.

## Motivation and limits

H/H2 used highly informative interventions that allowed conventional sparse
search to recover the law cheaply. I's candidate and exact reference integrate
the same finite posterior, so a difference requires a resource limit. J instead
tests approximate posterior inference when calibrated interventions remain
noisy and many signed sparse mechanisms remain plausible. A true posterior
mean need not agree with a maximum-likelihood or maximum-posterior mechanism.
Whether this helps downstream binary decisions is an empirical question.

The candidate uses Bayesian approximate message passing (AMP) with a shared
Bernoulli-Rademacher prior. AMP and finite-alphabet message passing are existing
methods, not an originality claim. Their asymptotic analyses are not finite
sample guarantees for this experiment and cannot stand in for CG3.

Primary method references:

- Donoho, Maleki and Montanari, *Message-passing algorithms for compressed
  sensing*: https://pmc.ncbi.nlm.nih.gov/articles/PMC2767368/
- Muller, Sejdinovic and Piechocki, *Approximate Message Passing under Finite
  Alphabet Constraints*: https://arxiv.org/abs/1201.4949

## Public model and preliminary comparison

The hidden actuator coefficient vector has independent entries with prior
`P(w_j=0)=15/16`, `P(w_j=+1)=P(w_j=-1)=1/32`. Every algorithm receives this same
prior, measurement model and noise level. A legal intervention supplies a public
row of a Gaussian measurement matrix and a noisy scalar response `A w + noise`.
Matrix entries have standard deviation `1/sqrt(48)`. No algorithm receives the
realized coefficients or target action labels. All estimates are produced from
the same acquired data. Identification is within this disclosed class.

The predeclared public difficulty grid is dimension 128 or 256 and response noise
standard deviation 0.2 or 0.4. Do not quietly drop a failing cell. Four purchased
12-row calibration packets cost 2 each, with total budget 8; at most two packets
can be acquired in each of the two calibration ticks. This preliminary batch
screen scores 16 later independent decision contexts, before introducing active
probe selection, law switching, motion, missingness or source dependence.
Correct action costs 0, incorrect action 10 and abstention 5. The normalized
score is `(decision loss + all 8 calibration units) / 160`. No-probe arms, if
reported, have zero calibration charge. This phase is an inference experiment,
not a closed-loop grounding benchmark or a new normalization of old evidence.

### Numerical and sampling specification before execution

Target contexts are independent Gaussian vectors with entry standard deviation
`1/sqrt(dimension)`. The correct action is 1 exactly when `x @ w >= 0`, including
the zero-coefficient/tie case, and 0 otherwise. Finite inferred probabilities
produce a binary decision at threshold 0.5; invalid nonfinite estimates cause an
explicit wait with loss 5 and coverage 0. Exact and sampled Bayesian estimators
predict the probability of the sign event, not merely the sign of the posterior
coefficient mean. AMP/mean-field integrate signs over 128 draws from their
factorized approximate posterior. This supersedes the permitted Gaussian
sign approximation; it preserves the positive probability of an exactly zero
coefficient vector. Point controls use labelled signed point predictions.
These approximation differences are not calibration or convergence proofs.

Use eight public calibration instances per cell, followed by sixteen public
evaluation instances per cell. Candidate damping menu: 0.3, 0.5, 1. Gibbs chain
menu: 1, 2, 4, with 50% burn-in and at most 128 retained states. Mean-field restart
menu: 1, 2, 4, selected internally by observed-data ELBO. LASSO multiplier menu:
0.2, 0.4, 0.8, 1.6 times `sigma * sqrt(2 * log(dimension))`. A Gaussian-prior ridge
control uses `lambda = sigma^2 / (1/16)` and is labelled as that approximation.
ARD is not silently substituted for it. The source records the remaining exact
solver and selection rules before fitting.

Instance seeds are `base + 10000 * dimension + round(1000 * sigma) + index`, with
public calibration base 41,000,000 and public evaluation base 73,000,000. The draw
order is coefficients, measurement matrix, measurement noise, then target
contexts. All algorithms receive identical calibration/evaluation observations
and target contexts. Solver interfaces receive only acquired arrays, public
targets, prior and noise information, not coefficients or scoring labels.

Candidate AMP damping and conventional-control hyperparameters may be selected
only on a separately numbered public calibration roster. Select from a declared
finite menu, report all calibration results, and freeze those choices before
the next public evaluation roster. Both rosters remain development data, not a
confirmatory split. No algorithm may use evaluation truth for tuning.

## Controls and numerical checks

Use genuine single-coordinate Gibbs conditional sampling under the same discrete
prior and Gaussian likelihood, multi-start mean-field inference under that prior,
and strong conventional LASSO/ARD approximations. Include multiple Gibbs chains
or restarts when the common resource allowance permits; do not claim convergence
from an unverified finite chain. Hyperparameter tuning exposure is shared.
A claim only against a weak point-estimate control is insufficient. Any positive
screen requires stronger mixing/tempering, numerical convergence diagnostics,
fully matched accounting and a qualified Bayesian reference before CG2.

Check the scalar denoiser and coordinate conditionals against direct enumeration
on an eight-coordinate `3^8 = 6,561`-model fixture, using stable log weights and
explicit prior probabilities. Approximate algorithms need not equal the small
exact posterior; report their approximation errors rather than calling a
statistical mismatch an implementation pass.

Use a common initial inference budget of 2,000,000 multiply-add units per fit and
log preprocessing, iterations, prediction and sampling operations, memory and
actual CPU/wall time. Counted matrix operations alone do not establish equal
total compute: clearly mark incompletely accounted operations and refrain from
compute-qualified claims until that issue is closed. No budget may be changed
after seeing evaluation results within this screen.
Dense Gram preprocessing is not free: a 48-by-256 matrix requires 3,145,728
multiply-add units for `A.T @ A`, exceeding the allowance before any iteration.
Use an honestly charged alternative, or report that estimator as unavailable
under this budget. Do not omit this cost from a comparison.

## Decision and preservation

Save complete runnable sources, source hashes, parameters, selected settings,
per-instance public data/decision receipts and all outcomes in a new directory
that refuses overwriting. Layout instances, not their repeated target decisions,
are the independent units. A zero attainable-cost floor is valid but loose.
For the fixed-four-purchase inference policy class, the stronger floor is
`8 / 160 = 0.05`: even an error-free method pays those eight units. Thus a
strongest-control cost at or below 0.10 cannot leave strict +0.05 headroom within
this preliminary class. When coverage is one, paired cost benefit equals paired
decision-quality benefit because the common purchase charges cancel.
Require an actual public cost advantage greater than +0.05 over every strong
control before spending work on a full J grounding environment; any lesser
result rejects this proposed method configuration. A positive necessary screen
would still leave original control portability, three primary families,
dependence/conflict/drift, intervention dynamics, independent replay and resource
qualification OPEN. CG3, CG4 and CG5 remain gated until all those requirements
are satisfied. No D2 or F5 execution is authorized by this file.
