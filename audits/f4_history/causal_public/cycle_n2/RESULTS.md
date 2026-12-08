# N2 result: the ten declared sets nearly close at the archived allowance (28 of 157,660 above 0.05); a family found afterwards does not (best planner 0.0624 above the optimum) until the allowance is 25% larger

> **Read this first.**
> - **Declared result.** By the declared rule, 28 environments stay
>   shortlisted at the archived allowance against the four-planner portfolio,
>   by at most 0.0052 over the 0.05 line. No candidate is written either way.
> - **Off the declared sets the portfolio fails.** The falsifier searched
>   against the portfolio and found environments where all four planners are
>   0.0681 above the optimum (price 3) and 0.0814 (price 6), and a rule-defined
>   family of 181,440 environments (price 4.5) where the best single planner is
>   0.0624 above the optimum on average. So "nothing near 0.05 as families" is
>   true of the ten declared sets only, not of the class.
> - **None of this is qualified room.** An exact planner without a work cap is
>   at the optimum on all of them. Two of the counterexamples close with 3.1%
>   more allowance and the whole family with 25% more. The 0.05 line moves both
>   ways within a few percent of the allowance or the price list.
> - **Three things here are post hoc:** the amended check 1, the protocol
>   erratum about buying an erased bit again, and the falsifier's family rule.
> - The new planner was designed knowing the structure of the earlier
>   counterexample E1, so its success on E1 itself is not a blind test.
> - An earlier version of this note had a different title and two statements
>   the review showed were too strong. They are corrected below and listed
>   under "Corrections".

**Public development only. F4 OPEN; F5 gated; holdout sealed. No threshold changed.**
No candidate, Lean, D1 or D2 work was started.
[Protocol and amendments](PROTOCOL.md) · [program](n2_portfolio.cpp) ·
[analysis](analyze.py) · [family generator](gen_families.py) ·
[hash history](SOURCE_HISTORY.txt) · [falsifier's report](../falsifier_n2/REPORT.md) ·
[verifier's report](../verifier_n2/REPORT.md) · receipts in `run1/`, `run2/`,
hashes in `receipts.sha256`.

## Question

N1's capped planner fails on schedules with many distinct targets: on the
falsifier's E1 it never buys, at one and two times the archived allowance, and
is 0.2250 above the optimum. Is that room for a new mechanism, or only one
planner's weakness? N2 fixes the allowance at the archived level (295,000 work
units per tick) and asks whether any of four standard planners gets within
0.05 of the exact optimum on every environment anyone has put forward.

`H` is a planner's exact expected cost minus the exact optimum. `H_min` is the
smallest `H` over the four planners.

## The portfolio

- **P1, P2:** the two N1 planners (depth-limited exact planning; P2 adds the
  tie-break), unchanged code.
- **P3a, P3b:** open-loop feedback planning, a textbook method. At each
  purchase it values every fixed plan "these bits now, those bits next tick",
  buys the first bit of the best plan, then plans again. When the work does
  not fit, P3a looks fewer ticks ahead and P3b drops the targets with the
  lowest stake. It is much cheaper than exact planning because it does not
  branch on what the checks will show.

## Result on the declared sets, at the archived allowance

Exact expected costs, no sampling. 157,660 environments: the 1,501 listed in
N1 without a passive stream (S0), the N1 falsifier's seven counterexamples
(S1), and the whole of each of its seven search families (not only its hits).

| Set | Environments | `H_min` above 0.05 | Largest `H_min` | Best single planner's mean `H` over the set | Planners above 0.05: P1 / P2 / P3a / P3b |
|---|---:|---:|---:|---:|---:|
| S0, the N1 list | 1,501 | **0** | 0.0273 | 0.0011 | 31 / 1 / 5 / 5 |
| S1, counterexamples E1 to E4 | 4 | **0** | 0.0000 | 0.0000 | 4 / 3 / 0 / 0 |
| S1, counterexamples X1 to X3 | 3 | **0** | 0.0005 | 0.0002 | 3 / 3 / 0 / 0 |
| A8 (trap, eight ticks) | 12,960 | **0** | 0.0494 | 0.0034 | 5,135 / 5,200 / 0 / 0 |
| B9 (trap, nine ticks) | 30,528 | **0** | 0.0488 | 0.0074 | 11,241 / 11,241 / 21 / 0 |
| B10 (trap, ten ticks) | 8,560 | **0** | 0.0358 | 0.0038 | 3,150 / 3,150 / 0 / 0 |
| R (random, five or more targets) | 8,000 | **1** | 0.0542 | 0.0041 | 162 / 180 / 8 / 8 |
| C9 (trap, wide prices) | 40,704 | **0** | 0.0438 | 0.0067 | 2,964 / 2,964 / 189 / 0 |
| C10 (two parities, wide prices) | 15,400 | **0** | 0.0390 | 0.0053 | 3,412 / 3,412 / 8 / 0 |
| R2 (random, nine to fifteen targets) | 40,000 | **27** | 0.0552 | 0.0050 | 8,078 / 8,079 / 389 / 27 |
| **All** | **157,660** | **28** | **0.0552** | | |

- **The N1 falsifier's counterexamples are closed.** On E1 both open-loop
  planners reach the optimum exactly (cost 0.1500), using 183,530 (P3a) and
  185,176 (P3b) of 295,000 work units. The same holds for E2 to E4 and X1,
  X2; X3 is 0.0005 above.
- **N1's 31 open environments are closed** by the same planners at the same
  allowance (S0: none above 0.05).
- **On these ten sets, as families, nothing is near 0.05.** The best
  planner's mean `H` is at most 0.0074 in every set. This says nothing about
  families outside the ten; see the next section.
- **28 single environments are above 0.05**, by 0.0015 to 0.0052. They are
  listed in [`run2/above_0.05_at_x1.tsv`](run2/above_0.05_at_x1.tsv).

### The 28 environments

- In all 28 every one of the four planners ends up never buying, so its cost
  is the never-buy cost. All have reliability .99. One is at price 3 (the
  only one in the price range of the N1 list), 22 are at price 5 and 5 at
  price 6. All but one have nine to twelve distinct targets, nearly all
  conjunctions. They have only nine distinct optimum values; twelve share
  one, so many are probably relabelings of each other (the falsifier's
  inference, not checked).
- What the optimum does there and the planners cannot: it buys one bit that
  many conjunctions share and stops if the bit reads 0, since that settles
  those targets. The falsifier computed the exact optimal policy for
  `R_s1_4775` and confirmed this: buy `a` at the first tick; if it reads 0
  (probability 0.475) never buy again; if it reads 1 buy `d` and then exactly
  two more; if it is erased buy `a` again
  ([`policy_R_s1_4775.txt`](../falsifier_n2/policy_R_s1_4775.txt)). A fixed
  plan cannot express that, and the exact planner can only afford depth 2
  on these schedules. The other 27 were not examined one by one.
- In 22 of the 28, a simple rule from N0 run without any work cap is within
  0.05 of the optimum (as close as 0.0006). So only **6** of these 28 are
  above 0.05 against everything measured on the declared sets, capped or not,
  the largest at 0.0552. Whether that simple rule fits the allowance was not
  measured.

## Off the declared sets: the falsifier's counterexamples

The ten sets were built in the last cycle against P1 alone. The falsifier ran
one round of search against the whole portfolio. Same class, same price list,
same allowance; uniform prior, four attempts, no passive stream,
reliability .99. In all four below, every planner never buys.

| | T | Price | Erasure | Schedule | Optimum | All four planners | `H_min` | Best uncapped simple rule minus optimum |
|---|---:|---:|---:|---|---:|---:|---:|---:|
| F1 | 8 | 3.0 | .15 | `3:1,9:1,5:1,11:1,3:1,13:1,9:1,5:1` | 0.1506 | 0.2188 | **0.0681** | 0.0681 |
| F2 | 11 | 6.0 | 0 | `12:1,6:1,5:1,5:1,12:1,5:1,6:1,6:1,12:1,14:1,13:1` | 0.1459 | 0.2273 | **0.0814** | 0.0814 |
| F3 | 9 | 4.5 | 0 | `3:1,5:1,9:1,3:1,5:1,9:1,7:1,11:1,13:1` | 0.1341 | 0.2083 | **0.0742** | 0.0742 |
| F4 | 8 | 3.0 | .05 | `7:1,13:1,9:1,11:1,3:1,13:1,9:1,5:1` | 0.1273 | 0.1875 | **0.0602** | 0.0050 |

- **Structure.** Every target is a conjunction containing one shared bit, and
  the two-bit ones repeat. It is the `R_s1_4775` mechanism with repeats, which
  the R2 generator never produces.
- **F1 is inside the N1 list's price range** (price 3), and the uncapped
  simple rules do no better than the planners there.
- **I reproduced the four with my own unmodified program:**
  `environments 4 cost_below_optimum 0 work_over_limit 0 H_min>0.05 at x1 4 ... largest_H_min x1 0.0814181363636 (row 1)`.
- **How common, in a guided search (post-selected hits):** at price 3 or
  below, 30,441 of 170,005 environments evaluated had `H_min` above 0.05,
  the largest 0.0681. At price 6 or below, 70,349 of 189,502, the largest
  0.0814.

### A rule-defined family

- **Rule** ([`gen_balanced_family.py`](../falsifier_n2/gen_balanced_family.py),
  shape 2.3). Pick a pivot bit. Each of the three two-bit conjunctions
  containing it appears twice and each of the three three-bit ones once, in
  every distinct order. T = 9, price 4.5, reliability .99, no erasure. Written
  out whole: 181,440 environments.
- **Mean `H` at the archived allowance:** P1 0.0624, P2 0.0624, P3a 0.0699,
  P3b 0.0699. The best single planner's mean is **0.0624**.
- `H_min` is above 0.05 in 83.7% of members (largest 0.0742, smallest 0.0131).
  The uncapped simple rules are 0.0699 above the optimum on average on every
  97th member.
- **Other cells, 20,000 members each on a fresh seed:** 0.0505 to 0.0595 at
  prices 4.5 to 6.
- **At price 3 or below the falsifier found no family above 0.05.** Its best
  cell there gives 0.0394.
- **The rule is post hoc.** It was chosen after the search and a 96-cell
  exploration. A first, broader rule topped out at 0.0431.

### How fragile the counterexamples are

Same program, larger allowance (the falsifier's copy changes one line):

| | Allowance +3.1% | +11.1% | +25% |
|---|---|---|---|
| F1, F2 | P1 at the optimum | same | same |
| F3 | still never buys | still never buys | P1 and P2 at the optimum |
| F4 | P1 0.0146 above | same | 0.0006 above |
| Family, best planner's mean `H` | 0.0459 | 0.0415 | **0.0000** |

- With 3.1% more allowance P1 can afford depth 3 at the first tick on the
  five-target schedules. That reading of the work figure is the falsifier's
  inference.
- In the other direction, with charges 25% and 50% dearer the family mean
  rises to 0.0686 and 0.0697.

## Is this room? Not qualified, and in my judgement not credible

**What is measured.**

- At the archived allowance, against these four planners, there are single
  environments and one rule-defined family where the best planner is more
  than 0.05 above the optimum. The family's mean gap is 0.0624.
- An exact planner without a work cap is at the optimum on every environment
  in this cycle.
- The family closes completely with 25% more allowance, and two of the four
  counterexamples with 3.1% more.
- No cheap adaptive planner was tested. The falsifier's inference is that
  one (exact depth 3 with target pruning, or "buy the shared bit, stop on 0")
  would close F1 to F3 and the family at the archived allowance.

**What I conclude from it** (judgement, not measurement).

1. **The gap is planner depth under one price list, not knowledge.** It
   appears and disappears within a few percent of the allowance. The falsifier
   reached the same view: "Every counterexample closes once P1 can afford
   depth 3", and "nothing here is evidence of room for a new mechanism".
2. **A candidate that won here would be a planner that plans deeper for the
   same work.** Any such device belongs in the controls. The handoff forbids
   winning by making the control less informed.
3. **The family is post hoc and above the N1 list's price range.** At price 3
   or below there are single environments but no family.
4. **CG1 needs much more** than a gap on one family: persistent, transfer and
   unannounced-switch families, dependent, conflicting, missing and stale
   observations, and an adversarial review of the controls.

A control with a larger allowance is not a matched control, and the closure
at +25% is not offered as one. It shows what kind of gap this is.

**What I cannot claim.** That the class is closed. Two rounds of search have
each found new failures of 0.06 to 0.08 against the planners of the day, and
nothing measured says a third round would not.

**Decision.** By the declared rule the 28 stay shortlisted at the archived
allowance against this portfolio. No candidate is written. I am not running a
further planner round: if a fifth planner closed the family, the next search
would target five planners, and if it did not, conclusions 1 and 2 would
still stand.

## How much this depends on the price list

The open-loop planners choose the largest look-ahead that fits, so they use up
to 100% of the allowance (P3a's largest tick is 100.0% of the limit in R and
R2). A dearer list shortens the look-ahead.

| Every charge | Environments with `H_min` above 0.05 | Largest `H_min` | Largest "best planner's mean" over a set |
|---|---:|---:|---:|
| As declared | 28 | 0.0552 | 0.0074 (B9) |
| 2% dearer (falsifier) | 28 | 0.0552 | not computed |
| 5% dearer (falsifier) | 43 | 0.0611 | not computed |
| 10% dearer (falsifier) | 128 | 0.0611 | not computed |
| 25% dearer | 2,043 | 0.0725 | 0.0137 (B9) |
| 50% dearer | 12,196 | 0.0982 | 0.0381 (S1 X1 to X3, three environments); 0.0226 (B9) among S0 and the seven families |

The count of single environments above 0.05 is not stable under the price
list. On S1 the X counterexamples reopen at 50% dearer (two of three above
0.05).

## Checks

| Check | Result |
|---|---|
| 1a (amended): N1's own evaluator and this one agree at full precision for the optimum, P1 and P2, on all 157,660 | PASS, largest difference 1.6e-16 |
| 1b (amended): stored twelve-digit costs equal N1's to one unit in the last digit on S0 | PASS; 1,493 of 1,501 identical, 8 differ by 1e-12 |
| 1 as first written (below 1e-12) | **FAIL** by rounding; see deviations |
| 2: no planner's cost below the optimum | PASS, 0 of 1,891,920 costs |
| 3: optimum equals the independent solver's on every 97th row of each family | PASS, 1,613 environments, no difference in twelve digits |
| 4: open-loop planner's expectation tables against direct enumeration, three calibration environments, before any declared run | PASS, 34,221 comparisons each, largest difference 2.8e-14 |
| Internal: metered work equals the planner's own prediction at every solve; no tick over the limit | PASS (the program aborts otherwise) |
| Falsifier's independent program, written from the protocol text and sharing no code: P3a and P3b cost at all three limits, optimum, largest work, first-tick window and target count | Agrees on all 157,660, to the twelve stored digits |

## Deviations from the protocol

- **Check 1 was mis-specified and amended after the results were known.**
  Stored numbers carry twelve significant digits, so two correct values can
  differ by 1e-12, and eight do. The first analysis therefore reported the
  check as failed (`run1/summary.json`, `all_checks_pass` false). Amendment 1
  replaces it with a full-precision comparison inside one process on every
  environment, which passes. No result changed, but the order is post hoc.
- **One protocol sentence is wrong about the program** (Amendment 2, an
  erratum). The protocol says the open-loop planner does not read the same
  bit twice within one tick. The program does, after an erased first read.
  The falsifier measured the sentence read literally: the counts 28 / 2,043 /
  12,196 and the 0.0552 do not move; the open-loop planners' mean `H` rises
  (R 0.0041 to 0.0054, S0 0.0045 to 0.0057, R2 for P3b 0.0050 to 0.0053).
  The stored results are those of the program as run.
- **A few small operations are not metered:** P3b's test of whether the next
  target fits, P3a's search over candidate windows, and the plan loop's skip
  tests. The falsifier estimates at most about 1,000 units, which is 0.34%
  of the limit (its report and Amendment 2 say 0.4%). No receipt exists for
  the estimate. It did not re-price them; a uniformly 2% dearer list leaves
  the count at 28.
- **The memory figure (2,688 bytes) counts table entries only.** It leaves
  out flags, the target list and P3b's stake and order arrays. The program's
  real arrays are sparse and larger.
- **The program changed once**, to add the `check1` mode. All ten declared
  runs were repeated with the new build and are byte-identical to `run1/`.
- **`analyze.py` changed twice** after its first run: for the amended check
  and the simple-rule comparison on the 28, and to read compressed files.
- **Prices in C9, C10 and R2 go up to 6, and in B9 and B10 up to 3.5**,
  above the 1 to 3 of the N1 list. That is how the N1 falsifier's generator
  defines them. 27 of the 28 open environments are at price 5 or 6.
- **The protocol's description of the trap families is loose.** It says
  "seven to eleven distinct conjunctions" for A8, B9, B10, C9 and C10. The
  lists have 2 to 7 (A8), 8 (B9, C9, C10) and 8 or 9 (B10). The lists
  themselves are the declared ones, byte for byte.
- **Amendment 1 says the stored optimum "agrees to 1e-12".** Its largest
  stored-digit difference is the same 1.0000056e-12, in 5 of 1,501 rows. It
  passes the declared tolerance of 1e-9.
- Eight of the ten `run1/*_stdout.txt` files carry a second line, the shell's
  timing record. The program's output is line 1.
- The comparison of the 28 with the uncapped simple rule was added after the
  28 were seen. It is context, not part of the decision.
- The two stricter limits are a uniform change of every charge. Single
  charges were not varied.

## Corrections to the first version of this note

- **Title and summary** said the counterexamples were closed and that 28
  environments remained. That was true of the ten declared sets. The
  falsifier's new counterexamples and family are now in the title.
- **"Even 50% dearer, no set's best planner is more than 0.023 from the
  optimum on average"** was false: the three X counterexamples give 0.0381.
  The table now shows both figures.
- **"The largest gap in the biggest trap family is 0.0494"** mislabelled A8.
  The biggest trap family is C9 (0.0438); B9 is 0.0488; A8 is 0.0494.
- **"As families there is nothing near 0.05"** and **"per environment the
  most available is 0.0552"** are true only of the ten sets and now say so.
- The pointer to `receipts.sha256` was written before the file existed. It
  exists now.
- **After the verifier's replay:** the E1 work figure 183,530 was given for
  both open-loop planners; it is P3a's, and P3b's is 185,176. "Horizons
  below 8" was listed as not covered, but S0 has 34 four-tick environments.
  The price and family-description points above were added.

## What N2 does not show

- That the class has no room, or that it has. The portfolio closes what was
  put forward before it and fails on what was searched for after it.
- That no standard planner closes the 28, F1 to F4 or the family at the
  archived allowance. Nothing adaptive and cheap was tried.
- That the results survive a different reading of the archived price list.
  The comparison of the new charges with the archive is by analogy; the
  archive has no expectation tables.
- Anything with a passive stream, a non-uniform prior, more than two blocks,
  other attempt counts, or changing worlds. Horizons below 8 appear only as
  34 four-tick rows of S0 (all within 0.0273); every family, F1 to F4 and
  the rule family have eight ticks or more.
- Anything about a class whose rules are not disclosed to the arms.

## Independent checks

### Falsifier (project agent, 2026-12-08 UTC)

Full report: [`../falsifier_n2/REPORT.md`](../falsifier_n2/REPORT.md), saved
verbatim. Its five verdicts:

| Claim | Verdict |
|---|---|
| C1, the open-loop planners are implemented as declared | WEAKENED: every stored cost reproduces in an independent program, but one protocol sentence is wrong (Amendment 2). Headline counts unchanged |
| C2, the work charges are fair | WEAKENED (minor): no charge is below the archive's price for a comparable operation and the work count reproduces on every row; a few small operations are unmetered; memory counts entries only |
| C3, no environment or family above 0.05 beyond the 28 | **COUNTEREXAMPLE FOUND**: F1 to F4 and the family above |
| C4, the reasons for "not room" | WEAKENED: the family-mean and 0.0552 reasons hold only for the ten sets; the planner-depth reason and the reading of `R_s1_4775` hold |
| C5, the note's tables | WEAKENED: two statements too strong (corrected above); every other entry reproduces |

It did not test `analyze.py`, the `check1` mode, byte identity of the
regenerated lists beyond R, a passive stream, non-uniform priors, other
attempt counts, Lean or any holdout. Its search used one seed and a grid.

### Verifier (project agent)

Full report: [`../verifier_n2/REPORT.md`](../verifier_n2/REPORT.md), saved
verbatim; its scripts are in `../verifier_n2/scripts/`. **Replay PASS, with
one sentence of this note wrong** (since corrected). **Lean: NOT RUN.** No
theorem or candidate exists for this cycle. This is a public replay, not D1,
and not a qualification.

| Gate | Result |
|---|---|
| G1 integrity | PASS. 51 of 51 stored hashes, 15 of 15 compressed contents, the falsifier's 30 of 30; both earlier protocol hashes reproduce by cutting the file before each amendment |
| G2 build and self-test | PASS. No compiler warnings; self-test byte-identical to the stored one |
| G3 replay | PASS. Seven lists, ten result files, ten output lines and ten `check1` files byte-identical to the stored ones; same at 1, 5 and 16 threads |
| G4 headline figures by its own script | PASS. 63 table cells, 0 mismatches; 28 / 2,043 / 12,196 |
| G5 `analyze.py` as stored | PASS. `all_checks_pass` true; summary and listing byte-identical |
| G6 the falsifier's counterexamples | PASS. F1 to F4 and the 181,440-member family reproduce exactly (mean `H` 0.062431 / 0.062431 / 0.069870 / 0.069870; above 0.05 in 151,920 members) |
| G7 this note against the receipts | **FAIL on one sentence:** the E1 work figure (corrected above). Two loose statements, also corrected |

Beyond the gates it replayed the falsifier's larger-allowance and
dearer-list figures and its independent program on all ten sets; all match.

Not verified by it: when the protocol was written relative to the runs
(untracked files); the first program version and the first two analysis
versions (not stored); identity of the regenerated lists with the N1
falsifier's own (not stored; counts match); whether the planners implement
the protocol text and whether the charges are fair; the falsifier's searches
and grids (read, not rerun); anything outside the ten sets, F1 to F4 and the
one family; Lean, D1, D2, any holdout.

## Reproduce

From the repository root; every output path must be new. A `list` run takes
up to 23 seconds on 16 threads and a `check1` run up to about a minute. The family lists and the large outputs in `run1/` are
stored compressed (`.tsv.gz`); `gen_families.py` rewrites the lists, and
`families.sha256` and `run1_uncompressed.sha256` give the hashes of the
uncompressed content.

```sh
clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o /tmp/n2_portfolio audits/f4_history/causal_public/cycle_n2/n2_portfolio.cpp
```

```sh
/tmp/n2_portfolio selftest /tmp/n2_selftest.json
```

```sh
python3 -B -I audits/f4_history/causal_public/cycle_n2/gen_families.py A8 1 /tmp/A8_s1.tsv
```

```sh
/tmp/n2_portfolio list /tmp/n2_A8.tsv 16 /tmp/A8_s1.tsv
```

```sh
/tmp/n2_portfolio list /tmp/n2_E.tsv 16 audits/f4_history/causal_public/falsifier_n1/counterexample_x2.tsv
```

```sh
/tmp/n2_portfolio check1 /tmp/n2_check1_A8.json 16 /tmp/A8_s1.tsv
```

The falsifier's four counterexamples, with the same unmodified program:

```sh
/tmp/n2_portfolio list /tmp/n2_F.tsv 4 audits/f4_history/causal_public/falsifier_n2/counterexample_n2.tsv
```

Its family and independent checks (about one minute on 16 threads; the
directory must not exist):

```sh
sh audits/f4_history/causal_public/falsifier_n2/reproduce.sh /tmp/falsifier_n2_replay 16
```

The other families are B9, B10, R, C9, C10 and R2. `analyze.py` prints its
own usage; it needs the probe binaries built from
`falsifier_m1/n0_probe.cpp` with `-DPROBE_T=8` to `16`.
