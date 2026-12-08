# F4 restart note · 2026-12-07 (Claude Code session)

**F4 OPEN. F5 gated. No holdout opened. No threshold, lock or historical result changed.**
Branch `research/f4-cg-public-qualification`, base revision
`b442c41b97921e0f0475ff720de48136da35f8b7`. Everything below is uncommitted
working-tree additions under `audits/f4_history/`; nothing was committed or pushed.

## 1. What was missing at the start

Not present in this checkout, on `origin/research/f4-cg-public-qualification`,
on `origin/research/f4-persistent-support`, or elsewhere on this machine:

- any earlier `F4_RESUME.md`;
- the 1×/2×/4× public compute-sweep sources, outputs and receipts;
- the "rejected cache" candidate;
- the benchmark with nested free disclosures;
- any executed result for the declared J screen.

Nothing from that sweep is recovered or asserted. The two committed designs that
carry the shared four-purchase budget and a 2,000,000-unit operation cap are pilot
I v2 and the declared J law; the diagnostic was rebuilt on both.

## 2. Outcomes of this session (replayed by the verifier, attacked by the falsifier)

| Diagnostic | Law | Result | Decision (predeclared rule) |
|---|---|---|---|
| [K0](causal_public/cycle_k0/RESULTS.md) | Pilot I v2, stationary (persistent/transfer) | Floor for every policy 0.0499 (≥ 0.0488); exact control 0.0823 (≤ 0.0865) at 1×, 0.0766 at 4× | Expected headroom ≤ **0.0377** < 0.05 → retired |
| [K0J](causal_public/cycle_k0j/RESULTS.md) | Declared J law, four cells pooled | Support-genie floor 0.0396; best 1× control 0.3564; 500× tempered reference 0.3325 / 0.3352 | Attainable gap 0.0239 (≤ **0.0285**) → no credible room; not pursued |

K0 is a valid expected-cost lower bound (clean-information relaxation plus a
prophet schedule that carries the eight-unit budget and four-attempt cap across
ticks). K0J's valid bound is too generous to decide anything; its decision is a
credibility judgment that rests on the tempered reference being near the Bayes
optimum.

## 3. Why no candidate was built

CG1 was not met on either law, so CG2–CG5 stayed gated and no mechanism, Lean
target, D1 or D2 work was started. Two facts from the runs explain the pattern
seen in every pilot since A:

1. With the lineage's prices the most a policy can save on probes is 8/160 =
   0.05, exactly the threshold. A strict +0.05 therefore has to come from making
   about one fewer wrong decision in sixteen than the strongest control, from
   the same four purchases.
2. When all arms share the exact posterior (I law), the best legal policy the
   falsifier could find costs 0.0519 in clean mode against a floor of 0.0499,
   and the committed control costs 0.0593 there. Scheduling has about 0.01 left
   to give. When the posterior is expensive (J law), 500× more compute buys
   0.024 pooled.

A matched control that carries the same information and a sound posterior is
within a few hundredths of the best attainable cost; a candidate can only tie it.
Room above +0.05 can exist only where the strongest conventional control cannot
run a near-optimal planner at the matched budget. No committed design has that
property. Two designs that might have it were considered on paper and not
built or measured: dense parity check menus, on which beam search has no
partial-progress signal, would re-tune retired pilot C/D against its own
control, which the handoff forbids; decision-aligned interventions would have
to be compared with published controls built on the same idea (transductive /
V-optimal design, expected value of sample information), and the expectation
that those tie is reasoning, not a result.

## 4. Unresolved gates

| Gate | Status |
|---|---|
| CG1 public headroom | UNMET on I v2 and J; no qualified third design |
| CG2 matched public gain | UNMET; no candidate run this session |
| CG3 method-specific Lean | NOT STARTED (gated) |
| CG4 native D1 and independent replay | NOT STARTED (gated) |
| CG5 frozen D2 superiority, quality, coverage | NOT STARTED (gated) |

Not verified this session: the switch family of the I law (not needed once
persistent/transfer failed); J's mean-field and ridge arms; any law with free
disclosures; any Lean build (no Lean source was touched; the three historical
F4 libraries were not rebuilt).

## 5. Independent checks

- **Verifier: PASS on all three gates.** Fresh reruns of K0 and K0J reproduce
  every receipt byte-for-byte; recorded protocol and source hashes match; an
  independent recomputation from the raw per-seed files reproduces both
  decisions. It could not verify that the protocols preceded execution, because
  the files are uncommitted and carry no commit timestamps.
- **Falsifier: no counterexample to either decision** (not a verification).
  Its scripts and outputs are in `causal_public/falsifier_k0/`. It corrected one
  error in the first K0 note (an illegal four-at-once schedule had been quoted
  as an attainable cost), supplied per-mode bounds that close a gap the
  clean-information bound left in erasure mode, and showed the J reference is
  stable between 500× and 5000× and between zero and truth initialisation.
- **Still weak after both checks:** (a) K0J's decision pools four cells; in
  d=128, σ=0.2 the best 1× method is 0.04–0.05 above the reference (upper limit
  up to 0.067), so room in that one cell is not excluded. Read against the
  locked gate, though, the cell is nearly closed already: if the 500× reference
  itself were entered as the candidate, its benefit there would be 0.0547
  (lower limit 0.0422) over the committed AMP arm and 0.0419 (lower limit
  0.0303) over the falsifier's calibration-selected annealed arm, both short of
  a +0.05 lower limit at n = 400, and a 2× control cuts the gap to 0.0248. A
  win in that cell would need a 1× method that matches the near-optimal
  reference and a true gap above 0.05 against every 1× control; the falsifier's
  figures are its own and were not replayed by the verifier; (b) the I-law switch
  family and adaptive purchasing on the J law were not tested; (c) all limits
  are normal approximations on skewed per-seed values; (d) the I v2 Python
  generator can be inverted from its first public target, which any held-out
  use would have to fix.

## 6. Exact commands

```sh
python3 -B audits/f4_history/causal_public/cycle_k0/episode_bound.py audits/f4_history/causal_public/cycle_k0/run_new 2000 1000 16
```

```sh
clang++ -O2 -std=c++17 -Wall -Wextra -Werror -o /tmp/jlaw audits/f4_history/causal_public/cycle_k0j/jlaw.cpp
```

```sh
python3 -B audits/f4_history/causal_public/cycle_k0j/run_k0j.py /tmp/jlaw audits/f4_history/causal_public/cycle_k0j/run_new 16
```

Outputs: `causal_public/cycle_k0/run1/` and `causal_public/cycle_k0j/run1/`, with
SHA-256 lists in `run1.sha256` beside each. Both scripts refuse an existing
output directory. Python 3.9 standard library and Apple clang only; no network,
no paid service.

## 7. Next command

There is no next run to launch until a design is chosen. The next step is a
decision, not a command: either supply the missing sweep archive, or name the
direction for a third benchmark. Any new design must first pass the same test
used here before a candidate is written:

```sh
# 1. strongest conventional controls at 1×, 2×, 4× on fresh public seeds
# 2. a valid floor, or a converged reference at ≥100× compute
# 3. proceed only if (best 1× control − floor/reference) has a lower limit above 0.05 in every family
```
