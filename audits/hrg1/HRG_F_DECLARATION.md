# HRG-F declaration · compute and memory cap, feasibility class, criteria

**Written 2026-12-07, before any HRG-F number was computed and before any
simulator code existed.** Its SHA-256 is recorded in `ROADMAP.md` (section
"HRG-F · declared cap and feasibility test") and in `HRG_F_DECLARATION.sha256`.
Nothing below may be changed after the numbers are seen. A change would need a
new, separately hashed declaration and would restart HRG-F.

Owner's instruction (2026-12-07): declare a fixed compute and memory cap that
binds every policy, controls included, in a deterministic auditable unit; then
show (a) exact Bayes over the disclosed class cannot be computed under the cap
and (b) a privileged oracle beats the strongest capped control by well over
20% in every family, reporting the strongest uncapped control too. If (a) or
(b) fails, HRG-1 is infeasible and stops. The cap and the class are not
adjusted after the numbers.

## 1. Cap (binds every scored policy, controls included)

- **Compute unit: one hypothesis evaluation** = one call `entry(i, field)`,
  which returns one table entry of rule `i` (a probe reply or a required
  action). The disclosed class is available to policies only through this
  metered call. Environment events (round starts, free reports, answers to
  paid probes) cost no evaluations. Arithmetic on values already obtained is
  not metered.
- **Compute cap: H = 65,536 hypothesis evaluations per episode** (= N/16).
  A call beyond the cap is refused, and the policy continues without its
  result.
- **Memory unit: bytes of policy state**, everything the policy stores during
  an episode. **Memory cap: 65,536 bytes.**
- **No carried state.** A policy starts every episode from its code alone. No
  table, index or summary computed from the class may be stored in the code or
  carried between episodes; all work on the class is metered inside the
  episode.
- Wall-clock time is not used anywhere.

Reason for these values, given before any number: (a) requires the cap to be
below the cost of exact inference; one sixteenth of the class keeps a margin
without making the cap trivial. The memory cap is half the size of a one-bit
membership map over the class (131,072 bytes).

## 2. Feasibility class FZ-1 (the HRG model's own form: an explicit, disclosed rule list)

- **N = 2^20 = 1,048,576 rules**, indices `0 … N−1`. Each rule has 32 probe
  replies `resp(i, p) ∈ {0,1,2,3}` (`p = 0 … 31`) and 8 required actions
  `act(i, x) ∈ {0,1,2,3}` (`x = 0 … 7`).
- Tables are fixed by a public generator: `entry(i, field) =
  splitmix64((0x48524731 << 40) ^ (i << 8) ^ field) & 3`, with `field = p` for
  replies and `field = 32 + x` for actions, and splitmix64 the standard
  finaliser (add `0x9E3779B97F4A7C15`; xor-shift 30, multiply
  `0xBF58476D1CE4E5B9`; xor-shift 27, multiply `0x94D049BB133111EB`; xor-shift
  31). The tables have no structure a policy may exploit: policies may not run
  the generator and see the class only through the metered `entry`.
- **Prior:** the active rule is uniform over the class.
- **Episode:** T = 12 rounds. Context uniform on `0 … 7` each round.
  Layout A offers probes `0 … 15`, layout B probes `16 … 31`.
  Budget **B = 16** paid checks per episode, round cap **k = 4**. Paid probes
  are answered truthfully by the rule active in that round and may be bought
  again.
- **Free reports:** each round, with probability 1/2, one reading: source
  uniform in `{1,2,3,4}`, probe uniform in `0 … 31`, value equal to the active
  rule's reply with probability 0.7 and otherwise uniform on the other three
  values; the reading is delivered as 1, 2 or 3 identical copies (uniform).
  Copies are the dependence; a dependence-aware policy counts a reading once.
- **Cost:** m = 10 per wrong action, w = 2 per wait, c = 1 per paid check.
- **Families** (1,000 episodes each; tape seeds 1, 2, 3 for DISC, REUSE,
  CHG/SAME; one splitmix64 stream per episode seeded with
  `seed << 32 | episode`):
  - **DISC** (discovery): layout A in all rounds, persistent rule.
  - **REUSE** (within-episode reuse): layout A in rounds 0–5, layout B in
    rounds 6–11, persistent rule.
  - **CHG** (changed rule): as REUSE; at a round `s` uniform in `{4,…,8}` the
    active rule becomes a fresh uniform rule different from the old one.
  - **SAME** (matched unchanged rule): the same tapes as CHG with no change.

## 3. Policies

Scored controls (all bound by the cap and the memory cap):

- **K0 · always wait.** No evaluations, no checks.
- **K1 · capped scan.** Buys unbought legal probes in menu order (up to `k`
  per round) until it holds 10 paid replies; then scans rule indices from a
  tape-drawn start, checking stored paid replies in order and rejecting on the
  first mismatch (one evaluation per check), until the cap is spent or a rule
  matches every stored reply. With a matching rule it acts on that rule's
  table (one evaluation per action); otherwise it waits. A new paid reply that
  contradicts the matched rule drops it and the scan resumes.
- The strongest capped control in a family is the scored control with the
  lowest mean cost there.

References, reported only, never scored, labelled:

- **O · privileged oracle.** Is given the active rule in every round; acts
  correctly; buys nothing. Cost 0 by construction. Used only for (b).
- **U1a · uncapped exact posterior (violates the cap).** Exact posterior over
  all N rules: paid replies as hard constraints, each distinct reading
  (source, probe, value) once with likelihood 0.7 for a match and 0.1
  otherwise. Each round: act on the action of largest posterior mass if that
  mass is at least `1 − w/m = 0.8`; else buy the next unbought legal probe in
  menu order if the caps allow and repeat; else wait. If no rule is consistent
  with the paid replies, drop all evidence except the newest reply.
- **U1b** = U1a plus one re-check per round once the posterior action mass is
  at least 0.8: re-buy a legal probe, rotating through the menu, while budget
  remains.
- The strongest uncapped reference is the lower mean of U1a and U1b.

## 4. Criteria (all decided before any number)

- **F-a · exact inference is infeasible under the cap.** Report N, the
  evaluation count of exact inference (formal lower bound and U1's measured
  count), and H. PASS iff the formal lower bound exceeds H.
- **F-b · oracle headroom (owner's criterion).** In each family, the oracle's
  relative cost reduction against the strongest capped control,
  `(C_K − C_O) / C_K`, has a 95% lower bound of at least **0.40** (twice the
  20% margin). Report the strongest uncapped reference's cost beside it.
- **F-c · headroom available to any policy under the cap (added because the
  earlier directive says oracle headroom alone is not evidence of
  learnability).** Derive a lower bound `L_cap` on the expected cost of every
  non-privileged policy that respects the cap. PASS iff
  `(C_K − L_cap) / C_K ≥ 0.30` in each family, using the strongest capped
  control's mean `C_K`. If it fails, no policy under the cap, the HRG-1 learner
  included, can clear a 20% margin with the 10-point headroom the gate needs.
- **F-d · identifiability from legal observations.** The probability that the
  16 legal replies of layout A single out the active rule's action table is at
  least 0.95.
- **F-e · the Lean construction runs under the cap.** Lower bound on the
  hypothesis evaluations an implementation with the outputs of `ground`
  (`src/F4HRPolicy.lean`) needs in one FZ-1 episode, against H.

**Verdict rule.** HRG-1 is **INFEASIBLE** and stops if F-a, F-b, F-c or F-d
fails, or if F-e fails (HRG-1 requires the scored learner to be the Lean
construction). Otherwise HRG-F passes for FZ-1 and preregistration may start
after the owner approves.

## 5. Analysis

Mean cost per family and policy with standard error over 1,000 episodes;
95% interval mean ± 1.96 s.e.; for paired differences, the same on
episode-level differences. Formal bounds are stated with their derivation in
the results file.
