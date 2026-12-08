# Restart note · 2026-12-08 · HRG-1 CLOSED as infeasible (owner decision); grounding objective OPEN; F5 gated

(Previous title: F4 restart note · 2026-12-07 · M1 bound, N0 environment map, N1 capped planner, N2 planner portfolio)

**Original F4 evaluation: CLOSED as a recorded failure by owner decision (2026-12-07). Grounding objective OPEN. Successor track HRG-1 OPEN, no gate passed. F5 gated, not started. Holdout sealed. No threshold, lock or historical result changed.** Sections 1 to 9 were written while F4 was still open; where they say "F4 OPEN" read "grounding objective OPEN".
Branch `research/f4-cg-public-qualification`, base revision
`b442c41b97921e0f0475ff720de48136da35f8b7`. Everything from this and the
previous cycle is uncommitted working-tree additions; nothing was committed or pushed.

The previous note (K0/K0J cycle) is preserved byte-for-byte as
[snapshots/F4_RESUME_K0_K0J.md](snapshots/F4_RESUME_K0_K0J.md)
(SHA-256 `fd956a4bbcdc1b9504c2fdf95cd62386d8ba8562b2da668d951b7f33d8c2e4a4`).
Its K0/K0J results stand. Its statement that the sweep archive was missing was
true then; the archive has since been supplied. The note as it stood after N1
and before N2 is [snapshots/F4_RESUME_N1.md](snapshots/F4_RESUME_N1.md)
(SHA-256 `f887b31164e7845c124c52e8bcf7300bd90553d2ae89a4a6beffc1d59b6580a3`).

**Where things stand in one paragraph.** The original M benchmark has no room
(tightened bound within 0.018 and 0.008 of its control). A different class of
check-and-act environments was then mapped (N0) and two rounds of capped
planners were run on it (N1, N2). Each round closed what had been put forward
and each adversarial review found new failures of 0.06 to 0.08 against the
planners of the day. None is qualified room: an exact planner without a work
cap is at the optimum everywhere, and the newest failures disappear with 3% to
25% more allowance. No candidate, Lean, D1 or D2 work exists. Section 7 has
the recommendation and the decision that is the owner's.

## −1. HRG-F · feasibility first · RESULT: INFEASIBLE (2026-12-08)

**Owner's instruction (2026-12-07, latest):** pause all HRG-1 proof work,
including leaf reviews and verifier runs, and do HRG-F first: declare a fixed
compute and memory cap in a deterministic unit before any data; show
(a) exact Bayes over the disclosed class is infeasible under the cap and
(b) a privileged oracle beats the strongest capped control by well over 20% in
every family, reporting the strongest uncapped control; if either fails,
record HRG-1 infeasible and stop; do not adjust the cap or class after the
numbers. Also: name what is trained; compare with prior art; declare the
budgeted re-check now; call reuse "within-episode reuse". **Do not resume the
proof leaves until the owner approves.**

**Done.**
- Declaration `audits/hrg1/HRG_F_DECLARATION.md` (SHA-256 `e85dbef9d4c276d24b398865b910486ae051f6c7e15743b638f06f9f0a2f4386`, hashed 2026-12-08T03:45:41Z before the simulator existed): cap 65,536 hypothesis evaluations and 65,536 bytes per episode; class FZ-1 with N = 2^20 rules; families DISC, REUSE, CHG, SAME; controls K0, K1; references O, U1a, U1b; criteria F-a to F-e.
- Result `audits/hrg1/HRG_F_RESULTS.md`: F-a PASS, F-b PASS (vacuous: oracle 0 vs always-wait 24), **F-c FAIL** (any policy within the cap costs ≥ 22.5, at most 6.25% below always-wait), F-d PASS, **F-e FAIL** (`ground` needs ≥ N = 1,048,576 evaluations by its second decision). **HRG-1 OPEN with blocker "infeasible under the declared cap"; it stops here.**
- `audits/hrg1/LEARNER_AND_PRIOR_ART.md`: nothing is trained; the construction adds no new learning-theoretic bound (KWIK enumeration, version spaces, two-point lower bounds).
- ROADMAP sections "HRG-F · declared cap", "HRG-1 · declared amendment: budgeted re-check" (statements RC1 to RC5, not proved), "HRG-F result".
- Renames: "transfer" → "within-episode reuse", "learns" → "infers" in the HRG-1 text and checkpoint 1.

**Not done / unverified.** No independent replay of HRG-F. The F-c bound is on paper, not in Lean. The lost runs (five leaf falsifiers, the statement review, the H1 verifier) were not restarted. Nothing committed.

**Reproduce.**
```sh
cd audits/hrg1 && shasum -a 256 -c receipts.sha256
clang++ -O2 -std=c++17 -Wall -Wextra -o /tmp/fz1_sim fz1_sim.cpp && /tmp/fz1_sim | diff - fz1_results.tsv
```

**Owner decision (2026-12-08): verdict accepted, HRG-1 CLOSED as infeasible** (ROADMAP section "HRG-1 · CLOSED as infeasible"). Lean blueprint kept unproved (6 proposer proofs, 12 placeholders, no verifier receipt). The grounding objective stays OPEN and F5 gated.

**Next command:** none. Any new grounding work needs a new target and a new hashed declaration from the owner.

## 0. HRG-1 · Lean-first hidden-rule grounding · IN PROGRESS (added 2026-12-07, after N2)

**Latest direction of the owner (2026-12-07, supersedes the two below it).**
(1) Close the original F4 evaluation as a recorded failure, preserving its
+0.05 gate, protocols, artifacts and results; the grounding objective stays
OPEN; F5 gated; the successor gets its own name and track. Done: `ROADMAP.md`,
sections "F4 original evaluation · CLOSED" and "HRG-1 · Hidden-Rule
Grounding". (2) Lean first: target theorem and DAG before any scored
experiment; proposer → falsifier → verifier; counterexamples preserved and the
construction revised when needed; root with no `sorry`/`admit`/custom axiom
and its axiom trace reported. (3) Preregister the successor before generating
or scoring evaluation data (paired held-out families for discovery, transfer,
changed-rule, matched unchanged-rule; noisy and duplicated views; cost
formula, metering, caps, baselines, seeds, splits, sample size, analysis; a
labelled privileged oracle for feasibility only; predeclared headroom;
identifiability; reject an infeasible benchmark rather than weaken the gate).
(4) Margin: 20% relative reduction in expected episode cost, justified before
scoring, with a preregistered minimum baseline cost; paired episode-level
inference; simultaneous 95% lower bounds; quality and coverage above −0.01.
(5) Executable learner corresponding to the Lean construction; public
development with ablations of rule reuse and rule revision; D1 with
independent replay, freeze, then fresh D2. No more sweeps of the old
benchmark. No F5. HRG-1 is PASS only if the same method passes Lean, D1 and
the preregistered D2 gate.

**First checkpoint:** [../hrg1/CHECKPOINT_1.md](../hrg1/CHECKPOINT_1.md)
(exact Lean target, proof obligations, learner interface, known gaps).
HRG-1 artifacts other than the Lean receipts go under `audits/hrg1/`.

**Open design item.** `ground` never re-buys a probe once one candidate is
left, so it does not detect a rule change that only a paid probe would
reveal. The goal requires detection. A budgeted re-check and its bound are to
be declared as an amendment in `ROADMAP.md` before their proof work.

The note as it stood at the end of N2 is
[snapshots/F4_RESUME_N2.md](snapshots/F4_RESUME_N2.md)
(SHA-256 `b7f2da7bf20942cc6e602d0500b2f817876ca06a86639880f4f578d767273130`).
Sections 1 to 9 below are that note, unchanged.

**Owner's direction (2026-12-07).** First "Try undisclosed rules", then,
replacing it: Lean first. State the hidden-rule hypothesis as a constructive
existence theorem with a cost bound against a non-oracular comparator, a
nontrivial instance and a proved limitation; run proposer → falsifier →
verifier on the leaves; only after the root builds with no placeholder and no
custom axiom, test that exact method on public data against strong matched
planners; iterate and re-prove on failure. No sweeps before the root is proved.
Mathlib may be installed if needed; it has not been needed and is not installed.

**What exists.** A blueprint by the `blueprint-architect` agent: new modules
only, core Lean 4.34.0, configuration `lakefile.f4hidden.toml`, build directory
`.lake/f4hidden`. Definitions `src/F4HRModel.lean`, `src/F4HRPolicy.lean`,
`src/F4HRSpec.lean`, `src/F4HRInstance.lean`; frozen statements
`src/F4HRStatements.lean`; one proof module per leaf (`src/F4HR<Leaf>.lean`);
root `src/F4HiddenRule.lean`
(`F4HiddenRule.hidden_rule_grounding : F4HiddenRule.HiddenRuleTarget`). The
proof DAG, the model, the assumptions of every leaf and what the target does
not say are in `ROADMAP.md`, section "F4 hidden-rule grounding · blueprint".
No earlier file, Lake configuration or lock was changed.

**Receipts** (all under `audits/f4_history/hidden_rule/`):
`BLUEPRINT_REPORT.md` (the architect's report, verbatim), `frozen.sha256`
(the six frozen source files and the root), `skeleton_leaves.sha256` (the 18
placeholder leaf modules as delivered), `falsifier_statements/` (adversarial
review of the statements, when it returns), `leaves/<node>/proposer.md`,
`falsifier.md`, `verifier.md` per leaf.

**State when this section was last edited.** See the status table at the end
of this section; the ROADMAP table is updated only after a verifier receipt.
Nothing is proved until the root gate passes. **F4 OPEN; F5 gated; holdout
sealed; CG1 to CG5 unchanged.** A Lean proof of this target is a statement
about the model in `F4HRModel`; it is not a superiority, quality or coverage
result.

**Commands.**

```sh
# frozen files unchanged
shasum -a 256 -c audits/f4_history/hidden_rule/frozen.sha256
# blueprint build (placeholders allowed; not a receipt)
lake -f lakefile.f4hidden.toml build
# completion gate for the root
lake -f lakefile.f4hidden.toml --wfail build
grep -rnE '\b(sorry|admit)\b' src/F4HR*.lean src/F4HiddenRule.lean
printf 'import F4HiddenRule\n#print axioms F4HiddenRule.hidden_rule_grounding\n' \
  | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
# one leaf from source, without touching the shared build directory
(cat src/F4HRDistinct.lean; echo '#print axioms F4HiddenRule.distinct_spec') \
  | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
```

**Leaf status (orchestrator's working record; not a verifier receipt).**

| Node | Module | Proposer | Falsifier | Verifier |
|---|---|---|---|---|
| H1 | F4HRDistinct | PROVED (strategy A) | running | — |
| H2 | F4HRSelect | running | — | — |
| L1 | F4HRRunner | running | — | — |
| L5 | F4HRIndist | running | — | — |
| L7 | F4HRLocal | running | — | — |
| L10 | F4HRInstanceProof | running | — | — |
| L9, L6, L11a, L11c, H4, L2, L3, L4, L6b, L7b, L8, L11b | — | not started | — | — |
| Statements (all) | F4HRStatements | — | running | — |

**Next command if this session ends here.** Re-run the frozen-file check and
the blueprint build above, read `leaves/*/proposer.md` for what was proved,
and continue the pipeline in dependency order: H1, H2, L1, L5, L7, L10; then
L9, L6, L11a, L11c; then H4; then L2, L3, L4, L6b, L7b, L8; then L11b; then
the root gate. Do not start the public test before the root gate passes.

## 1. Inputs now available

The original M checkpoint and archive are local and excluded from Git
(`.git/info/exclude`):

- `.local-f4-m/F4_RESUME.md` — SHA-256 `76d1887381d39974cd5ac7687938ffc5e648919487cd1dd392255550f53153a4`
- `.local-f4-m/F4_SEARCH_M_public_diagnostics.zip` — SHA-256 `c2cfaea84616840460b43d0601b9fe1b204e0c6951b28bae1a7dfbb4a939b1ce`
- extracted unmodified to `.local-f4-m/extracted/f4_search_diagnostic/` (182 files)

The archive holds the rejected L cache checkpoint, the 1×/2×/4× posterior
sweep, and two exact but loose bounds (first-tick; previous-world oracle).
None of that was rerun or reconstructed. The only reuse of archived runs is as
cross-checks: the control compiled here was replayed on the 128 stationary
saved tapes solely to confirm it reproduces the archived 1× decisions (it does,
exactly); those replays are not new results.

## 2. Outcomes of this cycle

| Diagnostic | What was measured | Result | Decision (predeclared rule) |
|---|---|---|---|
| [M1 small case](causal_public/cycle_m1/RESULTS.md) | Persistent layout 4: exact bound with shared budget, legal timing, no free reveal; control expectation from 200,000 fresh tapes | Bound 0.2469; control 0.2808 (upper limit 0.2820) | `U − L` = **0.0351** ≤ 0.05: no room on this schedule |
| [M1 families](causal_public/cycle_m1/RESULTS.md) | All 64 persistent and 64 transfer public schedules; 20,000 fresh tapes each | Persistent: bound 0.2708, control 0.2884. Transfer: bound 0.3050, control 0.3128 | `U − L` = **0.0180** and **0.0082**: M retired as a superiority design |
| [N0 map](causal_public/cycle_n0/RESULTS.md) | 80 different check-and-act environments, exact optimum against four standard acquisition rules | Largest gap between the best rule and the optimum **0.0151** | Rule met on these 80; no candidate written. The wider claim was **falsified** (below) |
| [N1 capped planner](causal_public/cycle_n1/RESULTS.md) | The 1,526 environments where the falsifier found all four simple rules more than 0.05 above the optimum; a textbook depth-limited exact planner under the archived work meter | At the archived allowance within 0.05 of the optimum in 1,495 as declared, 1,525 with a post-hoc tie-break; at twice the allowance within 0.0115 in all | By the declared rule 31 stay shortlisted at 1x (30 are one exact tie, removed by the post-hoc tie-break; 1 is an eight-target schedule with ceiling 0.0529); none at 2x; no candidate written. **Holds for the list only:** the falsifier found environments off the list where this planner is 0.2250 above the optimum at 1x and 2x |

| [N2 planner portfolio](causal_public/cycle_n2/RESULTS.md) | 157,660 environments at the archived allowance: the N1 list, the N1 falsifier's counterexamples and the whole of its seven search families; four standard planners (the two from N1 and two open-loop feedback planners) | Smallest gap over the four planners above 0.05 in 28 (largest 0.0552); best single planner's mean gap at most 0.0074 in every set. With every charge 25% dearer, 2,043 above 0.05 | By the declared rule 28 stay shortlisted at 1x; no candidate written. **Holds for the ten sets only:** the falsifier then found a rule-defined family of 181,440 environments (price 4.5) where the best planner is 0.0624 above the optimum on average, and single environments at 0.0681 (price 3) and 0.0814 (price 6). The family closes with 25% more allowance |

Sparser reveals on the small case: revealing the world at tick 1, 2, …, 7,
never gives bounds 0.0595, 0.0795, 0.1267, 0.1672, 0.1821, 0.2052, 0.2338,
0.2469. The first value is the archived M first-tick bound, reproduced exactly.

## 3. What this means for F4

Four laws have now been measured against their matched controls: pilot I v2
(ceiling 0.038), the declared J law (0.029 pooled), M persistent (0.018) and M
transfer (0.008). In none is +0.05 available. N0 then asked whether a
different environment of the same kind could have room. In its 80 hand-picked
environments the better of two textbook value-of-information rules is always
within 0.0151 of the best cost any policy can reach.

That did not generalise. The falsifier found nearby environments (a different
two-target schedule; the same targets with four decisions instead of eight)
where all four simple rules are 0.054 to 0.071 above the optimum. In each, the
exact plan computed without passive evidence is within 0.0025 of the optimum.
So the picture is: simple rules can miss by more than 0.05, but a standard
exact planner does not. Under the N0 protocol those environments are
"shortlisted, not room".

A +0.05 win requires the strongest matched control to make about one more
wrong decision in twenty than the best possible policy. Whether that can
happen in a shortlisted environment depends on one thing nobody had measured
at the time of the review: whether the exact planner fits the matched work and
memory allowance. Section 8 records that measurement (N1) and what the second
adversarial review did to it.

Where N1 left the priced-check class: an exact planner without a work cap
is at the optimum everywhere measured. Under the archived cap the one planner
tried is near the optimum on almost all of the 1,526 listed environments and
fails badly on schedules with many distinct targets, where its full solve does
not fit. On those schedules the best simple rule is still within 0.054 to
0.060 of the optimum, and 0.060 is one wrong-order loss that a natural
tie-break may remove (not measured). So the largest gap any measured control
leaves is about 0.06, on schedules found by adversarial search, against a
requirement of a lower limit above 0.05 in every family. That is not
qualified room. It is also not a proof that there is none.

N2 then ran four standard planners at the archived allowance on everything
put forward so far. They close N1's 31 open environments and all seven of the
N1 falsifier's counterexamples, and over each declared set the best planner is
within 0.0074 of the optimum on average. The adversarial review of N2 then
searched against those four planners and found the same kind of failure
again: schedules of conjunctions that share one bit, where the best policy
buys that bit and stops if it reads 0. On a family written down from a rule
(after the search, at price 4.5) the best planner is 0.0624 above the optimum
on average.

That is a measured gap above 0.05 at the matched allowance, so the class is
not closed. It is still not room I would build on:

- The gap is planner depth under one price list. Two of the four new
  counterexamples close with 3.1% more allowance and the whole family with
  25% more; with dearer charges thousands more environments open.
- A candidate that won there would be a planner that plans deeper for the
  same work, and that belongs in the controls.
- No cheap adaptive planner has been tried. The falsifier expects one to
  close the family at the archived allowance; that is its inference, untested.

No candidate mechanism, blueprint, Lean target, D1 or D2 work was started,
because the handoff gates them on headroom and none was qualified.

## 4. Unresolved gates

| Gate | Status |
|---|---|
| CG1 public headroom | UNMET on I v2, J, M and the 80 N0 environments. In the priced-check class: against four standard planners at the archived allowance, 28 of 157,660 declared environments stay shortlisted (largest 0.0552), and one post-hoc family found by the falsifier has the best planner 0.0624 above the optimum on average at price 4.5 (none found at price 3 or below; closes with 25% more allowance). No persistent, transfer or switch family, no dependent, conflicting, missing or stale observations, no adaptive capped planner; no qualified design |
| CG2 matched public gain | UNMET; no candidate exists |
| CG3 method-specific Lean | NOT STARTED (gated) |
| CG4 native D1 and independent replay | NOT STARTED (gated) |
| CG5 frozen D2 superiority, quality, coverage | NOT STARTED (gated) |

Not covered by any measurement so far: the M switch family (not needed for
the M decision, since every family must pass); environments with unannounced
switches; more than two relevant blocks outside the M law; horizons other than
eight in the M law; budgets other than four attempts; environments whose rule class is not
disclosed to the arms; any cheap adaptive capped planner (exact depth 3 with
low-stake targets pruned, a one-step look-ahead over the open-loop planner,
tables kept across ticks, a metered set rule). No Lean source was touched and
no Lean build was run.

## 5. Independent checks

Both project agents were run on this cycle. Their reports are saved verbatim:
[verifier](causal_public/verifier_m1/REPORT.md),
[falsifier](causal_public/falsifier_m1/REPORT.md).

**Verifier: replay PASS for M1 and N0.** Fresh-directory reruns reproduced the
small case, the 128-schedule roster (`family_summary.json` byte-identical) and
the N0 map (`map.json` byte-identical). Its own arithmetic agrees to 2.2e-13
and a solver it wrote from the protocol text reproduces the eight reveal-tick
bounds to 1.2e-16. Archive extraction 182 of 182; K0 and K0J manifests intact;
the roadmap change was a pure append. It reported two things against me, both
since recorded in the result notes: two N0 sentences the data did not support,
and three departures from the declared order of work (N0 started nine minutes
before the M1 family summary was written; transfer run although conditional;
a 2,000-tape smoke run before the declared case). Its one FAIL, the hash of
this file, is because this note was rewritten while it ran; the old note is the
snapshot named at the top.

**Falsifier: no counterexample to the M1 bound; the N0 generalisation
FALSIFIED.** For M1 it built an independent brute-force enumerator that agrees
with the solver to 1e-14 on two-, three- and four-block schedules, checked the
generator against the declared law on twelve million tapes, and tried to beat
the bound with the control at four times the allowance (it sits 0.004 above
the bound in both families and never significantly below). Treating the 64
schedules as a sample moves `U - L` to 0.0211 and 0.0094. The two persistent
schedules with gaps above 0.05 are effects of the control's work cap, not room.
For N0 it reproduced the 80 numbers and then broke the general claim, as in
section 3.

**Not verified by anyone:** the M switch family; that either protocol preceded
its runs (files are uncommitted); four-block full-horizon solves beyond reveal
tick 3 (too large to brute-force); 32 of the 80 N0 optima with passive evidence
other than by the same code; the bound for a policy that is shown its losses.
**No Lean build was run** and no Lean source exists for this cycle, because no
candidate exists.

## 6. Exact commands

Archive extraction (once):

```sh
unzip -q .local-f4-m/F4_SEARCH_M_public_diagnostics.zip -d .local-f4-m/extracted
```

M1 (the roster peaks near 36 GB and takes about 25 minutes on 16 threads):

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -I .local-f4-m/extracted/f4_search_diagnostic -o /tmp/m1_bound audits/f4_history/causal_public/cycle_m1/m1_bound.cpp
```

```sh
/tmp/m1_bound 0 4 8 200000 16 1 1 audits/f4_history/causal_public/cycle_m1/case_new
```

```sh
python3 -B -I audits/f4_history/causal_public/cycle_m1/run_roster.py /tmp/m1_bound .local-f4-m/extracted/f4_search_diagnostic audits/f4_history/causal_public/cycle_m1/roster_new 16
```

N0:

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o /tmp/n0_map audits/f4_history/causal_public/cycle_n0/n0_map.cpp
```

```sh
/tmp/n0_map 6 audits/f4_history/causal_public/cycle_n0/run_new_map.json
```

N1 (seconds per run; thread count 8 fixes the simulation seeds):

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o /tmp/n1_capped audits/f4_history/causal_public/cycle_n1/n1_capped.cpp
```

```sh
/tmp/n1_capped declared audits/f4_history/causal_public/cycle_n1/run_new_declared.json 8
```

```sh
/tmp/n1_capped list audits/f4_history/causal_public/cycle_n1/run_new_list.json 8 audits/f4_history/causal_public/cycle_n1/shortlist.tsv
```

```sh
/tmp/n1_capped list_tiebreak audits/f4_history/causal_public/cycle_n1/run_new_list_tiebreak.json 8 audits/f4_history/causal_public/cycle_n1/shortlist.tsv
```

N2 (seconds per run on 16 threads; every output path must be new):

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o /tmp/n2_portfolio audits/f4_history/causal_public/cycle_n2/n2_portfolio.cpp
```

```sh
/tmp/n2_portfolio selftest /tmp/n2_selftest.json
```

```sh
python3 -B -I audits/f4_history/causal_public/cycle_n2/gen_families.py R2 1 /tmp/R2_s1.tsv
```

```sh
/tmp/n2_portfolio list /tmp/n2_R2.tsv 16 /tmp/R2_s1.tsv
```

```sh
/tmp/n2_portfolio check1 /tmp/n2_check1_R2.json 16 /tmp/R2_s1.tsv
```

The families are A8, B9, B10, R, C9, C10 and R2. The falsifier's four
counterexamples and its family (the second takes about four minutes and needs
a directory that does not exist):

```sh
/tmp/n2_portfolio list /tmp/n2_F.tsv 4 audits/f4_history/causal_public/falsifier_n2/counterexample_n2.tsv
```

```sh
sh audits/f4_history/causal_public/falsifier_n2/reproduce.sh /tmp/falsifier_n2_replay 16
```

Outputs: `causal_public/cycle_m1/case_p4/`, `causal_public/cycle_m1/roster_stationary/`
(hash list `causal_public/cycle_m1/receipts.sha256`), `causal_public/cycle_n0/run1/map.json`,
`causal_public/cycle_n1/run1/`, `run2/`, `run3/` (hash list `causal_public/cycle_n1/receipts.sha256`),
`causal_public/cycle_n2/run1/` (declared runs; large files compressed), `run2/`
(amended check and analysis), `families/` (hash lists
`causal_public/cycle_n2/receipts.sha256`, `families.sha256`,
`run1_uncompressed.sha256`), and the falsifier's receipts in
`causal_public/falsifier_n2/` (`receipts.sha256`).
Every program refuses an existing output path. Apple clang, Python 3.9 standard
library; no network, no paid service. K0/K0J commands are in the snapshot note.

## 7. Next step

**Recommendation: do not run another planner round in this class, and do not
write a candidate for it.** Reasons, in order of weight:

1. The N2 question is answered as far as it can be. Standard planners close
   every environment put forward before they were chosen, and a search aimed
   at them finds new failures. A third round would repeat that.
2. Every failure found is the same thing: the planner cannot afford one more
   level of look-ahead under the archived price list. It disappears with 3%
   to 25% more allowance, and an exact planner without a cap is at the
   optimum. A superiority result that depends on where a 3% line falls would
   not survive review of the controls.
3. A mechanism that won there would be a cheaper way to plan deeper. That is
   a planner, and the handoff says not to win by leaving the control without
   it.
4. A larger version of the class, where exact planning is out of reach at any
   reasonable allowance, is the only way I see to make such a gap robust. My
   estimate is that it does not reach the gate either. **This is hand
   arithmetic for an idealised case, not measured and not reviewed:**
   - Take perfect checks, a uniform prior, and T ticks with targets
     `u AND v AND x_t`, a new bit `x_t` each tick. Never buying costs 1.25
     per tick.
   - The best policy buys `u`, then `v` if `u` reads 1, then each `x_t` if
     both read 1. Expected charges `p(1.5 + T/4)` at price `p`, no loss.
   - A depth-limited exact planner needs depth about T to see any value, and
     an open-loop planner buys only when `p < 1.25T/(T+2)`.
   - A control that looks one step ahead and then follows the open-loop
     planner (textbook rollout) does what the best policy does when
     `p < 2.5T/(T+1)`, and never buys above that.
   - Just above that price the gap in score units,
     `(1.25T - p(1.5 + T/4)) / (10T)`, is 0.044 at 16 ticks, 0.053 at 32,
     0.058 at 64, and never more than 0.0625. It falls as the price rises
     (0.036 at price 3 and 32 ticks; below 0.05 at price 3 for any T), needs
     T + 2 attempts, and a two-step look-ahead removes it.
   - The gate needs a lower limit above 0.05 against every matched control
     in every family. A peak of 0.06 at one price does not give that.

What that leaves is the owner's decision:

1. **Stop the superiority search and record F4 as open with the measured
   reasons.** The four laws measured against their matched controls (I v2,
   J, M persistent, M transfer) have no +0.05 available, and the priced-check
   class (N0, N1, N2) has no qualified headroom. This is what I would do
   absent a new kind of environment.
2. **Name a different kind of environment.** One candidate kind is a rule
   class not disclosed to the arms, where the matched control is a learner
   and no exact planner exists. **Correction (2026-12-08):** an earlier
   version of this note called that kind "not yet measured". That was wrong.
   Pilots E (open-class numeric mechanisms) and F (source-trained
   compositions) already tested mechanisms outside the disclosed library, and
   no candidate beat the strongest controls there (`causal_public/EXECUTION_STATUS.md`).
   What was not measured in E is a tight attainable floor: its only floor is
   a zero-cost oracle. The declared J law is a different thing, a disclosed
   class with a posterior that is expensive to compute; its one unexcluded
   cell (dimension 128, noise 0.2) is nearly closed: a 500x reference entered
   as the candidate would gain 0.0547 (lower limit 0.0422) over the committed
   AMP arm and 0.0419 (lower limit 0.0303) over the falsifier's annealed arm,
   and a 2x control cuts the gap to 0.0248 (K0J, in the K0/K0J snapshot
   note). The same headroom test would apply before any candidate.
3. **Revisit what F4 is asked to show.** That changes a locked target and
   cannot be done inside a research cycle.

The gate may not be weakened in any of these. Until the owner chooses, F4
stays open, F5 gated and the holdout sealed.

Next command, whichever is chosen. It confirms the working tree is in the
state this note describes (it reproduces the falsifier's four counterexamples
with the unmodified N2 program and changes nothing in the repository):

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o /tmp/n2_portfolio audits/f4_history/causal_public/cycle_n2/n2_portfolio.cpp && /tmp/n2_portfolio list /tmp/n2_F.tsv 4 audits/f4_history/causal_public/falsifier_n2/counterexample_n2.tsv
```

Expected output line: `environments 4 cost_below_optimum 0 work_over_limit 0 H_min>0.05 at x1 4 at +25% 4 at +50% 4 largest_H_min x1 0.0814181363636 (row 1) +25% 0.0814181363636 (row 1) +50% 0.0814181363636 (row 1)`.

If option 2 is chosen with the J cell, the first command is the K0J cell
replay in the snapshot note, restricted to that cell, with more seeds.

## 8. N1 in brief

N1 answers the falsifier's first-ranked open risk from section 5: does a
standard exact planner fit the matched allowance in the environments where
simple rules miss by more than 0.05?

- The full four-check solve costs 1.65 to 1.87 times the archived 1x planning
  limit in the four declared cases, so it does not fit at 1x and does fit at
  2x. A depth-3 solve fits at 1x.
- With the depth the allowance permits, the planner is within 0.007 of the
  optimum in those four cases, where the simple rules were 0.054 to 0.071 away.
- Across all 1,526 shortlisted environments: 31 above 0.05 at 1x with the
  control as declared (30 of them one exact tie), 1 with a post-hoc tie-break,
  0 at 2x.
- The one remaining environment has eight distinct targets, a ceiling of
  0.0529 against the simple rules, and is 0.0002 from the optimum at 2x. A
  control with twice the allowance is not a matched control, so by the rule
  that row, and the other 30 under the declared control, stay shortlisted at
  the archived allowance.

Three amendments were made to the N1 protocol, the third after seeing a
result; all are recorded in the protocol and the results note. The price list
is my mapping of archived prices onto table operations and another mapping
could move the work counts by tens of percent.

**Independent checks on N1.** Reports saved verbatim:
[verifier](causal_public/verifier_n1/REPORT.md),
[falsifier](causal_public/falsifier_n1/REPORT.md).

- **Verifier: replay PASS (integrity, rerun, recomputation, one independent
  exact check).** Receipts 15 of 15; reruns byte-identical or differing by the
  one flag line added later; every summary number recomputed from the stored
  rows; row 109 confirmed in exact rationals (optimum 349/5000, wrong-order
  loss 2401/40000). It made me correct four statements, the main one being
  that 31, not 1, is the declared result. No Lean build was run and no F4 gate
  was exercised.
- **Falsifier: the listed numbers stand; the conclusion does not extend
  beyond the list.**
  - Its own enumerator matches the control's cost on 23 exact rows to 5e-13
    and gives all 25 passive rows exactly (largest gap 0.0020 at 1x).
  - The 2x figure is a knife-edge of the price list: prices 2% higher move
    the largest gap from 0.0115 to 0.0279; 50% higher puts 30 rows above 0.05.
    Some work the program does is not charged at all.
  - **Counterexample off the list (E1):** eight ticks, price 2.5, reliability
    .99, no erasure, targets `a^c`, four times `a^b^c^d`, then three
    conjunctions. Optimum 0.1500; best simple rule 0.2100; both N1 controls
    0.3750 at 1x and 2x, because the full solve (742,088) does not fit 2x
    (590,000) and a three-check plan sees no value in a four-bit parity. I
    reproduced this with my own unmodified program. 392 of 12,960 schedules
    in one structured family behave this way.
  - At four times the allowance it found nothing inside the list's price
    range; one case at price 4.0 (control 0.0675 above, best simple rule
    0.0540 above), found after widening its grid.
  - Its reading: "These are failures of this one control, not evidence of
    room for a superiority result."

**Not verified by anyone for N1:** the work metering (one implementation);
any other capped planner; that the protocol and its amendments preceded the
runs they govern (uncommitted files); environments with a passive stream,
non-uniform prior or other attempt counts in the falsifier's search; families
and switches.

## 9. N2 in brief

N2 follows the N1 falsifier's recipe: fix the allowance at the archived level,
declare the environments and a small portfolio of standard planners, and ask
whether the best of them is within 0.05 of the exact optimum.

- **Environments:** 157,660, all exact. The 1,501 N1 rows without a passive
  stream, the N1 falsifier's seven counterexamples, and the whole of each of
  its seven search families.
- **Planners:** the two from N1, and an open-loop feedback planner in two
  forms (shorter look-ahead, or fewer targets, when the work does not fit).
- **Declared result:** 28 environments above 0.05 (largest 0.0552), all with
  every planner never buying; 27 of them at price 5 or 6. Best single
  planner's mean gap at most 0.0074 over any set.
- **Price list:** with every charge 5% dearer, 43 above 0.05; 10%, 128; 25%,
  2,043; 50%, 12,196.
- **Post hoc:** check 1 was mis-specified (stored rounding) and replaced
  after the results were known by a stricter one that passes; one protocol
  sentence about the open-loop planner was wrong about the program and is
  recorded as an erratum.

**Independent checks on N2.** Reports saved verbatim:
[falsifier](causal_public/falsifier_n2/REPORT.md),
[verifier](causal_public/verifier_n2/REPORT.md).

- **Falsifier: the stored numbers stand; the conclusion does not extend
  beyond the ten sets. COUNTEREXAMPLE FOUND.**
  - Its independent program, written from the protocol text, reproduces
    every open-loop planner cost, the optimum and the work counts on all
    157,660 environments.
  - **F1** (eight ticks, price 3, erasure .15, conjunctions sharing bit
    `a`): optimum 0.1506, all four planners 0.2188, and the uncapped simple
    rules no better. **F2** (price 6): 0.0814 above. I reproduced all four
    of its counterexamples with my own unmodified program.
  - **Family** (pivot bit; three two-bit conjunctions twice, three three-bit
    ones once, every order; nine ticks, price 4.5; 181,440 environments):
    best single planner's mean gap 0.0624. The rule was chosen after its
    search. At price 3 or below it found no family above 0.05 (best 0.0394).
  - **Fragility:** F1 and F2 reach the optimum with 3.1% more allowance; the
    family's best-planner mean is 0.0459 at +3.1% and 0.0000 at +25%.
  - Its reading: "nothing here is evidence of room for a new mechanism", and
    "Every counterexample closes once P1 can afford depth 3."
  - It made me correct two statements that were too strong and add the
    erratum.
- **Verifier: replay PASS; one sentence of the result note was wrong and is
  corrected. Lean NOT RUN** (no theorem or candidate exists).
  - Receipts 51 of 51, compressed contents 15 of 15, the falsifier's 30 of
    30; both earlier protocol hashes reproduce by cutting the file before
    each amendment.
  - Fresh build without warnings; the seven lists, ten result files and ten
    amended-check files are byte-identical to the stored ones at 1, 5 and 16
    threads.
  - Its own script recomputes 63 table cells with no mismatch and the totals
    28 / 2,043 / 12,196.
  - The falsifier's four counterexamples and the 181,440-member family
    reproduce exactly, as do its larger-allowance and dearer-list figures.
  - The wrong sentence: a work figure on E1 given for both open-loop
    planners was one planner's (183,530; the other's is 185,176).

**Not verified by anyone for N2:** any cheap adaptive planner; the work
metering beyond the falsifier's closed-form recount (which took the table
layout from the code); the unmetered operations re-priced; that the protocol
preceded the runs (uncommitted files; the first program version is not
stored); the falsifier's guided searches and exploration grids (stored, not
rerun); environments with a passive stream, non-uniform prior or other
attempt counts; persistent, transfer and switch families; the hand
arithmetic in section 7; anything in Lean, D1 or D2.
