# HRG-F result: INFEASIBLE. No policy within the cap can beat always-wait by more than 6.25%, and the Lean construction cannot run under the cap

**HRG-1 stops here under the declared verdict rule. HRG-1 OPEN with blocker
"infeasible under the declared cap"; no gate passed. Proof work stays paused.
No preregistration, D1 or D2 work was started. F5 gated, not started.**

Declaration: [HRG_F_DECLARATION.md](HRG_F_DECLARATION.md), SHA-256
`e85dbef9d4c276d24b398865b910486ae051f6c7e15743b638f06f9f0a2f4386`, hashed at
2026-12-08T03:45:41Z before the simulator was written. Simulator
[fz1_sim.cpp](fz1_sim.cpp), output [fz1_results.tsv](fz1_results.tsv), hashes in
`receipts.sha256`. Nothing in the declaration was changed after the numbers.

## Verdict by criterion

| Criterion | Number | Required | Outcome |
|---|---|---|---|
| F-a exact inference under the cap | Exact posterior needs ≥ N = **1,048,576** evaluations once any observation is held (formal); the exact-posterior reference used **3,338,111** per DISC episode on average (51× the cap). Cap **H = 65,536** | lower bound > H | **PASS** (16×) |
| F-b oracle vs strongest capped control | Oracle 0; strongest capped control 24.000 (always-wait, exact) in every family; reduction **100%**, lower bound 100% | ≥ 40% | **PASS, but vacuous**: the oracle is given the rule |
| F-c headroom for any policy within the cap | Every non-privileged policy within the cap costs at least **L_cap = 22.5** (22.49999 in CHG); best possible reduction against always-wait **6.25%** | ≥ 30% | **FAIL** in every family |
| F-d identifiability | 16 legal replies of layout A single out the rule with probability ≥ **0.99976** (formal); 0 other matches in 1,000 episodes | ≥ 0.95 | **PASS** |
| F-e Lean construction under the cap | Any implementation with `ground`'s outputs needs ≥ **1,048,576** evaluations by its second decision; the literal definition needs about **1.76 × 10^13** at its first decision | ≤ H | **FAIL** |

Under the owner's two criteria alone, (a) and (b) pass. The declaration
added F-c and F-e to the verdict rule before any number was computed. F-c
fails: a privileged oracle's 100% says nothing about what a policy without
the rule can reach. F-e fails: the learner the Lean proof is about cannot run
under the cap.

## Costs per family (1,000 episodes each; mean, standard error)

| Family | K0 always wait (capped) | K1 capped scan | U1a exact posterior (uncapped, reference) | U1b with re-check (uncapped, reference) | Oracle (privileged) |
|---|---:|---:|---:|---:|---:|
| DISC | **24.000** (0) | 35.480 (0.406) | **15.757** (0.213) | 21.364 (0.218) | 0 |
| REUSE | **24.000** (0) | 36.140 (0.485) | **16.687** (0.344) | 21.532 (0.221) | 0 |
| CHG | **24.000** (0) | 37.330 (0.393) | 59.330 (0.567) | **42.862** (0.440) | 0 |
| SAME | **24.000** (0) | 35.480 (0.410) | **16.746** (0.367) | 21.412 (0.201) | 0 |

Bold marks the strongest capped control and the strongest uncapped reference.

- **Strongest capped control:** always-wait in every family. The capped
  scan is worse. It pays 10 checks and covers about 4.5% of the class, and
  half of its 90 to 108 "matches" per 1,000 episodes were wrong rules: 10
  replies give 4^10 = N signatures, so false matches are as likely as finding
  the true rule.
- **Strongest uncapped reference:** 15.76 to 16.75 in the persistent families
  (34% to 30% below always-wait). It is not a scored arm, and it uses 51 times
  the cap. In CHG it is **worse** than always-wait (42.86): without re-checks
  it keeps acting on the old rule; with one re-check per round it spends the
  budget and cannot relearn after the change.
- **The gap between them** is the headroom that exists without the cap. F-c
  shows none of it can be reached within the cap.

## Derivations

**Model of the class.** The tables are drawn by a fixed pseudo-random
generator that policies may not run, and no summary of the class may be stored
in a policy. The bounds treat the tables as i.i.d. uniform. For the one
generated table this rests on that no-embedded-knowledge rule and on
splitmix64 acting as a random function. Neither is proved.

**F-a.** Suppose a policy holds one observation of probe `p` with value `o`.
Then the posterior weight of each rule depends on `resp(i, p)`. Any unread
entry could take either value and change the posterior. So computing it
exactly reads at least one entry per rule: ≥ N = 1,048,576 evaluations, 16
times the cap. An episode holds an observation unless it has no free reading
in 12 rounds (probability 2^−12) and no paid reply.

**F-c.** Fix round `t` and let `i*` be the rule active there. It is uniform
and independent of every other rule's table.
- **Chance of finding the rule.** A policy evaluates at most H entries, so
  at most H distinct indices. Until it has evaluated `i*`, the observations
  are equally likely under every unevaluated index, so `i*` is uniform among
  them. By induction, the chance that `i*` is among the first `h` distinct
  indices evaluated is exactly `h/N`. Hence the chance it has been evaluated
  by round `t` is at most H/N = 1/16.
- **Cost without it.** Observations reveal only reply entries. If `i*` has
  not been evaluated, `act(i*, x_t)` is uniform on four values and
  independent of everything the policy knows. Any action is then wrong with
  probability 3/4, so the round costs at least min(w, ¾m) = min(2, 7.5) = 2.
- **Total.** Summing over 12 rounds: L_cap ≥ 24·(1 − 1/16) = 22.5; in CHG
  the rule after the change is uniform over the N − 1 others, giving
  22.49999. Checks only add cost.
- **Result.** Against always-wait (24) no policy within the cap reduces cost
  by more than 1.5/24 = 6.25%. That is far below 20%, let alone the 30%
  F-c requires.

**F-d.** Another rule matches all 16 layout-A replies with probability
4^−16. The expected number of such rules is (N − 1)/4^16 = 2.44 × 10^−4, so
the rule is singled out with probability at least 0.99976. Layout B has the
same bound. Measured: 0 other matching rules over 1,000 DISC episodes.

**F-e.**
- **Any faithful implementation.** `ground` buys a useful probe at its first
  decision, because with no evidence the candidates are the whole class and
  disagree on actions. At its second decision it uses `cands` after that
  reply: exactly the rules with `resp(i, p) = o`. Outputting this list exactly
  reads `resp(i, p)` for every rule, so it takes ≥ N evaluations, 16 times
  the cap.
- **The literal Lean definition.** `pickProbe` calls `worstCell`, which
  filters the candidate list once per candidate: N(N + 1) ≈ 1.1 × 10^12 reads
  per useful legal probe, about 1.76 × 10^13 over the 16-probe menu at the
  first decision.

## Why this is structural, not a matter of these numbers (argument, not a theorem)

On a class given as an explicit list, the exact posterior and the version
space that `ground` keeps cost the same order of work: each needs every rule
checked against the evidence, Θ(N) evaluations per episode when done
incrementally. The exact-posterior reference used 3.2N.

- **Cap below N.** F-a holds, but then F-c's argument applies: a policy
  within the cap rarely touches the true rule and is close to blind.
- **Cap above that order.** The exact posterior becomes computable, F-a
  fails, and strong controls are the exact planners that closed the N1/N2
  gaps.
- **Between the two.** Only a constant-factor window remains. There the
  strongest capped control can run the same incremental version space as the
  learner, so a 20% advantage would have to come from a better algorithm than
  that control's, not from inference the control cannot afford.

A structured class (for example sparse linear rules) can make the exact
posterior hard while approximations stay cheap. `ground` does not exploit any
structure, and that setting is the one pilots J and K0J already tested, where
the strongest approximate controls nearly closed the gap.

## What was not done

- No independent replay of these numbers. The verdict rests on F-c and F-e,
  which are formal and do not depend on the simulation.
- No other class was tried. The declaration fixed FZ-1, and choosing another
  class after seeing these numbers is what the owner ruled out.
- U1a and U1b are myopic references, not optimal planners.
- The F-c bound is proved here on paper only; it is not in Lean.

## Reproduce

```sh
cd audits/hrg1
clang++ -O2 -std=c++17 -Wall -Wextra -o /tmp/fz1_sim fz1_sim.cpp
/tmp/fz1_sim > /tmp/fz1_results.tsv     # about one minute; peak memory 47 MB
diff /tmp/fz1_results.tsv fz1_results.tsv && shasum -a 256 -c receipts.sha256
```
