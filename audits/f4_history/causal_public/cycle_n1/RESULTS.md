# N1 result: 31 of 1,526 listed environments stay shortlisted at the archived allowance, none at twice it; off the list the same planner fails

> **Read this first.** Under the rule as declared, with the control as
> declared, **31** environments stay shortlisted at multiplier 1. The figure
> "1 of 1,526" below belongs to a second control written after the result was
> seen (Amendment 3). The first version of this note put the post-hoc figure in
> its title; the verifier objected and it was changed.
>
> Everything here is about **these 1,526 environments, this one planner and
> this price list**. The falsifier then showed (section "Independent checks"):
> outside the list, inside the same parameter ranges, the same planner is
> 0.2250 above the optimum at both the archived allowance and twice it; and on
> the list, a price list 2% dearer moves the largest gap at twice the allowance
> from 0.0115 to 0.0279. The second title of this note said "a standard planner
> closes every shortlisted gap at twice the archived allowance"; that read as a
> general statement and was changed again.

**Public development only. F4 OPEN; F5 gated; holdout sealed. No threshold changed.**
No candidate, Lean, D1 or D2 work was started.
[Protocol and three amendments](PROTOCOL.md) · [program](n1_capped.cpp) ·
[hash history](SOURCE_HISTORY.txt) · receipts in `run1/`, `run2/`, `run3/`,
hashes in `receipts.sha256`.

## Question

N0 and the falsifier left 1,526 small check-and-act environments in which all
four simple acquisition rules are more than 0.05 above the exact optimum
(0.050 to 0.076, mean 0.056). Is that room for a new mechanism, or only the
absence of a deeper standard planner among the controls? N1 puts a textbook
depth-limited exact planner under the archived control's own work meter and
prices and measures `H = its cost - the optimum`.

## The four declared cases

Exact expected cost (case C: 4,000,000 simulated episodes, standard error
0.00006). The planning limit is 295,000 work units per tick at multiplier 1.

| Case | Best simple rule minus optimum | `H` at 1x | `H` at 2x | Depth and work at 1x | Work of the full solve |
|---|---:|---:|---:|---|---:|
| A: `a&d`, `b^c^d` alternating, price 1 | 0.0555 | **0.0069** | 0.0000 | 3; 173,748 | 487,856 |
| B: same, price 2 | 0.0542 | **0.0054** | 0.0000 | 3; 173,748 | 487,856 |
| C: four parities, four decisions, passive stream | 0.0710 | **0.0020** (limit 0.0021) | 0.0001 | 3; 199,032 | 550,772 |
| D: same, no passive stream | 0.0684 | **0.0000** | 0.0000 | 3; 199,032 | 550,772 |

The full four-check solve does not fit the 1x limit (it needs 1.65 to 1.87
times the limit) and fits 2x. A depth-3 solve fits 1x with room to spare and
loses at most 0.007. Memory used is 4,884 bytes at depth 3 and 11,613 at depth
4, against an allowance of 32,768.

All declared checks passed: with no limit the planner reproduces the reference
optimum to 1e-9 in A, B and D and in three N0 grid environments; never-buy
reproduces its reference; in C the wait-on-ties reference is 0.75 standard
errors from the falsifier's exact value.

## All 1,526 shortlisted environments (Amendment 2)

Exact for the 1,501 without a passive stream, 1,000,000 simulated episodes for
the 25 with one. In all 1,501 the unlimited planner reproduces the scan's
optimum, and never-buy its value, to 1e-9. The 25 with a passive stream have no
such check (the program marks them as passing without testing anything); only
case C among them had its optimum compared with the simulation.

| Control | `H > 0.05` at 1x | `H > 0.02` at 1x | Mean / 99th percentile / largest `H` at 1x | `H > 0.05` at 2x | Largest `H` at 2x |
|---|---:|---:|---:|---:|---:|
| Declared (first-listed bit on ties) | **31** of 1,526 | 47 | 0.0022 / 0.0600 / 0.1169 | **0** | 0.0114 |
| Tie-break toward the current decision (**post hoc**, Amendment 3) | **1** of 1,526 | 18 | 0.0011 / 0.0230 / 0.1169 | **0** | 0.0114 |

- **At twice the archived allowance** the planner is within 0.0115 of the
  optimum in every environment and within 0.001 in all but two.
- **At the archived allowance, as declared,** 1,495 of 1,526 are within 0.05
  and 1,209 are at the optimum. The 31 that are not:
  - 30 are one pattern: two two-bit parities on disjoint bits alternating, no
    erasure. The best plan checks the current target's two bits now and the
    other target's two bits next tick. A depth-3 plan sees only three checks,
    finds the two targets exactly tied, and the declared control takes the
    lower-numbered bit, which in these schedules serves next tick's target. It
    loses one decision (0.0506 or 0.0600), the same amount the simple rules
    lose.
  - 1 has eight distinct targets (row 1525). The depth-3 solve costs more than
    the limit, the control plans at depth 2 and is 0.1169 above the optimum,
    worse than the simple rules (0.0529).
- **With the post-hoc tie-break** the 30 go to zero. One more eight-target
  schedule drops to depth 2 because the tie-break costs a little work (row
  1516, `H` 0.0457). Row 1525 is unchanged. So one environment of 1,526 stays
  above 0.05 at 1x against this planner; at 2x it is 0.0002 above the optimum.
- The 25 environments with a passive stream are within 0.0025 at 1x (upper
  limits). One of them (row 39) has an upper limit slightly below the scan's
  optimum (z = -2.3), which is plausible as chance among 25.
- Every environment above 0.02 at 1x under either control is listed in
  [`above_0.02_at_x1.tsv`](above_0.02_at_x1.tsv) (48 rows). The 31 above 0.05
  with the declared control are rows 108-117, 160-169, 198-207 and 1525 of
  `run2/shortlist_result.json`.
- Taking for each environment the better of the two controls: 1 above 0.05
  (row 1525), 17 above 0.02.

## Reading

Under the declared rule, an environment with `H <= 0.05` at multiplier 1 is
not room at the archived allowance. With the control as declared that holds for
1,495 environments, and **31 stay shortlisted at multiplier 1**. Thirty of
those are one exact tie: the verifier confirmed independently, in exact
rational arithmetic on row 109, that checking the current target's bits first
gives the optimum (349/5000) and the reverse order gives exactly the stored
excess (2401/40000). A control that breaks that tie toward the current
decision, written post hoc, is at the optimum on all 30.

Row 1525 stays above 0.05 under both controls: at multiplier 1 the planner
there can only afford depth 2 and never buys. **By the declared rule it stays
shortlisted at multiplier 1**, as do the other 30 under the declared control.
Shortlisted is not CG1 (the protocol says so either way). Two measured facts
limit what row 1525 could support:

1. Its ceiling is small: the best simple rule is already 0.0529 above the
   optimum, so no candidate could show more than 0.0529 against the controls
   on that schedule, and F4 needs a lower limit above 0.05.
2. It is one schedule found by search, not a family. Of the 16,000
   environments in the scan it came from, it is the only one above 0.05 even
   against the simple rules.

At twice the allowance the same planner is 0.0002 from the optimum there. That
is reported beside the row as the rule requires. It does not close the row: a
control with twice the allowance is not a matched control. An earlier version
of this note listed it as a third reason; the falsifier objected.

What N1 does **not** show: that nothing standard fits 1x on row 1525 (a
planner with per-target tables probably does; not built, not measured); that
the simple rules themselves fit the allowance (they were evaluated without a
cap in N0); anything about environments outside the list (the falsifier found
some where this planner fails at twice the allowance, below); anything about
families, unannounced switches, or dependent and stale observations, which
CG1 requires and no environment here has.

## Deviations from the protocol

- **Check 3 was mis-specified and amended before the declared run.** The
  first calibration showed the control 0.0004 to 0.0005 above N0's
  certainty-equivalent value on two grid environments with a passive stream (8
  and 12 standard errors), because the control buys at the first opportunity
  and N0's reference waits on exact ties. A wait-on-ties reference was added
  for the check (z = +1.33 and -0.79 on the calibration environments) and the
  control was left as declared. A to D had not been run. Amendment 1.
- **The wider shortlist is an addition** (Amendment 2), declared after the
  A to D result and before any run on it. Only the list's composition had been
  inspected.
- **First attempt at the wider run aborted with no output.** Five schedules
  use conjunctions of one, three or four bits, which the program rejected. It
  was extended (32 per moment, 30 per table read, the same rule as declared)
  and rerun. No result had been seen.
- **The tie-break control is post hoc** (Amendment 3). It was written after
  the 31 were seen and is reported second everywhere.
- **Amendment 3 and the protocol say a better control "can only lower `H`".
  Per control that is false**, as the verifier showed: carrying the tie-break
  number costs work, which pushes row 1516 from depth 3 (`H` 0.0010) to depth
  2 (`H` 0.0457). The sentence is true only of the better of the two controls
  per environment.
- **Multiplier 4 was not computed for the wider list**, although the rule
  says `H` at 2 and 4 is reported beside any environment left shortlisted. At
  multiplier 2 every one is within 0.0115. Multiplier 4 is in `run1` for A to D.
- **Prices for conjunctions of one, three or four bits were set after the
  declared run**, when the wider list turned out to contain five such
  schedules (rows 1516, 1519-1522). Rows 1516 and 1522 sit at 292,686 and
  285,462 of the 295,000 limit, so whether depth 3 fits there depends on that
  later choice.
- The 99th percentiles above are nearest-rank values (interpolated: 0.0577
  for the declared control).
- The program changed four times during the cycle. At each change the earlier
  outputs were regenerated and compared; see [hash history](SOURCE_HISTORY.txt).
  `run1` and `run2` were produced by earlier versions and differ from a rerun
  under the final source only by one added field.
- The price list was fixed before any count was seen, but it is this note's
  author's reading of which archived price applies to which table operation.
  Another reading could move the depth-3 and depth-4 work by tens of percent.

## Independent checks

**Verifier: replay PASS, gates G1 to G4** ([report](../verifier_n1/REPORT.md),
its two scripts beside it). This is a public-development replay, not an F4
gate. **No Lean build was run**; there is no Lean target in this cycle.

- Receipts 15 of 15. The program compiles without warnings. The two tie-break
  outputs are byte-identical on rerun; the calibration, declared and list
  outputs differ from a rerun only by the one flag line added later.
- Every summary number above was recomputed from the stored rows by its own
  script (largest difference 5e-13 over 3,052 rows).
- Row 109, in exact rationals, with no code from the program: the optimum and
  "current target first" both cost 349/5000; the reverse order costs
  2401/40000 more, which is the stored `H`.
- Its objections, all applied above: 31 is the declared result, not 1; "can
  only lower `H`" is false per control; passive rows had no check; the listing
  of rows above 0.02 was missing.
- Not established by it: that any protocol text preceded its run (the files
  are uncommitted; file times only). This note was written during its replay
  and is not in `receipts.sha256`; its hash is in `notes.sha256`.

**Falsifier: the listed numbers stand; the conclusion does not extend beyond
the list** ([report](../falsifier_n1/REPORT.md), programs and outputs in
[`falsifier_n1/`](../falsifier_n1/)). Its four verdicts:

1. **Largest gap 0.0115 at twice the allowance: WEAKENED.** It reproduces, but
   it is a knife-edge of the price list. 67 to 134 rows fit the depth-4 solve
   at 2x with 0.2% to 1.9% slack. With every price 2% higher the largest gap
   at 2x is 0.0279; with prices 50% higher 30 rows are above 0.05 at 2x. At
   four times the allowance nothing exceeds 0.0115 under any list it tried,
   including prices doubled.
2. **Counts at the archived allowance: WEAKENED.** 31 and 1 reproduce. Row
   1516 holds depth 3 by 0.8% of the limit; under the falsifier's stricter
   list it goes from 0.0010 to 0.0457, and to 0.0800 with prices 10% higher.
3. **Price list and memory: WEAKENED.** No charge is below the archive's
   price for the same operation, but some work the program does is not
   charged: two table reads and two arithmetic steps in the "two bought this
   tick" step, the table reset per solve, a per-tick start charge of 80, and
   building the list of distinct targets. The memory figure above (11,613
   bytes) leaves out the tie-break control's second table (about 4,000 more)
   and assumes a compact index the program does not implement; its arrays are
   about 700 KB. A layout under 32,768 bytes exists.
4. **"A standard planner that fits closes the gap": COUNTEREXAMPLE FOUND, off
   the list.** Environment E1: eight ticks, four attempts, price 2.5,
   reliability .99, no erasure, uniform prior, no passive stream, targets
   `a^c`, then `a^b^c^d` four times, then `b&c&d`, `a&b&d`, `b&d`.

   | Policy on E1 | Expected cost | Above the optimum |
   |---|---:|---:|
   | Optimum | 0.1500 | |
   | Best simple rule (set rule) | 0.2100 | 0.0600 |
   | Declared control, 1x and 2x | 0.3750 | **0.2250** |
   | Tie-break control, 1x and 2x | 0.3750 | **0.2250** |
   | Either control, 4x | 0.1500 | 0.0000 |

   The depth-4 solve costs 742,088 against a 2x limit of 590,000, and a
   depth-3 plan sees no value in a four-bit parity, so the control never buys.
   I reran this with the unmodified program from this directory on the
   falsifier's file and got its stated output line (`H_x2>0.05 4`,
   `largest_H_x2 0.2250169775`).
   - How common: 392 of 12,960 in a structured eight-tick family; 18 of 8,000
     random schedules with five or more distinct targets.
   - Not monotone in the allowance: on its E3 the tie-break control is at the
     optimum at 1x and 0.0600 above it at 2x.
   - At four times the allowance: nothing found inside the list's price range
     (1 to 3). At price 4.0, outside it, a ten-tick schedule has the control
     0.0675 above and the best simple rule 0.0540 above. The falsifier widened
     its price grid after the first families fell short; that case is post hoc.

It also checked the evaluated costs independently, which fills a gap noted
above: its own enumerator, with the control written from the protocol text,
matches the optimum, never-buy and both controls on 23 exact rows to 5e-13,
and computes all 25 passive rows exactly (largest gap 0.0020 at 1x, 0.0001 at
2x; the simulated values here are within sampling error). It takes the depth
table as input, so the work metering itself has not been re-implemented by
anyone.

How the falsifier reads its own counterexample, quoted: "These are failures
of this one control, not evidence of room for a superiority result." On E1 the
best simple rule is 0.0600 above the optimum, so that is the ceiling there
against the controls measured so far. That 0.0600 is 2401/40000 to the printed
digits, the same wrong-order loss as in the 30 tie rows. Whether a set rule
that breaks ties toward the current decision removes it has not been measured.

What would settle the open question, in the falsifier's words: "fix the
comparison multiplier in advance, then run a small portfolio of standard
capped planners at that multiplier on row 1525, row 1516 and a declared
many-distinct-target family (target pruning, tables kept across ticks, a
metered set rule)."

**Not verified by anyone:** the work metering (one implementation); any
planner other than this one; the search with a passive stream, a non-uniform
prior or other attempt counts; the order of protocol and runs; switch and
transfer families; any Lean target; any holdout.

## Reproduce

From the repository root; every output path must be new. Seconds per run.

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
