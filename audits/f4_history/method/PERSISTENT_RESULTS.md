# F4 full-prefix physical support — development continuation

**Overall F4 OPEN; F5 gated. No confirmatory opening.** This branch adds an exploratory method, not a new verified F4 root.

## Design and proof obligations

The existing temporal support filter only projects the last compatible set through a single public transition. The new prototype retains whole compatible prefixes and imposes three persistent physical invariants: fixed local lock bits on a station revisit, identical lock bits for previously observed route-1/route-2 moves ending at the same physical door, and a stable dispenser bit at each arrival station when the credential was absent or consumed. Successful movement is observed publicly. Each policy uses only its own purchased replies. Statistical proposal masses are the original aligned history model filtered by these invariants; this is a heuristic posterior, not an exact joint generative model.

AND/OR DAG (all new formal obligations remain OPEN):
- P1: formalize persistent station, door and dispenser invariants and clean-prefix contract; OR: explicit finite maps or existential full-world history.
- P2: prove incremental support equals exhaustive feasible-prefix projection (P1); OR: induction over prefixes or finite path enumeration.
- P3: prove true-world retention, with explicit reset and stale-prefix violation handling (P1–P2).
- P4: prove the narrowed offer is no larger than the original packet offer, and refine the protected tree gate for the new support (P2–P3).
- P5: prove unconditional action, legal-query, budget and attempt bounds and the clean-prefix decision guarantee plus flagged-episode cap (P4).
- P6: strict Lean build, exact axiom checks and native D1 independent replay (P1–P5).
- P7: superiority on an admissible prospectively frozen confirmatory design (P6). Current fixed-opportunity margin is blocked by the oracle ceiling; no new holdout was opened.

## Development experiment

The original released D2 primary same-opportunity traces, 100 layouts per family, four cells and four ticks, are reused as development only. Original prices, budget 8, at most 2 attempts, frozen public fit and encoder observations, five original controls, budget-aware unrestricted control, and history-aware unrestricted control remain matched. The new constrained arm is named persistent_cert for its finite tree-risk checks, not as a claim of new Lean certification.

| Arm | Compound | Fork | Inspection |
|---|---:|---:|---:|
| Original joint | .040650252 | .048922333 | .041725639 |
| Previous history-constrained | .11067 | .11004 | .10464 |
| Persistent constrained | .109731150 | .107547413 | .103156977 |
| Previous history unrestricted | .025445394 | .030919510 | .021117783 |
| Persistent unrestricted | .025445394 | .030919510 | .021004146 |
| Budget-aware unrestricted | .039893457 | .048852888 | .041547068 |

Frozen 2500-draw max-absolute-studentized bootstrap, applied descriptively to 63 development components per variant, yielded 2/21 family-control comparisons passing all three strict lower thresholds for the constrained arm and 7/21 for unrestricted. Against original joint, the constrained cost lower limits are -0.085287, -0.074704, -0.078272; unrestricted +0.008544, +0.009314, +0.009941. The cost threshold is +0.05. Against the history-matched control, the unrestricted point gains are zero, zero, and +0.000114. No new confirmatory superiority claim.

Independent replay passed all 14,400 new arm decisions, including 9,600 full-prefix support comparisons and 4,800 constrained tree/resource checks with zero constrained truth exclusions. It enumerates support separately from public loss tables, reconstructs terminal actions, legal purchased replies, charges and metrics, and checks each constrained tree's worst-case finite risk and original offer cap. It does not independently reoptimize the statistical proposal or regenerate perception; both statistical analyses use the existing frozen bootstrap implementation. The first development run and replay were executed in a separate scratch checkout; no existing lock or trace was edited. Lean/Lake was unavailable in the execution environment, so there was no new native build or D1 audit. Empty/invalid-prefix and adversarial stress cases still require verification before any deployment.

## Reproduction

From the repository root, choose a nonexistent output directory:

```sh
python3 -B audits/f4_history/method/persistent.py run /tmp/f4-persistent-new
python3 -B audits/f4_history/method/persistent.py replay /tmp/f4-persistent-new
```

The source is byte-identical to the executed source (Git blob b7339b201841bf4072e18deb9e5a3df2f3d12487). Original run SHA256: summary.json 3ff6196dbef1c1adae04d378337d493740fdfa07eb5fb004ccb06cf3f31aaac6; compressed traces 452ab96450660ff079d9009f2fa647689c6b92fb4e77cc204fa107b20da05901. Gzip timestamps may differ on regeneration; compare raw records and numerical values rather than compressed-byte digests across new runs. The separate output directory contains full comparison intervals and replay receipt.

## No-go under current scoring

For every policy on identical fixed opportunities, normalized regret plus inspection price is nonnegative. Thus the mean cost benefit against joint is at most the joint planner's mean cost. On the amended released evaluation these maxima are compound 0.0373947730, fork 0.0510344758, inspection 0.0411581043. In compound and inspection, even an oracle cannot reach +0.05 at the point estimate, much less its simultaneous lower bound. The independently recalculated archived public compound headroom uses 2,048 pairs, 65,536 decisions and 13,551 paid attempts; exact mean 1724895253/43109580800, upper95 0.04215719893335094. Admission-adjusted upper95 0.04459026239889649 (80/80 admissions; lower97.5 admission probability 0.9549359649323077; unconditional upper97.5 0.042580845250475015). The recheck verified archived locks and cost arithmetic, not a fresh physical rerender. These are probabilistic bounds under the declared generator, not impossibility for every future sample.

Keep the original thresholds and failure. A new scientific design would need prospectively justified tasks with material decision headroom, matched controls, explicit error control and a verified candidate; it must be labeled as a new benchmark, not retroactively treated as passing the frozen gate. Do not open a new holdout or advance F5 on this branch.
