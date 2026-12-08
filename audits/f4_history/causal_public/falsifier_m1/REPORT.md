<!-- Verbatim final report of the `falsifier` project agent (agent id afb2f9fcaa54337d4), 2026-12-07.
     Saved by the orchestrator from the session transcript. The text below is unedited except
     that 2 absolute repository-root prefixes were removed, leaving repo-relative paths.
     Session-scratch paths (/private/tmp/...) are temporary and may no longer exist. -->

**Claim A: NO COUNTEREXAMPLE FOUND. Claim B: NO COUNTEREXAMPLE FOUND for the 80 listed environments; the general sentence in `cycle_n0/RESULTS.md` is FALSIFIED** by environments one factor away. None of this is a verification. No existing file was edited; everything is under `audits/f4_history/causal_public/falsifier_m1/`.

## Claim A (M1 bound)

What I ran, and what came back:

- **Independent brute force** (`bf_enum.cpp`, own code: explicit posteriors, packet contents enumerated flip by flip, hazards from Bayes, state keyed by observation multisets). Layout 4, reveal at tick 2: 6.360037000000000; tick 3: 10.139925014122687. Both match the solver, with all 256 worlds and all eight bits checkable.
- **Other reveal ticks and schedules.** Ticks 1–8 on layout 4 agree to 1.4e-14 in both the legal and readable-contradiction views (0.2457738 reproduced). Ten schedules with 2, 3 and 4 touched blocks agree to 5.3e-15 over 34 comparisons (ticks 1–3, tick 4 for ≤3 blocks).
- **Sufficient statistic and omitted actions.** Multiset keys and net-count keys give the same value; allowing checks of untouched bits never lowers it. Changing budget to 3, per-tick limit to 1, or erasure to 0 moves the tick-4 value by 0.02–1.06 raw, so the agreement is not vacuous.
- **Law fidelity** (`law_tab.cpp`, original `generate()` on 12,000,000 tapes). Hazards 0.52503 / 0.23680 / 0.31031, usable views 0.48180 / 0.17383, contradiction 0.12002, duplicate 0.35000, conflict 0.25002, erasure 0.15001, reliability 0.84998. Zero malformed, mis-ordered or mistimed packets. Copy, contradiction, delay, duplicate, conflict and next-arrival show no dependence on the world beyond the marginal offset below.
- **Truncation.** The bound rises monotonically with the cap on layout 4 (caps 1–8), on layout 42 (3–8) and on two four-block schedules (2–6). Cap 6 costs 4.5e-7 on two blocks and 1.4e-5 on three.
- **Receipts.** All 261 hashes pass. The two schedules below their bound are at −0.32 and −0.25 standard errors. Seed ranges do not overlap each other or the original seeds; batch-means variance ratios on the 200,000 episodes are 0.92–1.10.
- **Direct attempt to beat the bound** (`cap_sweep.py`). The 1× control reproduces all 128 roster means exactly. The 4× control, also in the class, never falls significantly below L: smallest z is −0.45 at 20,000 tapes, and all twelve lowest-margin schedules sit above L at 200,000 tapes.

| Family | L | 4× control − L | Paired 1× − 4× | Largest 4× schedule gap |
|---|---:|---:|---:|---:|
| Persistent | 0.2708 | 0.0039 | 0.0136 | 0.0108 |
| Transfer | 0.3050 | 0.0038 | 0.0040 | 0.0124 |

So the bound is nearly attained by an existing arm. The two schedules above 0.05 are cap effects: layout 42 drops from 0.0653 to 0.0105 and layout 54 from 0.0513 to 0.0061 at 4×.

Weakened, and by how much:

- **Family standard errors** are conditional on the 64 public schedules. Treating schedules as a sample gives upper limits of 0.0211 (persistent) and 0.0094 (transfer) instead of 0.0180 and 0.0082.
- **Readable contradictory packets** were only shown for the small case (−0.0011). On three-block schedules the drop is 0.0008–0.0022. On four blocks I could only run cap 4 (−0.0045 to −0.0065); the two- and three-block drops shrink toward about −0.001 as the cap rises, which is what I expect at four blocks. Conclusion unchanged.
- **Hidden assumption:** the class has no within-episode feedback on realised loss. That matches `run()`, but the bound is invalid for any policy that sees losses.
- **World prior under consecutive seeds** near the original seed range: P(11) = 0.35967 against 0.36 (z = −4.7 on 48,000,000 draws). The fresh-seed range shows nothing at the first four outputs. Effect on the control mean is far below the margin.

On the decision: "each primary family against each matched control" is the handoff's own wording, so excluding switch leaves no route. A larger cap shrinks the gap; only a weaker control widens it, and the gate requires the strongest.

## Claim B (N0 map)

The 80 numbers hold up:

- A parameterised copy of `n0_map.cpp` regenerates all 80 rows exactly.
- `bf_enum.cpp` reproduces optimum, never, myopic2 and set_rule on 48 of the 80 (all 40 no-passive, 8 passive) to 5e-13. The 0.25-threshold variant matches on the five environments I ran it on.

The generalisation does not. "In stationary check-and-act environments of this size, with a shared four-attempt budget, the best attainable cost is already reached to within 0.015" fails here, both computed by the copy and by `bf_enum.cpp` (agreement 5e-13):

| Change from the grid | Environment | Optimum | Never | Myopic2 | Set rule | Headroom |
|---|---|---:|---:|---:|---:|---:|
| Schedule only | `a&d`, `b^c^d` alternating; price 1, rel .95, uniform, no passive | 0.197276 | 0.375000 | 0.264967 | 0.252747 | **0.0555** |
| Schedule only | same, price 2 | 0.241005 | 0.375000 | 0.295242 | 0.299397 | **0.0542** |
| Horizon 8 → 4 only | N0's `eight_distinct` cut to four decisions; price 2, rel .95, uniform, passive on | 0.425101 | 0.499864 | 0.496066 | 0.496768 | **0.0710** |
| Horizon 8 → 4 only | same, no passive | 0.431576 | 0.500000 | 0.500000 | 0.503797 | **0.0684** |

Reproduction: `python3 -B -I n0_counterexamples.py N0_PROBE_T8 N0_PROBE_T4 BF_ENUM NEW.json`; build lines are in `reproduce.sh`. Row three directly: `bf_enum sched=5:0,10:0,7:0,15:0 R=4 passive=1 price=2.0 rel=0.95 prior=.25,.25,.25,.25 bits=relevant cancel=1 policy=opt|never|myopic|set`.

Further weakenings:

- **The five schedules are favourable picks.** Over all 4,369 one-, two- and three-target cycles from the M vocabulary at in-grid settings (no passive), 1,211 exceed 0.0151 and 3 exceed 0.05. With the passive stream on, the top ones fall to 0.042–0.046.
- **Inside the grid's own hull**, reliability .90 gives 0.0295 on `eight_distinct`.
- **"Best of four" is chosen per environment after the fact.** A single fixed rule is worse: set rule 0.0415, myopic2 0.2427 within the 80.
- **"Idealised rules are only slightly better than capped ones" is not slight.** On M the capped control loses 0.0136 (persistent family mean) and up to 0.055 on one schedule to its own 4× version.
- **Directions that did not break it:** budgets 2, 6 and 8 (at most 0.049), horizons 12 and 16 on N0's schedules (at most 0.007), price, reliability or erasure moved on N0's five schedules (at most 0.046), and three-block M schedules without passive (at most 0.0053).

In every exceedance the exact no-passive plan closes the gap (certainty-equivalent gap at most 0.0025). Under N0's own rule these are "shortlisted, not room", so the decision not to write a candidate stands. What does not stand is the claim that simple textbook rules are always near the optimum.

## Residual risks, ranked

1. N0 measures room against uncapped idealised rules, not a matched capped control. Whether an exact planner fits the cap decides everything, and that was not measured.
2. Switch family is unsolved in both claims; the M1 decision rests entirely on "every family".
3. Four-block full-horizon solves (104 of 128 schedules) are not independently replicated past reveal tick 3. An error there making L too high would have shown in the 4× control; too low only overstates room.
4. The no-loss-feedback assumption, and the four-block size of the readable-contradiction effect (extrapolated).
5. Generator deviation from the declared law at the 3e-4 level.

## Not tested

- Switch family; any Lean build.
- Four-block solves at cap 6 or 8 (36 GB); the full roster; the 200,000-tape small-case control beyond its first 20,000 tapes.
- The certainty-equivalent values, and 32 passive environments of the 80 other than by same-code regeneration.
- N0 rules on three or more blocks with the passive stream; stronger passive streams; undisclosed rule classes.
- `reproduce.sh` is a transcription of the commands I ran, not itself executed end to end.
- Binaries are in `/private/tmp/claude-501/s/117530240757/scratchpad/bin/` and may be cleared.

## Files

All in `audits/f4_history/causal_public/falsifier_m1/`:

- **Programs:** `bf_enum.cpp`, `law_tab.cpp`, `seed_bias.cpp`, `build_n0_probe.py` → `n0_probe.cpp`, `m1_bound_universal_variant.cpp`, `reproduce.sh`
- **Claim A drivers and receipts:** `bf_p4_reveals.py` → `bf_p4_reveals_run1/reveals.json`; `bf_vs_solver.py` → `bf_vs_solver_run1/comparison.json`; `cap_sweep.py` → `cap_sweep_n20000/cap_sweep.json`, `cap_sweep_n200000_lowest/cap_sweep.json`; `receipts_check.py` → `receipts_check.txt`; `batch_means.py` → `batch_means.txt`; `law_tab*.json`; `seed_bias_*.json`; `trunc_runs/`, `variant_runs/`, `solver_runs/`
- **Claim B drivers and receipts:** `n0_rule_check.py` → `n0_rule_check.json`; `n0_rule_check_all.py` → `n0_rule_check_all.json`; `n0_counterexamples.py` → `n0_counterexamples.json`; `three_block_rules.py` → `three_block_rules.json`; `n0_envs.py`, `n0_mclass_envs.py`, `n0_probe_summarize.py` → `n0_probe_summary.json`; raw scans in `n0_probe_runs/`
