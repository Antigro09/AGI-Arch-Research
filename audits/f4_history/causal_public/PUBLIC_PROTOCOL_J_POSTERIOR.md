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

## Decision and preservation

Save complete runnable sources, source hashes, parameters, selected settings,
per-instance public data/decision receipts and all outcomes in a new directory
that refuses overwriting. Layout instances, not their repeated target decisions,
are the independent units. A zero attainable-cost floor is valid but loose.
Require an actual public cost advantage greater than +0.05 over every strong
control before spending work on a full J grounding environment; any lesser
result rejects this proposed method configuration. A positive necessary screen
would still leave original control portability, three primary families,
dependence/conflict/drift, intervention dynamics, independent replay and resource
qualification OPEN. CG3, CG4 and CG5 remain gated until all those requirements
are satisfied. No D2 or F5 execution is authorized by this file.
