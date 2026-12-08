# F4 restart note · 2026-12-07 · M1 bound, N0 environment map, N1 capped planner

**F4 OPEN. F5 gated. Holdout sealed. No threshold, lock or historical result changed.**
Branch `research/f4-cg-public-qualification`, base revision
`b442c41b97921e0f0475ff720de48136da35f8b7`. Everything from this and the
previous cycle is uncommitted working-tree additions; nothing was committed or pushed.

The previous note (K0/K0J cycle) is preserved byte-for-byte as
[snapshots/F4_RESUME_K0_K0J.md](snapshots/F4_RESUME_K0_K0J.md)
(SHA-256 `fd956a4bbcdc1b9504c2fdf95cd62386d8ba8562b2da668d951b7f33d8c2e4a4`).
Its K0/K0J results stand. Its statement that the sweep archive was missing was
true then; the archive has since been supplied.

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

Where that leaves the priced-check class: an exact planner without a work cap
is at the optimum everywhere measured. Under the archived cap the one planner
tried is near the optimum on almost all of the 1,526 listed environments and
fails badly on schedules with many distinct targets, where its full solve does
not fit. On those schedules the best simple rule is still within 0.054 to
0.060 of the optimum, and 0.060 is one wrong-order loss that a natural
tie-break may remove (not measured). So the largest gap any measured control
leaves is about 0.06, on schedules found by adversarial search, against a
requirement of a lower limit above 0.05 in every family. That is not
qualified room. It is also not a proof that there is none.

No candidate mechanism, blueprint, Lean target, D1 or D2 work was started,
because the handoff gates them on headroom and none was found.

## 4. Unresolved gates

| Gate | Status |
|---|---|
| CG1 public headroom | UNMET on I v2, J, M and the 80 N0 environments. 1,526 nearby environments exceed 0.05 against simple rules only; of those, 31 stay shortlisted at the archived allowance against the one capped planner tried (1 with a post-hoc tie-break), none at twice it (N1). Off the list that planner fails at twice the allowance on many-target schedules, where the best simple rule is 0.06 above the optimum. No environment has families, switches or a second capped planner; no qualified design |
| CG2 matched public gain | UNMET; no candidate exists |
| CG3 method-specific Lean | NOT STARTED (gated) |
| CG4 native D1 and independent replay | NOT STARTED (gated) |
| CG5 frozen D2 superiority, quality, coverage | NOT STARTED (gated) |

Not covered by any measurement so far: the M switch family (not needed for
the M decision, since every family must pass); environments with unannounced
switches; more than two relevant blocks outside the M law; horizons other than
eight; budgets other than four attempts; environments whose rule class is not
disclosed to the arms; any capped planner other than the one in N1 (no
pruning of low-stake targets, no tables kept across ticks, no metered set
rule). No Lean source was touched and no Lean build was run.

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

Outputs: `causal_public/cycle_m1/case_p4/`, `causal_public/cycle_m1/roster_stationary/`
(hash list `causal_public/cycle_m1/receipts.sha256`), `causal_public/cycle_n0/run1/map.json`,
`causal_public/cycle_n1/run1/`, `run2/`, `run3/` (hash list `causal_public/cycle_n1/receipts.sha256`).
Every program refuses an existing output path. Apple clang, Python 3.9 standard
library; no network, no paid service. K0/K0J commands are in the snapshot note.

## 7. Next step

Nothing so far is qualified room, and one question inside the priced-check
class is open: on schedules with many distinct targets, does any standard
planner that fits the archived allowance get within 0.05 of the optimum? N1's
planner does not (off the list), and nothing else was tried. The falsifier's
recipe for settling it, which is the next cycle (N2):

1. Fix the comparison multiplier before any run. Use 1, the archived
   allowance, because that is the matched level.
2. Declare the environments before any run: rows 1525 and 1516 of
   `cycle_n1/shortlist.tsv`, the falsifier's `counterexample_x2.tsv` and
   `counterexample_x4.tsv`, and one many-distinct-target family written down
   from a rule, not picked from search hits.
3. Declare a small portfolio of standard capped planners: the N1 planner, the
   same with low-stake targets pruned, the same keeping its tables across
   ticks, and a metered set rule with a tie-break toward the current decision.
4. `H` is the best portfolio member's cost minus the exact optimum. If `H` is
   at most 0.05 on the declared family, the class is closed and no candidate is
   written. If it is above 0.05, that family is the first place with measured
   room against capped planners, and it still needs persistent, transfer and
   switch versions before CG1.

First command of N2, to confirm the starting point before the protocol is
written (it reproduces the falsifier's counterexample and changes nothing):

```sh
/tmp/n1_capped list audits/f4_history/causal_public/cycle_n2/start_check.json 8 audits/f4_history/causal_public/falsifier_n1/counterexample_x2.tsv
```

Expected output line: `environments 4 passive 0 check_failures 0 H_x1>0.05 4 H_x1>0.02 4 H_x2>0.05 4 largest_H_x1 0.2250169775 (row 0) largest_H_x2 0.2250169775 (row 0)`.

If N2 closes the class, the directions left belong to the project owner:

1. **A rule class that is not disclosed to the arms**, so that the matched
   control is a learner and no exact planner exists. The closest existing
   material is the declared J law, where one cell (dimension 128, noise 0.2)
   was not excluded: the best 1x method sat 0.04 to 0.05 above a 500x
   reference. That is marginal against a requirement of a lower limit above
   0.05. The same headroom test applies before any candidate is written. The
   first command would be the K0J cell replay in the snapshot note, restricted
   to that cell, with more seeds.
2. Stop the superiority search and record F4 as open with a measured reason.
3. Revisit what F4 is asked to show. That is a change to a locked target and
   cannot be made inside a research cycle.

The gate may not be weakened in any of these.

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
