# Fact sheet: what the paper may claim, where each number comes from, and what limits it

Every number below is in `generated/numbers.json` with its source file, and in
`generated/numbers.tex` as a `\Num...` macro. Regenerate with
`python paper/scripts/make_figures.py` from the repository root. The script recomputes the
held-out scores with the project's own scoring code (`continual/summarize_round4.py`) and
stops if they differ from the committed `summary_heldout.json`.

Key commits on branch `claude/project-thread-6cclqc` (PR 2): preregistration locked in
`8a41e3a`; held-out result committed in `be03496`.

## Claimable results

| # | Claim | Numbers | Source | Seeds |
|---|---|---|---|---|
| R1 | Preregistered claim 1 holds on held-out: mean old-task floor (bar L_old, was "F1") of 1-bit audited replay is at least 3.0 points above 8-bit audited replay ("baseline (a)") on both deciding benchmarks | Split-MNIST 87.50 vs 80.10, margin +7.40 (SE 0.40, per-seed 4.36 to 10.97, 20/20 seeds ahead); Permuted-MNIST 91.19 vs 80.49, margin +10.70 (SE 0.32, per-seed 8.66 to 13.95, 20/20 ahead) | `continual/results/round4/heldout/summary_heldout.json` (`rule1`); per-seed records under `continual/results/round4/heldout/` | held-out 100-119 |
| R2 | Test-set exceedance diagnostic: no run of the variant had a final old-task floor above measured test accuracy. This does NOT confirm 95% coverage: 0/20 bounds the rate only below 13.9% even for independent runs | 0 of 20 on Split-MNIST, 0 of 20 on Permuted-MNIST (allowed: 3) | same, `rule1.bad_runs` | held-out |
| R3 | Accuracy difference between implemented systems (control uses float inference, so not a pure certification cost) on the same 1-bit inputs and memory | Split-MNIST 0.25 (all tasks) / 0.29 (old); Permuted-MNIST 0.19 / 0.21; Split CIFAR-10 0.95 / 1.05 | same, `cost` | held-out |
| R4 | Wall time per run, variant / control | 8.9 s / 1.1 s (8.4x); 170.5 s / 9.1 s (18.6x); CIFAR 24.7 s / 1.7 s (14.6x) | same, `benchmarks.*.wall` | held-out |
| R5 | Split CIFAR-10 (secondary, decides nothing): margin +4.19 (SE 0.70), 19/20 seeds ahead, 0 bad runs for the variant, 2 for baseline (a) | | same | held-out |
| R6 | Bound code covers: in 196 simulated settings the largest share of runs with any claim-1 floor above the truth was 4.53% (5% allowed) | | `continual/PREREG_R4.md` section 7; `continual/results/round4/logs/17_bound_coverage.txt` | simulation |
| R7 | Round 3 (dev only, a negative result): at 2000 examples of memory the smallest gap test-minus-floor was 7.07 (Split, 200/task) and 11.62 (Permuted, 100/task); under 5 points needed 500/task (3.93, 3.69) at 10,000 examples; declared rule NOT met | | `continual/results/round3/summary_round3.json`, `SUMMARY_ROUND3.md` | dev 0-4 |
| R8 | Round 2 (dev only): arms C and D met the accuracy rule only by reusing audit examples as replay; audit-minus-test accuracy on old tasks 11-14 points vs 1-3 for A and B; voided | C 13.55 / 11.21, D 12.82 / 11.19, A 0.94 / 1.65, B 1.31 / 2.95 (Split / Permuted) | `continual/results/round2/audit_gap/*/*.json`; `MORNING_REPORT.md` sections 1, 3, 5 | dev 0-4 |

Not included: the F4 "impossibility" result. It is not a Lean theorem (see
`docs/PAPER_OUTLINE.md`, limitations), it lives on another branch, and it is off-topic for this
paper.

## Limitations that must appear in the paper

| # | Limitation | Source |
|---|---|---|
| L0 | The 95% guarantee (Proposition 1) needs (A1)-(A4). (A3) fails on Permuted-MNIST (image reuse); (A4) is not established on any benchmark (design chosen with dev floors on the same audit pools). The guarantee is not established for the reported runs. | `PREREG_R4.md` section 10; `continual/arms_round3.py` `audit_order` |
| L1 | Floors certify accuracy on the audit-pool (training-file) distribution, not the test file. A classifier tells pool rows from test rows slightly above chance on MNIST (52.48%, +3.83 SE, raw Split-MNIST). | `PREREG_R4.md` sections 7 and 10; `results/round4/logs/18_audit_vs_test.txt` |
| L2 | No external baseline reproduced. `lid` (arXiv 2512.01899) was reimplemented from the paper text on 2026-12-08 and missed its numbers (largest difference 0.075 / 0.110 vs tolerance 0.05). An official repo now exists (github.com/leoelm/ProvablySafeModelUpdates, checked 2026-12-10) and was not used. Never claim to beat prior art. | `PREREG_R4.md` section 10; `results/round4/lid_reproduction/NOTES.md` |
| L3 | Permuted-MNIST reuses images: an audit image of one task is a training image of every other task under another permutation (30,000 of 30,000 in dev). Disjoint as (task, image) pairs only. | `PREREG_R4.md` section 10 |
| L4 | Audit pools and test sets are the same for dev and held-out seeds; the 20 held-out runs are not independent tests of pool vs test. | `PREREG_R4.md` section 10 |
| L5 | Split CIFAR-10 accuracy is near chance: 24.06% all tasks, 12.38% old tasks (chance 10%). Floors there mean little. | `summary_heldout.json` |
| L6 | The budget is packed replay+audit storage only. Outside it: model weights (478,410 params), optimizer state, the disjointness lookup tables (600,000 / 1,200,000 / 500,000 bytes). Charging the tables puts every audited arm over budget. | `PREREG_R4.md` sections 10, 11 point 3 |
| L7 | Wall time 8.4x to 18.6x the control, between implemented systems: the control is tested with float inference, the audited arms with 12-bit integer inference; no timing breakdown. | `summary_heldout.json`; `results/round4/logs/16_wall_breakdown.txt` |
| L8 | Claim 2 (average bound) dropped after inspecting dev results, before held-out (+2.55 / +2.93 vs 3.00). The variant's design was chosen among five attempts on the dev seeds. | `PREREG_R4.md` sections 1, 6 |
| L9 | Floors refer to the 1-bit system, not to a model on raw inputs. | `PREREG_R4.md` section 10 |
| L10 | Small scale: three benchmarks, one MLP, untuned settings. "Model-agnostic" (in the title) is a property of the method (the certificate needs only predictions on held-out audit examples); it was tested on one model family only. | `PREREG_R4.md` section 10 |
| L11 | The gain is from storage (1-bit rows buy 3-6x the audit examples and more replay), not a new bound; audit and replay effects were not separated. Baseline (a) was not charged for ids (favours it). | `PREREG_R4.md` sections 2, 3 |
| L12 | Commits before 2026-12-08 were rewritten to scrub a local path; older result files cite pre-rewrite hashes. Cite `8a41e3a` and `be03496`, which are after the rewrite. | `continual/results/round2/PROVENANCE_HASH_REWRITE.md` |

## Wording to avoid

- "Guarantees accuracy on new data" or "on the test set" (L1).
- "Outperforms state-of-the-art" or "beats certified CL methods" (L2).
- "Negligible cost" or "cost of certification" for the control differences (L7).
- "Every stored byte is charged" (L6).
- "Validity check" for the exceedance count (R2).
- "F1" for the mean old-task floor (confusable with the F1 score).
- "Works across architectures" or any empirical generality claim from "model-agnostic" (L10).
- "Provably" for anything beyond the Clopper-Pearson plus union-bound statement.
