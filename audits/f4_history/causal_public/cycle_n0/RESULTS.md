# N0 result: none of the 80 declared environments has room for +0.05; the wider claim was falsified

> **Status after independent review (2026-12-07).** The 80 numbers below were
> reproduced. The general claim this note first made, that simple textbook rules
> are within 0.015 of the optimum throughout this class of environment, is
> **FALSIFIED**: the falsifier found environments one factor outside the grid
> where every one of the four rules is more than 0.05 above the optimum (largest
> 0.071). In each of them the exact plan closes the gap, so under this
> protocol's own rule they are shortlisted, not room. See
> [Independent checks](#independent-checks). The original title was "no
> environment in the check-and-act class has room for +0.05".

**Public development only. F4 OPEN; F5 gated; holdout sealed. No threshold changed.**
[Protocol](PROTOCOL.md) (SHA-256 `e1b80b9dbb037670d6becebadbefbc2acc2aa8dffe0497cfffd796fcac5e55cc`,
written before the run) · [source](n0_map.cpp) (SHA-256 `303e0426d389c0728ac7e861eea7827951372f4f381cb863c4eb316cb4d56e64`) ·
[all 80 environments](run1/map.json) (SHA-256 `7851e8823e38c267eb9c9d99747a584edc5cc8e2db9f0c1fdc2fbeb936d01cd6`).

Every number is an exact expected cost under the stated law (double precision
recursion, no sampling). `optimum` is the best any causal policy can do.

| Schedule (16 environments each) | Most that buying is worth (never − optimum) | Largest gap, myopic two-check rule | Largest gap, set rule | Largest headroom (best simple rule − optimum) |
|---|---:|---:|---:|---:|
| M small case | 0.2153 | 0.0021 | 0.0415 | 0.0019 |
| four-bit parity repeated | 0.1320 | 0.1100 | 0.0044 | 0.0040 |
| three-bit parity repeated | 0.2924 | 0.2427 | 0.0056 | 0.0038 |
| mixed four-target cycle | 0.1547 | 0.0011 | 0.0213 | 0.0008 |
| eight distinct targets | 0.1835 | 0.0151 | 0.0375 | **0.0151** |

- **Largest headroom over all 80 environments: 0.0151** (eight distinct targets,
  price 2, reliability .85, passive stream on, uniform prior). Only two
  environments exceed 0.005. The declared rule is met on these 80, so no
  candidate is written. That excludes these 80 environments, not every
  environment built from the same parts (see the status note above).
- The class is not trivially flat. Buying checks is worth more than 0.05 in 62
  of 80 environments and up to 0.29. The myopic two-check rule (the archived
  control's objective solved exactly) loses up to 0.243 where three or four
  checks are needed before any pays off. A standard set-valued rule recovers
  that to within 0.006. The set rule is itself weak in other environments (up
  to 0.042), and there the myopic rule is the better one. They are not always
  complementary: with eight distinct targets and a uniform prior both miss at
  once (set rule 0.020 to 0.037, myopic rule 0.003 to 0.015), which is where
  the largest headroom comes from. The smaller of the two gaps never exceeds
  0.0151.
- Tuning a reserve threshold on the myopic rule never helped by more than 0.001.
- Certainty-equivalent replanning is within 0.00025 of the optimum in every
  environment. The protocol treated it as outside a small work and memory
  allowance; that was an assumption, not a measurement. The
  option value of waiting for free evidence, which an exact planner captures
  and these rules ignore, is therefore negligible throughout the class.
- Check: the environment equal to the M small case reproduces M1's bound
  (0.246874969685; difference 1.1e-13).

## What this does and does not show

It shows that in these 80 environments the best attainable cost is already
reached to within 0.0151 by the better of two rules that are standard in the
value-of-information literature. In these 80 a new mechanism cannot beat the
strongest of those by 0.05 because that much cost is not there to save.

It does **not** show that for environments of this kind in general. The first
version of this note said so ("in stationary check-and-act environments of this
size, with a shared four-attempt budget, the best attainable cost is already
reached to within 0.015"). That sentence is false; the counterexamples are in
[Independent checks](#independent-checks). The five schedules were chosen by
hand and turned out to be favourable to the rules.

It does not cover: unannounced switches; more than two relevant blocks (M1
covers three and four for the M law itself); horizons other than eight; larger
budgets; sensor faults beyond erasure and unusable groups; environments whose
rule class is not disclosed. The rules are idealised (no work cap, perfect
recall). The first version called the difference from capped versions slight.
It is not: on M the capped control loses 0.0136 on the persistent family mean,
and up to 0.055 on one schedule, to its own four-times-larger allowance
(falsifier `cap_sweep`). So this map measures room against uncapped simple
rules, not against a matched capped control. Whether a deeper standard planner
fits the matched allowance was not measured here.

## Deviations and corrections

- The protocol says N0 runs only if M1 excludes +0.05. The map was started once
  all 64 persistent schedules had finished and already met the exclusion rule,
  about nine minutes before the roster wrote its family summary (transfer was
  still running). The condition was satisfied but not yet in a receipt.
- The source was compiled once before the protocol was hashed and a compile
  error fixed; no environment was evaluated before the declared run.
- The verifier found two sentences in the first version of this note that the
  data do not support (a claim that the myopic rule is within 0.002 wherever
  the set rule is weak, and "0.015" for 0.0151). Both are corrected above; no
  number in the table or in `map.json` changed.
- The falsifier showed that the title and the general sentence under "What
  this does and does not show" claimed more than 80 environments can support.
  Both are now marked as falsified and the original wording is quoted. It also
  showed that the difference between idealised and capped rules is not slight.
  No number in the table or in `map.json` changed.

## Independent checks

**Verifier: replay PASS** ([report](../verifier_m1/REPORT.md)). A rerun in a
fresh directory gave a byte-identical `map.json`. All 20 table cells match. The
verifier's own solver reproduced the optimum of the largest-headroom
environment (difference 3.5e-13) and, by separate enumeration, `optimum` and
`never` in all 40 environments without a passive stream (4.6e-13). It found the
two wrong sentences listed under Deviations. Not verified by it: the other 38
optima and the rule values other than `never` (same binary only), the validity
of the recursion as mathematics, and that the protocol preceded the run (the
files are uncommitted).

**Falsifier: the 80 numbers stand; the generalisation is FALSIFIED**
([report](../falsifier_m1/REPORT.md), scripts and outputs in
[`falsifier_m1/`](../falsifier_m1/)). An independent brute-force enumerator
reproduced optimum, never, myopic and set-rule values in 48 of the 80
environments (all 40 without passive evidence, 8 with) to 5e-13. Its
counterexamples to the general claim, each confirmed by that enumerator:

| Change from the grid | Environment | Optimum | Never | Myopic | Set rule | Headroom |
|---|---|---:|---:|---:|---:|---:|
| Schedule only | `a&d`, `b^c^d` alternating; price 1, reliability .95, uniform prior, no passive | 0.1973 | 0.3750 | 0.2650 | 0.2527 | **0.0555** |
| Schedule only | same, price 2 | 0.2410 | 0.3750 | 0.2952 | 0.2994 | **0.0542** |
| Horizon 8 to 4 only | first four targets of `eight distinct`; price 2, reliability .95, uniform, passive on | 0.4251 | 0.4999 | 0.4961 | 0.4968 | **0.0710** |
| Horizon 8 to 4 only | same, no passive | 0.4316 | 0.5000 | 0.5000 | 0.5038 | **0.0684** |

Further weakenings it measured:

- Over all 4,369 one-, two- and three-target cycles from the M target
  vocabulary at in-grid settings without passive evidence, 1,211 exceed 0.0151
  and 3 exceed 0.05. With the passive stream on the largest fall to 0.042-0.046.
- Inside the grid's own range, reliability .90 gives 0.0295 on `eight distinct`.
- "Best of four rules" is chosen per environment after the fact. A single fixed
  rule is worse within the 80: set rule up to 0.0415, myopic up to 0.2427.
- Directions that stayed below 0.05: budgets of 2, 6 and 8 attempts (at most
  0.049), horizons 12 and 16 on these five schedules (0.007), other prices,
  reliabilities and erasure rates on these five schedules (0.046), three-block
  M schedules without passive evidence (0.0053).

In every exceedance the exact plan computed without passive evidence closes
the gap (certainty-equivalent replanning within 0.0025 of the optimum). The
protocol fixed in advance that headroom which exists only because the four
rules lack a deeper standard planner is "reported as such, not as room", so
the decision not to write a candidate stands. What does not stand is the claim
that simple rules are always near the optimum.

The falsifier's first-ranked open risk: nothing here measures whether that
exact plan fits the matched work and memory allowance. That question decides
whether any of the shortlisted environments is room, and it is open.

Reproduce from the repository root (the output file must not exist):

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o /tmp/n0_map audits/f4_history/causal_public/cycle_n0/n0_map.cpp
```

```sh
/tmp/n0_map 6 audits/f4_history/causal_public/cycle_n0/run_new_map.json
```
