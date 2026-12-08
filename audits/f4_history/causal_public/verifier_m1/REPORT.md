<!-- Verbatim final report of the `verifier` project agent (agent id a92c607bb659cee7a), 2026-12-07.
     Saved by the orchestrator from the session transcript. The text below is unedited
     except that one absolute home-directory path was replaced by `<repository root>`.
     The verifier wrote only to session scratch; its scripts and small logs are copied
     beside this file under scripts/ and logs/. Rerun outputs it found byte-identical to
     the stored receipts are not duplicated. -->

# Verifier report: M1 and N0 public-development replays

Scope: public development only. F4 remains OPEN; no holdout was touched. No Lean theorem is named in this task, so no `lake build` or `#print axioms` was run; that gate is NOT RUN, not a pass. I wrote only inside `/private/tmp/claude-501/s/117530240757/scratchpad/verify_m1`.

## Gate table

| Gate | Verdict | Basis |
|---|---|---|
| G1 hashes and integrity | **FAIL** on one item, all others PASS | `audits/f4_history/F4_RESUME.md` no longer has the stated hash |
| G2 small-case replay | **PASS** | rerun identical except `solve_seconds` and `ns`; independent arithmetic agrees |
| G3 roster replay and family decision | **PASS** | rerun identical except `solve_seconds`; `family_summary.json` byte-identical; both families meet the declared rule |
| G4 N0 replay | **PASS** for replay and recomputation; 2 `RESULTS.md` statements do not match | `map.json` byte-identical |
| Lean build / axiom trace | **NOT RUN** | not applicable to this task |

## G1: hashes and integrity

- **Five cycle hashes:** all match, checked at 17:54, 17:58, 18:24 and 18:30.
- **Archive:** the zip is `c2cfaea8…`, `.local-f4-m/F4_RESUME.md` is `76d18873…`, and `planner_scaled.hpp` is `23fad6c7…`; all match.
- **Extraction:** all 182 zip members equal the extracted files by SHA-256, with none missing, none extra, and `testzip` clean.
- **Control source:** `planner_scaled.hpp` differs from the archived `brdc.cpp` only on the cap line, and gives 300000 at multiplier 1.
- **Earlier cycles:** `shasum -a 256 -c` gives 3/3 OK for `cycle_k0/run1.sha256` and 2/2 OK for `cycle_k0j/run1.sha256`, exit 0 both times. These manifests cover only the `run1/` files.
- **Restart note, the failing item:** it matched `fd956a4b…` at about 17:54. Another process rewrote it at 17:56:28 during my run, and it is now:
  `adc366b158ac3bca1a8c63c7bc3704b1ee5c37787cd76baf186566e6749df4ae  audits/f4_history/F4_RESUME.md`
  The `fd956a4b…` content now sits at `audits/f4_history/snapshots/F4_RESUME_K0_K0J.md`.
- **Git:** HEAD is `b442c41`. `git diff --numstat` gives `26 0 ROADMAP.md`, and the first 1428 lines hash-equal `HEAD:ROADMAP.md`, so it is a pure append. Nothing is staged, and there are no `.codex/` or Lean entries.
- **Tree was not frozen:** `cycle_m1/receipts.sha256`, `cycle_m1/RESULTS.md`, `falsifier_m1/` and `snapshots/` appeared while I ran; all are untracked additions. `receipts.sha256` checks 261/261 OK.

## G2: small case (persistent layout 4)

The rerun exited 0. `summary.json` has 29 keys, all equal except `solve_seconds` (0.563396958 stored, 0.554972 rerun). `episodes.tsv` is byte-identical (`b4262598…`), and the harness file is identical except the `ns` column.

Recomputed from the stored `episodes.tsv` (n = 200000, exact integer sums):

| Quantity | Value |
|---|---:|
| control mean | 0.280769 |
| control standard error | 0.000606 |
| policy mean | 0.246174 |
| policy standard error | 0.000570 |
| paired difference (control − policy) | 0.034595 (s.e. 0.000694) |
| U, one-sided 97.5% upper limit | 0.281957 |
| L = `bound_normalized_by_reveal_tick["8"]` | 0.246875 |
| U − L | 0.035082 |

- Every recomputed value agrees with the stored summary to within 2.2e-13.
- The reveal-tick bounds are nondecreasing: 0.059500, 0.079500, 0.126749, 0.167239, 0.182121, 0.205249, 0.233756, 0.246875.
- The reveal-tick-1 value equals the archived 4760037/80000000 with difference 0.0.
- The policy mean is −1.2289 standard errors from L, inside the 3 s.e. limit.
- Against the archived `run_1x/decisions.tsv` rows for family 0 layout 4: 8 rows, 0 mismatches across all 52 non-`ns` columns, for both stored and rerun files.

## G3: roster (128 stationary schedules)

The rerun exited 0 in 1722 s with a peak of 35.76 GB. `roster.json` differs in 128 lines, all `solve_seconds`. `family_summary.json` is byte-identical (`b0184f80…`). All 128 per-schedule summaries and harness files are equal except `solve_seconds` and `ns`.

Declared rule in `PROTOCOL.md`: "if `U_family − L_family <= 0.05` the benchmark cannot meet a +0.05 lower limit in every family and is retired as a superiority design."

Recomputed from the stored `roster.json` alone:

| Family | mean bound L | mean control B | s.e. | U | U − L | Rule |
|---|---:|---:|---:|---:|---:|---|
| persistent | 0.270843 | 0.288405 | 0.000219 | 0.288833 | 0.017990 | met |
| transfer | 0.304969 | 0.312809 | 0.000171 | 0.313145 | 0.008176 | met |

- **Control mean below the bound:** 2 schedules. Persistent 31 has gap −0.000451 (−0.3199 s.e.), the most negative; transfer 17 has −0.000319 (−0.2456 s.e.). None is below −2 s.e.
- **Gap above 0.05:** 2 schedules, both persistent: layout 42 (0.065295, three blocks) and layout 54 (0.051297, four blocks, truncated).
- **Harness mismatches:** 0 integer mismatches and 0.0 maximum float difference in both families. My own recount against the archive over 128 × 8 rows × 52 columns also gives 0.
- **Truncation:** 40 persistent and 64 transfer schedules are truncated.

## G4: N0

The rerun exited 0 in 106 s; `map.json` is byte-identical (`7851e882…`).

- 80 environments, exactly the declared 5×2×2×2×2 crossing.
- Largest headroom is 0.015067 at `eight_distinct|price2|rel85|passive|uniform`. Two environments exceed 0.005 and none exceeds 0.05.
- `optimum` is at most every rule's value (including the reference) in all 80, with 0 strict violations.
- `L_persistent_4|price2|rel85|passive|corr` has optimum 0.246874969685, differing from M1's bound by 1.093e-13.

All 20 table cells and the other prose numbers in `cycle_n0/RESULTS.md` match. Two statements do not:

1. "where the set rule is weak (up to 0.042) the myopic rule is within 0.002". Four environments contradict it:

   | Environment | set gap | myopic gap |
   |---|---:|---:|
   | `eight_distinct\|price2\|rel95\|passive\|uniform` | 0.037427 | 0.002914 |
   | `eight_distinct\|price1\|rel95\|passive\|uniform` | 0.037274 | 0.002904 |
   | `eight_distinct\|price2\|rel85\|nopassive\|uniform` | 0.021365 | 0.014651 |
   | `eight_distinct\|price2\|rel85\|passive\|uniform` | 0.019809 | 0.015067 |

2. "already reached to within 0.015". The largest headroom is 0.0150669.

## Extra checks, outside the declared gates

- **Independent solver:** my own solver, written from the law text in `PROTOCOL.md`, reproduces all eight small-case reveal-tick bounds to within 1.2e-16, including the tick-8 bound 0.246874969684891.
- **N0 optimum:** the same solver reproduces the largest-headroom environment's optimum (0.354227121353, difference 3.5e-13). A separate enumeration reproduces `optimum` and `never` for all 40 no-passive environments to within 4.6e-13.
- **Saved tapes:** the archived `generate()` regenerates both saved `tapes.tsv` files byte-for-byte (`7fe9b3bf…`). The binary's own "192" check compares against in-memory `generate()`, not the files.
- **`cycle_m1/RESULTS.md`:** this file appeared mid-run and is not gated. Its numbers that overlap my recomputation agree. I replayed the universal-variant bound (0.245774) and the three-block cap difference (0.000015).

## Not verified

- **Protocol ordering.** The files are uncommitted, so that either protocol preceded its runs is not verifiable. By filesystem timestamps only:
  - M1 `PROTOCOL.md` is 17:22:48, the case receipt 17:25:01, and the roster 17:27–17:53.
  - The earlier scratch directory `/private/tmp/claude-501/s/117530240757/scratchpad/m1` holds a 2,000-tape smoke run of the same case (17:24:35) and exploratory three- and four-block runs before the roster started.
  - N0 `run1/map.json` was created at 17:44:50, before the M1 `family_summary.json` existed (17:53:24), although the N0 protocol says it "Runs only if M1 excludes +0.05 on the M benchmark".
- **Protocol deviation.** The M1 protocol calls for transfer only if persistent fails the rule; transfer was run regardless.
- **Earlier-cycle files outside the manifests.** The K0/K0J protocol, source and results files have no reference hash, and git cannot show edits to untracked files.
- **Mathematical validity of the bound.** Sufficiency of the statistic, the truncation argument and the class claim are not established by replay.
- **Remaining N0 values.** The optimum of 38 passive environments and all rule values other than `never` were replayed by the same binary only.
- **Coverage.** Switch family, holdout, and any Lean target were not examined.

## Commands run

From `<repository root>`, with `S=/private/tmp/claude-501/s/117530240757/scratchpad/verify_m1`:

| Command | Exit |
|---|---|
| `clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -I .local-f4-m/extracted/f4_search_diagnostic -o $S/m1_bound audits/f4_history/causal_public/cycle_m1/m1_bound.cpp` | 0, no warnings |
| `$S/m1_bound 0 4 8 200000 16 1 1 $S/case_p4` | 0 |
| `python3 -B -I audits/f4_history/causal_public/cycle_m1/run_roster.py $S/m1_bound .local-f4-m/extracted/f4_search_diagnostic $S/roster_stationary 16` | 0 |
| `clang++ -O2 -std=c++17 -ffp-contract=off -Wall -Wextra -o $S/n0_map audits/f4_history/causal_public/cycle_n0/n0_map.cpp` | 0, no warnings |
| `$S/n0_map 6 $S/map.json` | 0 |
| `shasum -a 256 -c run1.sha256` in `cycle_k0` and `cycle_k0j`; `shasum -a 256 -c receipts.sha256` in `cycle_m1` | 0, 0, 0 |
| `cmp` on `episodes.tsv`, `family_summary.json`, `map.json` (stored vs rerun) | 0, 0, 0 |
| `python3 -B -I $S/scripts/g2_check.py <stored case_p4> $S/case_p4 <archive>` | 0 |
| `python3 -B -I $S/scripts/g3_recompute.py <stored roster_stationary> <archive>` | 0 |
| `python3 -B -I $S/scripts/g3_compare.py <stored roster_stationary> $S/roster_stationary` | 0 |
| `python3 -B -I $S/scripts/g4_check.py <stored map.json> <stored case_p4/summary.json>` | 1, from the two `RESULTS.md` mismatches only |
| `python3 -B -I $S/scripts/extra_nopassive_dp.py <stored map.json>` | 0 |
| `python3 -B -I $S/scripts/extra_reveal_dp.py <stored case_p4/summary.json> 1 2 3`, then `4 5`, then `6 7 8` | 0, 0, 0 |
| `python3 -B -I $S/scripts/extra_passive_env_dp.py <stored map.json> 'eight_distinct\|price2\|rel85\|passive\|uniform'` | 0 |
| `$S/tape_regen > $S/tapes_regenerated.tsv`, then `cmp` against both saved `tapes.tsv` | 0, 0, 0 |
| `python3 -B -I audits/f4_history/causal_public/cycle_m1/build_universal_variant.py audits/f4_history/causal_public/cycle_m1/m1_bound.cpp $S/m1_universal.cpp`, compile, `$S/m1_universal 0 4 8 0 2 0 0 $S/extra_univ_p4` | 0 |
| `$S/m1_bound 0 2 8 0 4 0 0 $S/extra_t3_cap8` and `$S/m1_bound 0 2 6 0 4 0 0 $S/extra_t3_cap6` | 0, 0 |
| `git status --short`, `git diff --stat`, `git diff --numstat`, `git diff --cached --numstat` | 0 |

Rerun outputs and my scripts are in `/private/tmp/claude-501/s/117530240757/scratchpad/verify_m1` (scripts under `scripts/`). I did not edit the roadmap, any source, or any receipt.
