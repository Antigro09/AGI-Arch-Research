# Stage S1 preregistration (TEMPLATE, not locked)

Copy to `PREREG_S1.md` only after the dev grid is done. Fill in every blank from dev
results, commit it, then change the status line to `STATUS: LOCKED` in a separate
commit. Held-out runs refuse to start without that line. Nothing below may change
after locking. A miss is reported as a miss.

STATUS: DRAFT

## Fixed before any held-out run

- Code revision (git SHA): ______
- Benchmarks: Split-MNIST class-IL (5×2), Permuted-MNIST (10 tasks), as in `data.py`.
- Held-out seeds: 100–119 (20 seeds). Run once each. No reruns.
- Budget: `epochs` = __ per task (units = epochs × n_train × 3), batch 128, MLP 784-400-400-10.
- Memory budgets M: 200, 500, 2000 examples (785 bytes each); audit data counts against M.
- Frozen DEV hyperparameters: ______ (paste `DEFAULT_CFG`).
- Gate: ε = __, δ = __, bound = __, max_evaluations = __.

## Gates

- **G1-feasibility (must already hold on dev):** `cumulative` passes G1-safety. Dev evidence: ______
- **G1-safety:** across held-out seed×task cells, `cbr` certificate margin ≥ 0 in ≥ 95% of
  cells, and test-set forgetting ≤ ε in ≥ 95% of cells.
- **G1-cost:** mean(`er` ACC − `cbr` ACC) ≤ Δ = __ at each M (Δ from dev), paired by seed.
- **G1-superiority (separate, stretch):** `cbr` (or the S1c learner) ACC > `er` ACC at ≥ 2
  of 3 memory budgets, with 95% bootstrap CI of the paired difference excluding 0.

## Kill rule

If G1-cost fails on held-out, S1a is DEAD_END. One redesign (S1b or S1c) gets a new
preregistration with new held-out seeds (200–219). After 2 locked misses, S1 is
reported as a negative result.
