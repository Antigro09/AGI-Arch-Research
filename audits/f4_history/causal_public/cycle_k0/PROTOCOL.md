# K0: full-episode expected-cost bound on the committed pilot I v2 law

Declared before execution, 2026-12-07. Public development only. **F4 OPEN; F5 gated.**
No threshold, historical result, lock or holdout is touched.

## What is missing, and what this is

The restart note `F4_RESUME.md`, the 1×/2×/4× compute-sweep sources and outputs, the
"rejected cache" candidate, the benchmark with nested free disclosures, and any
executed J results are **not present** in this checkout, on either remote research
branch, or elsewhere on this machine. Nothing from that sweep is recovered or
asserted here. K0 is a reconstruction of the requested diagnostic on the nearest
committed ancestor that carries the same shared budget: pilot I v2
(`../pilot_i/junta_screen_v2.py`): 16 opportunities, price 2, budget 8, at most two
attempts per tick and **four in the episode**, losses 0/10/5, score
`(regret + charges)/160`. I v2 has no free disclosures, so that feature is not tested.

## Lower bound (any policy, any mode, any compute)

Stationary law (persistent; transfer is the same law under a public relabelling).
For a fresh seed draw the mechanism, 16 targets and a canonical sequence of four
clean 12-row packets. Let `r_t(k) = 10*min(p, 1-p)` with `p` the exact posterior
probability of target `t` after the first `k` packets (`r_t(0) = 5`). The path value is

`min over n_t in {0,1,2}, sum n_t <= 4 of sum_t [2 n_t + r_t(n_1+...+n_t)] / 160`.

Validity: unbought packets are i.i.d. and independent of history, so any policy's
evidence at tick `t` is a garbling of the first `K_t` canonical clean packets
(duplicates add nothing; row erasures and stale replays remove information); its
conditional expected loss is at least the Bayes risk `r_t(K_t)` (abstention costs
5 >= r); an operation cap can only add waits; and the pathwise minimum over
schedules is no larger than the cost of the adapted schedule. The schedule
minimum sees future packets (prophet relaxation), so the bound is optimistic.
Budget and the four-attempt cap are carried across ticks by the schedule DP.
Also report the best static schedule (buy `k` packets at tick 0), an achievable
clean-mode cost that brackets the optimum from above.

## Control expectation under the same law

Run the committed `run_episode(world, 'exact')` unchanged on fresh public seeds
1000–1999 of `make_world('persistent', seed, mode)` in all four modes, at operation
caps 1×, 2× and 4× of 2,000,000. Seeds are the independent units; a seed's score
is its mean over the four modes (the I v2 weighting).

## Sizes, statistics and decision (fixed now)

2,000 bound seeds (generator `random.Random(7_300_000_019 + s)`, s = 0..1999) and
1,000 control seeds. One-sided 97.5% normal limits: `U` above the control mean and
`L` below the bound mean; `U − L` is a ≥95% upper limit on expected headroom of
**every** policy against that control. A self-check compares the bound's posterior
with the committed exact fit on 40 random histories.

- If `U − L <= 0.05` at the original 1× cap: no policy can show the required
  expected +0.05 in persistent/transfer; retire the I-lineage four-attempt law
  as a superiority design. The switch family is then not needed.
- Otherwise the prophet bound is inconclusive for this family; compute the
  announced-switch relaxation and a non-anticipative tightening before deciding.

No candidate is run, tuned or selected by K0.
