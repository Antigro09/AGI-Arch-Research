# K0 result: the pilot I v2 four-attempt law has no room for +0.05

**Public development only. F4 OPEN; F5 gated. No holdout opened, no threshold changed.**
[Protocol](PROTOCOL.md) (SHA-256 `b65d43d26a1a13267ef0b53af5c226d790755fe83a53043d976129e338af5c45`,
written before the run) · [source](episode_bound.py) · [summary](run1/summary.json) ·
per-seed receipts in `run1/`.

| Quantity (stationary law, normalized cost) | Mean | One-sided 97.5% limit |
|---|---:|---:|
| Prophet lower bound on any policy, 2,000 seeds | 0.049882 | ≥ 0.048785 |
| Exact control at 1× cap, 1,000 seeds × 4 modes | 0.082278 | ≤ 0.086452 |
| Exact control at 2× cap | 0.081231 | ≤ 0.085318 |
| Exact control at 4× cap | 0.076581 | ≤ 0.079600 |

Upper limit on expected headroom of **every** policy against the exact control:
**0.03767** at 1×, 0.03653 at 2×, 0.03081 at 4×. All are below +0.05, so the
predeclared rule retires the I-lineage law (persistent and transfer) as a
superiority design. The switch family was not needed and was not run.

Supporting observations: the control's clean-mode cost is 0.05926. Operation-cap
waits (1,180 incomplete fits at 1×, 124 at 2×, 0 at 4×) are worth at most 0.0057.
The posterior self-check against the committed exact fit had maximum error 0.

**Correction (found by the falsifier).** The first version of this note said that
buying all four packets at tick 0 costs 0.05712. That schedule is illegal: the
harness allows two attempts per tick. The `best_static_clean_cost` entries for
three and four packets in `run1/summary.json` (and the "achievable" wording in
the protocol) are therefore not attainable costs and must not be cited. The legal
two-then-two static schedule costs 0.0626, and the best legal non-anticipative
policy the falsifier found costs 0.0519, which is 0.0021 ± 0.0007 above the
prophet value on the same seeds. The lower bound and the decision do not use the
static figures and are unaffected.

## Independent checks

- **Verifier: PASS.** A rerun in a fresh directory reproduced `bound_seeds.jsonl`
  and `control_seeds.jsonl` byte-for-byte and every summary field except
  `seconds`; the recorded protocol and source hashes match the files; an
  independent recomputation from the per-seed files gives L = 0.048785,
  U = 0.086452, U − L = 0.037668.
- **Falsifier: no counterexample found** (not a verification). Its
  [checks](../falsifier_k0/k0_checks.json) match the posterior against an
  independent brute force at 6–8 coordinates (53,760 queries, error 0) and the
  schedule DP against enumeration of all 4,573 legal schedules; no simulated
  policy fell below 0.0488.
- **Per mode** ([falsifier bounds](../falsifier_k0/k0_mode_bounds.json)): the
  clean-information bound alone does not cover erasure mode taken by itself
  (0.1252 − 0.0488 = 0.076). Mode-specific bounds give headroom upper limits of
  0.0139 clean/duplicate, 0.0267 erasure, 0.0214 stale and 0.0175 for the mode
  mean, all below 0.05.
- **Outside the law:** the bound assumes no outcome feedback and true randomness.
  The Python generator seed can be inverted from the first public target, which
  recovers the mechanism at zero cost. That is a harness leak any future
  held-out use of this generator would have to close, not a legal policy.

Scope: this is the committed I v2 law, not the missing sweep benchmark; it has no
free disclosures. The bound is an expectation under the declared generator with
normal-approximation limits, not a pointwise or distribution-free statement.

Reproduce from the repository root (new output directory required):

```sh
python3 -B audits/f4_history/causal_public/cycle_k0/episode_bound.py \
  audits/f4_history/causal_public/cycle_k0/run_new 2000 1000 16
```
