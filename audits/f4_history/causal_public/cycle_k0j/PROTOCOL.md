# K0J: full-episode expected-cost bound on the declared J law

Declared before execution, 2026-12-07. Public development only. **F4 OPEN; F5 gated.**
Companion to [K0](../cycle_k0/PROTOCOL.md). The 1×/2×/4× sweep archive is missing
(see K0); the sweep may have run on the J law rather than the I law, since both
carry the shared four-purchase budget and a 2,000,000-unit operation cap. K0J
repeats the diagnostic on the committed [J specification](../PUBLIC_PROTOCOL_J_POSTERIOR.md).
No executed J result exists in this checkout; none is recovered or asserted.

## Law (unchanged from J)

Dimension 128 or 256; noise s.d. 0.2 or 0.4; coefficients i.i.d. 0 w.p. 15/16 and
±1 w.p. 1/32 each; up to four purchased packets of 12 Gaussian rows (entry s.d.
`1/sqrt(48)`), price 2 each, at most two per calibration tick, budget 8; sixteen
later decisions on Gaussian contexts (entry s.d. `1/sqrt(d)`), correct action
`1[x·w >= 0]`, loss 0/10/5, score `(loss + charges)/160`. Instances here are fresh
draws of this law from a SplitMix-seeded generator (roster bases 96 and 97 million);
they are not J's numpy rosters, which cannot be reproduced without numpy.

## Lower bound (any policy, any estimator, any compute)

Reveal the true support to the bound only. With `k` packets the exact posterior
over the support's signs is enumerated (Gray code, supports up to 24; larger
supports contribute risk 0, which keeps the bound valid). `r_t(k) = 10*min(p,1-p)`.
The path value is `min over k in 0..4 of (2k + sum_t r_t(k))/160`. Extra side
information cannot raise Bayes risk, so the expectation of this value is below
every real policy's expected cost, including policies that buy fewer packets.

## Control expectation

J's fixed-four-purchase class at 1×, 2×, 4× of 2,000,000 counted multiply-adds:
multi-chain single-site Gibbs under the exact prior and likelihood (chains 1/2/4),
Bayesian AMP with the Bernoulli–Rademacher denoiser (damping 0.3/0.5/1), and
coordinate-descent LASSO (multipliers 0.2/0.4/0.8/1.6). Settings are chosen per
cell and multiplier on 100 calibration instances and frozen for 400 evaluation
instances per cell. The best-on-calibration control's evaluation cost upper-bounds
the strongest control's expected cost; omitting J's mean-field and ridge arms can
only overstate headroom. A parallel-tempering Gibbs reference at 500× is reported
as an attainable cost, never as a bound or a matched arm.

## Decision (fixed now)

Pool the four cells equally. `U` = one-sided 97.5% upper limit of the best 1×
control; `L` = one-sided 97.5% lower limit of the bound.

- `U − L <= 0.05`: retire the J four-purchase law as a superiority design.
- Otherwise the support-genie bound is too generous to decide. Then report the
  attainable gap `best 1× control − tempered reference`. If its 97.5% upper limit
  is at or below 0.05 there is no credible room (a credibility judgment, not a
  bound) and the law is not pursued; only a gap above 0.05 justifies building a
  candidate for this law.
