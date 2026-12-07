# Development comparison of temporal evidence

Before running the comparison, fix the following methods, data and scoring. Use only the original, now-released fixed-path primary D2 opportunities. Keep 8 price units per episode and two contact attempts per opportunity. Restore fresh memory and budget at each episode boundary. All arms receive the same sensor observations, timestamps, public position, previous executed route, rule card and legal menu. For this fixed route the previous executed route is the shared benchmark action. Each method sees only its own purchased contact replies. Online policies cannot read a truth bit, unpurchased wire, family-specific sensor condition, layout ID or future tick.

Fit the timestamp-aligned observation likelihood and refill rate using the original public calibration indices 0–11 for each family and the frozen encoder. Only this training stage may read supervised calibration states. Compare earlier exposure slots against the public expected symbol at the reported timestamp. Ignore a pre-episode exposure if its public generating frame is absent. Fit the joint residual distribution for all available slot subsets and current/delayed packet age, pooling families, with one total pseudo-observation per residual table. Fit each family’s moved-then-credential-uncertain refill rate using one pseudocount on each outcome. Keep the historical benchmark’s joint calibration, attempt limit, contact availability and pricing.

Evaluate the following on the released development traces:

- `aligned_static` uses only the current state, age-aware marginalization and the frozen empirical prior.
- `motion_joint` propagates hypotheses using the movement outcome, station revisits and purchased replies with the original joint sensor likelihood.
- `history_aligned` adds timestamp alignment to the same ordinary, unconstrained joint planner.
- `history_no_paid_memory` evaluates the same temporal inference while forgetting contact replies between opportunities.
- `history_support_only` uses the original joint posterior with the smaller history-conditioned support and checks the submitted tree natively.
- `history_certified` uses the aligned temporal posterior and the same history-conditioned native gate.

For the certified arms, filter the preceding compatible worlds by their own previously purchased delivered replies. A stationary or blocked transition preserves both lock bits and the credential. On movement, a true credential persists unless consumed by the first physical strike in compound rooms. Other credential outcomes are unrestricted. Each previous world must permit the observed movement given the public action and rule. Intersect the resulting one-step image with current fault-compatible worlds. Bayesian ranking may also use stationary lock pairs upon revisits. Use only the one-step logical support to certify decisions. A contradictory support falls back to the original full-packet minimax policy. Recompute the legal worst-case offer at each actual balance on the supported rows, then run the frozen native gate.

Score actions and real purchases after commitment. Reproduce the historical native and five matched baselines from the original receipts. Report normalized priced loss, suboptimal-action rate, route coverage, confidence intervals clustered by layout, charged attempts, native acceptance and true-world inclusions. Results are development evidence. The release history and the open F4 status stand independently of these comparisons.

