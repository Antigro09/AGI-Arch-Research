# N0: exact headroom map over a class of different check environments

Declared before execution, 2026-12-07. Public development only. **F4 OPEN; F5
gated; holdout sealed.** Runs only if M1 excludes +0.05 on the M benchmark. It
is the first step of qualifying a different public environment (CG1), not a
candidate, not a superiority run, and not a qualification by itself.

## Why a map and not one more hand-picked design

Three laws have now been measured (pilot I v2, declared J, M). In each, a
matched conventional control sits within a few hundredths of the best cost any
policy can reach. Before proposing a fourth design, measure where room could
exist at all. M1's solver gives the exact optimum of a priced-verification
episode, so a whole class of environments can be screened without sampling
error and without writing a candidate.

## Environment class (80 public environments, fixed now)

Common to all: two decision-relevant two-bit blocks out of four; eight binary
decisions with loss 10; one-bit paid checks with erasure .15, charged when
erased; four attempts shared across the episode and at most two per tick;
check then act within a tick; score `(loss + charges)/80`; stationary world.

Crossed factors:

- price per check: 1 or 2;
- check reliability: .85 or .95;
- passive stream: the L/M stream (one group per tick with probability .75 on a
  uniform bit of eight, likelihood ratio 219:79, 12% unusable, delays
  .70/.15/.15) or none;
- block prior: the L/M correlated prior (.56,.04,.04,.36) or independent
  uniform bits;
- schedule over bits `a,b | c,d`: the M small case (`a^c`, `b&d`, `a^b^c`
  repeated); four-bit parity repeated eight times; three-bit parity repeated;
  a mixed four-target cycle (`a^b^c^d`, `a&c`, `b^d`, `b&d`); eight distinct
  targets (four parities then four conjunctions).

The class deliberately includes regimes unlike M: cheap and reliable checks,
no free evidence, no prior structure, and targets where no one or two checks
have any value on their own.

## Quantities (all exact, IEEE double, no sampling)

- `V*`: optimum over every causal policy with perfect recall, by the M1
  recursion. Check fixed now: the environment equal to the M small case must
  reproduce M1's `L_8 = 0.24687496968489` to 1e-10.
- Conventional acquisition rules that fit a small fixed work and memory
  allowance, each evaluated exactly under the true law, all with the Bayes
  action:
  1. never buy;
  2. myopic two-check value of information: the archived control's acquisition
     objective solved exactly (remaining decisions, no future passive evidence,
     contingent second check in the same tick, buy on positive net value);
  3. the same with a reserve threshold, best of {.25,.5,1,2,3} chosen per
     environment after seeing the result (this favours the control);
  4. receding-horizon set value of information: value every multiset of up to
     the remaining attempts as if bought now, buy the first bit of the best set
     if its net value is positive, replan after every outcome.
- Reference outside the allowance, reported only: certainty-equivalent
  replanning (exact plan for the model without passive evidence, replanned as
  evidence arrives).

`headroom(env) = min(rules 1–4) − V*`.

## Decision (fixed now)

- If the largest headroom over the 80 environments is at most 0.05, no
  environment in this class can host a +0.05 win over even these simple
  conventional rules. The class is excluded; no candidate is written for it.
- If some environment exceeds 0.05 it is only shortlisted. Before CG1 could be
  claimed it would still need: the strongest matched controls implemented under
  declared work and memory caps (the rules above and any deeper planner that
  fits the caps), persistent, transfer and unannounced-switch families,
  dependent, conflicting, missing and stale observations, and a lower limit of
  the headroom above 0.05 in every family. Only then is a candidate derived.
- A shortlisted environment whose headroom exists only because rules 1–4 lack a
  deeper but standard planner is reported as such, not as room.

Nothing here changes a threshold, opens a holdout or advances F5.
