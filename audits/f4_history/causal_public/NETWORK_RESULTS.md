# Public pilot C: delayed-feedback network calibration — rejected

**F4 OPEN; F5 gated. No confirmatory opening.** This is a public-development continuation of PUBLIC_PROTOCOL_C.md, not D1 or D2. Earlier pilot A and B results and all historical locked evidence remain intact. No threshold, scoring normalization, or charge was changed after results.

## Executed network pilot

192 independently seeded public layouts, 64 per family, 24 opportunities, ten arms; 46,080 decision records across 1,920 arm episodes. Each contact costs 2, including erasures; total episode budget 8; maximum two attempts per opportunity. All policies follow their own bank trajectories. The masked-payload diagnostic follows the candidate's exact paid query schedule; it receives no payload. The sensor copies, stale, conflicting, missing and drift cells describe a known-bank nuisance and intentionally supply no additional hidden law information. This is not a learned multimodal perception benchmark.

| Family | Joint immediate | Greedy path | Strong beam | Target-path union candidate | Candidate benefit vs beam | Simultaneous lower cost limit |
|---|---:|---:|---:|---:|---:|---:|
| Persistent | 0.347656 | 0.318359 | 0.278906 | 0.302604 | -0.023698 | -0.067233 |
| Transfer | 0.438151 | 0.412891 | 0.358854 | 0.383594 | -0.024740 | -0.057113 |
| Switch | 0.408854 | 0.380469 | 0.378646 | 0.393099 | -0.014453 | -0.049777 |

The candidate clears only 8 of 24 public family/control joint comparisons using the strict +0.05, -0.01, -0.01 criteria. None against beam. Its quality benefits versus beam are -0.024089, -0.024740 and -0.014323; coverage benefit is zero. Descriptive paired cluster resampling uses 2,500 draws with stratification by the four public sensor cells. These are not confirmatory intervals.

Independent GF(2) elimination replay reproduced all 46,080 decisions, conditional posterior terminal risks, 6,030 attempts, 1,469 erasures and 12,060 paid cost units. It checked legal contacts, bank transitions, budgets, sensor generation, masked-charge equality, terminal decisions and realized loss. The exact small-network reference independently compared enumeration of all hidden signs against GF(2) belief recursion; all six budget/bank cases agreed, 1,200 memo states each. Proposal choices for the large approximate planners were recorded, not independently reoptimized. Beam cap 1,800 vs candidate 1,200 proposals per planning decision; beam is deliberately stronger, and full equal-compute qualification is not established. Negative screening only.

## Stronger CG1 headroom check

The zero oracle floor is too permissive. A graph-constrained relaxation gives any policy free bank selection, immediate successful delivery of all purchased distinct relations, no timing penalty, and even the benefit of using every acquired edge across switches. At most four successful probes are possible. In each stable epoch unconnected target parity remains uniform conditional on legal observations. For selected edge set S, the relaxed expected cost lower bound is [2|S| + 5(24 - covered(S))]/240, with a tick covered if either bank's target endpoints lie in one connected component of S. Minimize over all legal sets of size at most four. This is an expected-cost relaxation, not a lower bound on every realized score. The per-family means are 0.119010, 0.214974 and 0.125326. Independent from-scratch enumeration verified 65,767,872 subsets including cycles across all 192 layouts.

That relaxation is still loose, so compute the true finite-horizon Bayes optimum for the two stationary-law families. A successful parity query contributes an equality between hidden signs. Conditional on the known reply history, the unknown relation between disconnected components is fair. Thus terminal expected regret is exactly 0 or 5 and future information value depends only on the partition, not the observed signs. Public bank is determined by the conveyor flips and parity of attempts spent. With k attempts remaining, define V_k(P,t) before any attempt and W_k(P,t) after one attempt, allowing an ordinary (not guaranteed retry) second attempt. Stop pays terminal risk and V_k(P,t+1). A first query e costs 2 and branches with probabilities 1/4 (erasure; P) and 3/4 (success; P joined with e). In each branch take the minimum of the ordinary W_{k-1} continuation and the same-contact guaranteed retry costing 2 plus the terminal-and-next-tick value of the joined partition with k-2 attempts remaining. When k=0 only the terminal sum remains; k=1 permits at most one ordinary attempt or a guaranteed repeat when legal. This exhausts all legal policies, not merely fixed sequences or a heuristic proposal menu.

| Stationary family | Exact expected beam cost | Exact optimal Bayes cost | Maximum possible expected gain over beam | Required |
|---|---:|---:|---:|---:|
| Persistent | 0.2992589314778646 | 0.2688799540201823 | 0.0303789774576823 | > 0.05 |
| Transfer | 0.3711161295572917 | 0.3346173604329427 | 0.0364987691243490 | > 0.05 |

The optimum was also executed on each public channel: realized means 0.253125 and 0.345703125, respectively. These realized values are not the expected headroom bound. The primary solver explored 1,779,181 and 1,779,228 states. A separately written integer-arithmetic Bellman solver using canonical vertex partitions rather than successful-edge keys exactly reproduced every optimal value (128 layouts; 3,113,740 independently enumerated memo states). Independent GF(2) rational accounting of all beam/greedy/candidate erasure branches reproduced 384 policy trees and 76,984 nodes (4,671 query nodes, 72,313 terminal nodes). It verifies every recorded branch and expected value, not independent large-graph proposal optimization. Full exact switch optimum was not computed.

Even a perfect Bayesian decision policy cannot achieve the required +0.05 expected gain over the current strong beam on these public stationary layouts; against an exact matched Bayes reference it cannot improve expected cost at all. This is a finite-layout expected-cost conclusion under the declared known stationary model, not a universal population impossibility or a claim that all causal-grounding approaches fail.

## Gate decision

Pilot C is rejected at CG1/CG2. Do not spend CG3 proof or D1/D2 custody on it. The exact planner is a useful reference, not a winning F4 candidate. F4 remains OPEN and F5 gated. No extra holdout opened.

Future public work should seek a real, computationally intractable hidden-mechanism task where a structured contender has a demonstrable decision-focused compute advantage over strong, equally informed memory-aware planners. Symbolic Alchemy is a relevant hidden-chemistry benchmark (https://github.com/google-deepmind/dm_alchemy), but its ideal-observer reference and reward contract cannot simply be relabeled as F4 superiority. Active Causal Discovery Benchmark (https://github.com/qpiai/Active-Causal-Discovery-Bench) has intervention budgets but scores structure recovery; it needs a prospectively defined action-decision adapter, comparable control roster, and headroom check. Neither has been executed here. No score, control, or family may be discarded to manufacture a pass.

## Reproduction and receipts

The execution sources are seven standalone C++17/Python files: network_pilot.cpp, network_replay.py, network_bound_replay.cpp, network_exact.cpp, network_exact_replay.cpp, network_expected_tree.cpp, network_expected_replay.py. The raw traces and complete descriptive intervals were generated in a scratch workspace; SHA-256 source/evidence manifest accompanies this checkpoint. All new runs are public. Build with a C++17 compiler using -O3 -Wall -Wextra -Werror; Python scripts use the standard library. The independent replay is not the required native Lean D1. No Lean/Lake executable was available in this execution environment.
