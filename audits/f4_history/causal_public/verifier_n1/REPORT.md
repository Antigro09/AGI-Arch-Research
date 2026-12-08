<!-- Verbatim final report of the `verifier` project agent on N1, 2026-12-07.
     Saved by the orchestrator from the session transcript. Unedited except that 4 absolute
     repository-root paths were made repo-relative or replaced by `<repository root>`.
     Session-scratch paths (/private/tmp/...) are temporary. Its two scripts are copied to scripts/. -->

**Verdict: PASS for the N1 public-development replay (G1–G4), with caveats below. This is not a pass of any F4 gate, and the Lean gate was NOT RUN.** I changed nothing in the repository; everything I wrote is under `/private/tmp/claude-501/s/117530240757/scratchpad/verify_n1`.

The caveats that matter most:
- Under the decision rule as written, 31 environments stay shortlisted at multiplier 1; "all but one" holds only for the post-hoc control.
- "Can only lower H" is false per control (row 1516).
- The order-of-events claims are consistent with file times but cannot be established.
- `RESULTS.md` appeared during this replay and is not receipted.

## Gates

| Gate | Status | Evidence |
|---|---|---|
| G1 Integrity | PASS | `shasum -a 256 -c receipts.sha256` exit 0, 15/15 OK (start, middle and end of the replay). `PROTOCOL.md` = `250ac1ab…`, `n1_capped.cpp` = `b1b969d0…`, both equal to the last entries of `SOURCE_HISTORY.txt`. Extractor output `cmp` 0 against `shortlist.tsv` (`170938e1…`) and its stdout `cmp` 0 against `shortlist_extract.log`. HEAD `b442c41`; `git status --short` shows only ` M ROADMAP.md` tracked; nothing staged; nothing under `.codex/` or any Lean file changed or untracked. |
| G2 Replay | PASS | Compile exit 0 with an empty warning log under `-Wall -Wextra` (Apple clang 21.0.0). All five runs exit 0 with empty stderr. Differences listed below. |
| G3 Recomputation | PASS | All of (a)–(e) reproduced from the stored rows with my own script. |
| G4 Independent check | PASS | Row 109: optimum and the named policy both equal 349/5000 = 0.0698 exactly. |
| Lean (`lake build`, placeholders, `#print axioms`) | NOT RUN | No Lean target in this task; no theorem named, so no axiom trace exists. |
| F4 superiority / quality / coverage thresholds, matched resources, holdout | NOT RUN | Not exercised. The program applies 0.05 and 295,000 as constants; I saw no threshold change. |

## G2: what differs

- **run3:** `declared_tiebreak.json` and `shortlist_tiebreak_result.json` are byte-identical to my outputs (`d5852b10…`, `f5231d09…`).
- **calibrate.json, run1/declared.json, run2/shortlist_result.json:** each differs from my output by exactly one inserted line 3, ` "post_hoc_tie_break_control":false,` (`diff` shows `2a3`, exit 1). Nothing else differs.
- **Stdout:** run3's two files are identical to mine. `run1/declared_stdout.txt` and `run2/list_stdout.txt` each carry one extra trailing shell `time` line; the run2 one names the binary `n1_capped_v4`.

## G3: recomputed numbers

**(a) Declared control (run2).** 1,526 environments, 25 passive, 0 check failures. 31 rows have H_x1 > 0.05 and 47 exceed 0.02; none has H_x2 > 0.05. Largest H_x1 is 0.116861580859 (row 1525); largest H_x2 is 0.0114478066402 (row 1522). The 31 rows are 108–117, 160–169, 198–207 and 1525.

**(b) Tie-break control (run3).**
- One row has H_x1 > 0.05: row 1525, with H_x1 0.116861580859, H_x2 0.000174963866813 and simple_rule_headroom 0.0528901277344. Its cost_x1 is 0.375, equal to cost_never, so the control never buys there.
- 18 rows exceed 0.02; largest H_x2 is 0.0114478066402.
- Mean H_x1 is 0.001119. The 99th percentile is 0.02296 nearest-rank and 0.02292 interpolated.

**(c) Cases A–D (run1).**
- H at x1: A 0.00692010, B 0.00544588, C 0.00197583 with upper limit 0.0020844, D −3.7e-13.
- Unlimited minus reference: 4.4e-13 (A), 4.4e-13 (B), 3.7e-13 in absolute value (D).
- Case C: wait-on-ties z = −0.747 against 0.425104732212; never-buy z = −0.971 against 0.499863993033.
- The four reference optima equal the PROTOCOL table.

**(d) Work.** Largest x1 work is 292,686 (run2) and 292,902 (run3), both ≤ 295,000. Largest x2 work is 579,020 and 586,460, both ≤ 590,000. No row is over in either run.

**(e) Row arithmetic.** Largest |stored H − recomputed H| is 5e-13 over all 3,052 rows, using +1.959964·se on passive rows. Every row's `optimum`, `best_simple_rule`, headroom, scan, T, price, rel, erase, passive and schedule equal `shortlist.tsv` exactly.

**Results-note figures.** I checked every figure in `RESULTS.md` as it stood at sha256 `ea9d03ee…` against the stored rows and all matched: 1,495 within 0.05, 1,209 at the optimum, two rows above 0.001 at 2x (1516 and 1522), headroom 0.0500–0.0758 with mean 0.0557, and the 30 tie rows at 0.050625 or 0.060025. Its run2 99th percentile of 0.0600 is the nearest-rank value; interpolated it is 0.0577.

## G4: row 109

Script: `/private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/scripts/g4.py`. It uses exact rationals, direct Bayes over the 16 worlds, and no code from `n1_capped.cpp`.

- **(i) Exact optimum:** 349/5000 = 0.0698, by backward induction over every information state and admissible choice.
- **(ii) Named policy** (b, c at tick 0; a, d at tick 1; Bayes action): 349/5000 = 0.0698, by literal enumeration of 16 worlds × 16 report vectors.
- Both equal the stored optimum 0.0698 to the digits stored; never-buy is 1/2, as stored.
- **Reversed order** (a, d first, then b, c): 5193/40000 = 0.129825, an excess of 2401/40000 = 0.060025. That is exactly the stored run2 `cost_x1` and `H_x1`, and also the stored simple-rule headroom.

**Implication.** The run2 figure for this row is an order-of-ties effect, not a limit of planning within the allowance. The run3 `cost_x1` of 0.0698 is the true optimum. My check does not verify the recorded work for that row (157,752 in run2, 165,192 in run3).

## Order of events

**What the file times show** (all 2026-12-07):

| Time | Event |
|---|---|
| 19:01:26 | `PROTOCOL.md` created (last written 19:09:43) |
| 19:02:46 | `n1_capped.cpp` created (last written 19:09:43) |
| 19:05:08 | `calibrate.json` |
| 19:05:10 | `declared.json` |
| 19:06:30 | `shortlist.tsv` |
| 19:08:10 | run2 result |
| 19:10:10, 19:10:14 | run3 results |
| 19:10:56 | `SOURCE_HISTORY.txt`, `receipts.sha256` and all four `*_stdout.txt` |

**Prefix check.** The three earlier protocol hashes are exactly the SHA-256 of the prefixes of the final `PROTOCOL.md` ending just before each `## Amendment` heading (6,439, 8,222 and 10,250 bytes). The append-only claim is internally consistent.

**Corroboration outside the repository.** The orchestrator's scratch directory `/private/tmp/claude-501/s/117530240757/scratchpad/n1` is not receipted and not durable, but it holds:
- `protocol_before_any_run.sha256` (19:03:25) with `43577fb0…`.
- `cal1.json` (19:03:30), the first calibration: `all_checks_pass` false, z = 8.53 and 12.36, no wait-on-ties rows.
- `source_before_declared_run.sha256` (19:05:08) with `2fe04df4…` and `3d81a76b…`, two seconds before `declared.json`.
- `source_before_list_run.sha256` (19:08:07) with `f99d1c0e…`, `b9e894ad…`, `170938e1…` and `6a14b1a9…`.
- Regenerated outputs `cal2`, `cal_v2..v4` and `dec_v2..v4`, byte-identical to the stored files; the `v5` regenerations are byte-identical to my replay.

**What cannot be established.**
- Nothing is committed, so there is no commit or external time anchor; file times are local and settable.
- `PROTOCOL.md` records only its last write.
- For Amendment 2, the scratch hash file was appended to, so I cannot tell whether `b9e894ad…` was recorded before the first (aborted) list attempt with the 19:07:20 build.
- The earlier sources (`3d81a76b`, `709ca0de`, `f99d1c0e`, `6a14b1a9`, and the unrecorded first) are not kept. I cannot confirm their hashes, that the first list attempt produced no output, or that A–D were not run before Amendment 1.
- I did not execute the scratch binaries.

## Contradictions and discrepancies with the decision rule as written

1. **31, not 1.** Under Amendment 2 with the declared control, 31 environments stay shortlisted at multiplier 1. The JSON labels run3 correctly (`"post_hoc_tie_break_control": true`). However, `F4_RESUME.md` line 73 ("a standard planner closes all but one at the archived allowance") and the `RESULTS.md` title and "Reading" state the post-hoc outcome as the rule's outcome.
2. **"It can only lower H" is false per control.** On row 1516, H_x1 is 0.00102878 in run2 (depth 3, work 292,686) and 0.04569846 in run3 (depth 2). The tie-break surcharge pushes the depth-3 solve to 300,126, above 295,000. The same sentence appears in Amendment 3 as "can only remove apparent room". It holds only for the per-row minimum over both controls, which leaves row 1525 above 0.05 and 17 rows above 0.02.
3. **Row 1525 stays above 0.05 either way.** min(H_x1, simple-rule headroom) = 0.0529.
4. **Vacuous checks on passive rows.** All 25 have `checks_pass: true` with `cost_unlimited: -1` and `cost_never: -1`. "0 check failures" covers 1,501 rows.
5. **Passive optima are largely untested.** Only case C (row 36) has its passive optimum cross-checked statistically. Row 39's upper limit is −3.04e-05 (z = −2.32 below the scan optimum), which is plausible as chance across 25 rows.
6. **No multiplier-4 values** for shortlisted rows in list mode; the original rule says H at 2 and 4 is reported beside them.
7. **Reporting commitments.** Amendment 2 promises the rows above 0.05 "listed in full" and every environment above 0.02; `RESULTS.md` gives counts and patterns, and the rows are only in the JSON.
8. **Late pricing.** Prices for conjunctions of 1, 3 or 4 bits were added after the declared run, although the protocol says the price list is not changed. Five rows use them (1516, 1519, 1520, 1521, 1522). Rows 1516 and 1522 sit at 292,686 and 285,462 of 295,000 in run2, so their depth-3 fit depends on that later choice.

## Files changed during this replay (not by me)

My replay began at 19:11:23. After that, three files were written:
- `audits/f4_history/causal_public/cycle_n1/RESULTS.md` was created at 19:12:27. It is not in `receipts.sha256` and contains the literal `INDEPENDENT_CHECKS_PLACEHOLDER`.
- `audits/f4_history/F4_RESUME.md` (19:13:05) contains `N1_CHECKS_PLACEHOLDER`.
- `ROADMAP.md` (19:13:18). Its uncommitted diff names N1 only in a section heading, with no N1 status row.

## Not verified

- Lean gate and every F4 gate.
- That 295,000 / 5,000 / 32,768 and the price list match the archived `planner_scaled.hpp` and `run_1x/resource.txt`; I did not open them.
- That the work meter counts everything a real agent would do. I only confirmed the coded charges match the protocol table.
- Memory fit on the 1,526 rows: no bytes field is stored. From reading the source, the program's own formula cannot exceed 21,549 bytes at depth 4; this is my derivation, not a measurement.
- Planner costs and scan optima for rows other than 109, beyond replay and arithmetic.
- The 16 scan inputs under `falsifier_m1/n0_probe_runs`: no manifest pins them. Their combined digest today is `ee2b2d0f…`. `n0_counterexamples.json` does match the hash in the protocol.
- That each reference value is attached to the named environment. I confirmed only that the strings occur in `n0_counterexamples.json` and `cycle_n0/run1/map.json`.
- Thread counts other than 8; Monte Carlo with independent seeds.
- The order-of-events claims above.

## Commands and exit codes

Run from `<repository root>`. `C` stands for `audits/f4_history/causal_public/cycle_n1`.

| Command | Exit |
|---|---|
| `mkdir -p /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/bin /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/out` | 0 |
| `git rev-parse HEAD`; `git status --short`; `git diff --cached --name-only`; `git diff --name-only` (start and end) | 0 |
| `(cd C && shasum -a 256 -c receipts.sha256)` (three times) | 0 |
| `shasum -a 256 C/PROTOCOL.md C/n1_capped.cpp audits/f4_history/causal_public/falsifier_m1/n0_counterexamples.json` | 0 |
| `clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/bin/n1_capped C/n1_capped.cpp` | 0, no warnings |
| `/private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/bin/n1_capped calibrate /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/out/calibrate.json 8` | 0 |
| `… n1_capped declared /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/out/declared.json 8` | 0 |
| `… n1_capped list /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/out/list.json 8 C/shortlist.tsv` | 0 |
| `… n1_capped declared_tiebreak /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/out/declared_tiebreak.json 8` | 0 |
| `… n1_capped list_tiebreak /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/out/list_tiebreak.json 8 C/shortlist.tsv` | 0 |
| `python3 -B -I C/extract_shortlist.py audits/f4_history/causal_public/falsifier_m1/n0_probe_runs /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/out/shortlist.tsv` | 0 |
| `cmp` of my run3 outputs, `shortlist.tsv` and extractor stdout against the stored files (4) | 0 each |
| `diff` stored vs mine: `calibrate.json`, `run1/declared.json`, `run2/shortlist_result.json` | 1 each (the one added line) |
| `diff` stored vs my stdout: run1, run2 | 1 each (trailing `time` line) |
| `diff` stored vs my stdout: run3 (2) | 0 each |
| `python3 -B -I /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/scripts/g3.py C` | 0 |
| `python3 -B -I /private/tmp/claude-501/s/117530240757/scratchpad/verify_n1/scripts/g4.py` | 0 |
| Inline `python3 -B -I -` scripts (row inspection, prefix hashes, results-note figures) | 0 |
| `cmp -s` of 15 orchestrator-scratch files against stored files or my replay | 0 each |
| `shasum -a 256 -c` on `falsifier_m1/receipts_check.py` and `receipts_check.txt` | 1 each — my mistake: these are not checksum manifests, so the result has no integrity meaning |

Also run, exit codes not captured: `stat`, `find`, `ls`, `date`, `sed -n`, `git diff HEAD -- ROADMAP.md`, `git status --short --untracked-files=all -- .codex '*.lean' 'lakefile*' lean-toolchain lake-manifest.json`, and `grep` for reference values. One `grep` over `cycle_n0/*.json` failed on a zsh glob with no matches and was redone with `grep -rl -F`. `GIT_OPTIONAL_LOCKS=0` was set for the later git calls; `.git/index` mtime is still 16:06:09.
