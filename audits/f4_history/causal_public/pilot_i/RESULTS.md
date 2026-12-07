# Pilot I: nonlinear-rule inference did not qualify

**Public development only. CG1 qualification OPEN; CG2 UNMET; CG3–CG5 gated;
F4 OPEN; F5 gated.** No confirmatory data were opened. All historical results,
thresholds and immutable locks are preserved.

The [prospective protocol](../PUBLIC_PROTOCOL_I_JUNTA.md) was committed as
`1cd645e77c0ae2c424b0195c912f6fcea3403f50` before the scored screen. A Boolean
mechanism has three unknown parents among 64 actuator coordinates and an unknown
eight-bit response table. All methods know the same uniform prior over all
41,664 parent sets and 256 tables per set. This is parameter/structure discovery
within a disclosed grammar, not discovery of an unconstrained new grammar.

## Public results

The corrected v2 screen contains 6,144 scored rows in 384 arm episodes. Each
family uses eight independent seed clusters, crossed with four observation modes
and four arms. The modes and repeated decisions are not additional independent
samples. Persistent and transfer deliberately preserve the same semantic law;
their coordinate presentation differs. Seed draws are paired across families.

| Family | Exact-control cost | Candidate cost | Cost benefit | Candidate quality | Candidate coverage |
|---|---:|---:|---:|---:|---:|
| Persistent | 0.08828125 | 0.08828125 | 0 | 0.95703125 | 1 |
| Transfer | 0.08828125 | 0.08828125 | 0 | 0.95703125 | 1 |
| Unannounced switch | 0.29218750 | 0.28046875 | +0.01171875 | 0.76953125 | 1 |

The candidate is an incremental conflict/hitting-set search. The conventional
reference enumerates parent sets and exactly integrates compatible response
tables. Their shared acquisition strategy can purchase two probes immediately.
The corrected switch model integrates the same five possible switch times and
independent mechanism redraws for both arms; it receives no true switch flag.

Every primary point benefit misses +0.05. The switch difference is confined to
one of eight seed clusters: the conventional implementation exhausts its declared
inference counter and waits on 20 terminal decisions, whereas the candidate
commits on those decisions (16 correct, four incorrect). This is not evidence of
a superior causal posterior. When both fits complete, both algorithms integrate
the same prior and likelihood, and their posterior decisions agree. The
independent vectorized exact implementation is an additional strong conventional
counterstrategy. The preliminary counter omits some costs, so no equal-total-
compute claim is made.

Nonnegative total cost provides a valid zero floor. Thus stationary headroom is
at most 0.08828125 on this public sample, which exceeds +0.05 as a loose ceiling.
The observed candidate gain is nevertheless zero. Headroom is not qualification.
No simultaneous confidence-limit pass is asserted for these exploratory data.

## Independent checks

The independent replay regenerates all 6,144 decisions, 1,080 paid attempts and
2,160 charged units; checks 1,308 erased wrapper rows, 6,192 dependent copies and
48 stale replay packets; and independently integrates every one of the 3,052
complete unmasked terminal posteriors. Maximum posterior discrepancy is
`1.1102230246251565e-16`. It separately checks the 20 censored waits and 3,072
masked/no-probe prior decisions. All masked acquisition schedules pay exactly
the candidate's charges. See [independent replay](independent_replay_v2.json)
and [independent audit scope](AUDIT.md).

The separate six-coordinate reference enumerates all 5,120 complete models on
100 legal histories and 64 targets per history. Both executed inference methods
match every posterior, support count and model count. Independent exhaustive
partial-table checks and contradiction/reset regressions also pass. These are
public numerical/regression checks, not native Lean D1 or CG3 proof results.

The replay verifies observations, histories, terminal posteriors, actions,
charges and scores. It does not independently reoptimize acquisition or verify
the original implementation's operation counter. The simulator has adaptive
history and budget evolution but no physical probe-motion model. Full original
control portability, source conflict/noise, hidden source identity, total memory
and compute matching remain qualification obligations.

## Preserved implementation corrections

The executed [v1 source](junta_screen_v1.py) and its complete
[stationary rows](v1_stationary/decisions.jsonl) are retained. V1 passed a `world`
object to its posterior object, although the inference code only accessed family
and dimension; censored terminal posteriors guessed instead of waiting; and its
output routine could overwrite an existing directory. This version is not
qualified evidence for a positive claim. It generated 3,072 rows, counted
separately from v2 and not as independent replication.

The [complete corrected v2 source](junta_screen_v2.py) restricts the policy
configuration to family and dimension, makes censored decisions explicit waits,
adds a genuine no-probe arm, rejects conflicting duplicate identities, and
refuses a nonempty output directory. Both versions and source hashes are
preserved; the correction is not hidden. The v2 exact switch mixture supersedes
the preliminary diagnostic-only suffix-reset idea recorded in the protocol.

The first independent replay invocation had a generator argument-order error
and failed before checking rows. The replay was corrected; no pilot data were
changed. That correction is recorded in its result.

## Reproduction

All files are complete ordinary text files. No ZIP or compressed evidence is
needed. From the repository root, with Python and NumPy available:

```sh
python3 audits/f4_history/causal_public/pilot_i/junta_screen_v2.py fixture audits/f4_history/causal_public/pilot_i/small_fixtures.json
python3 audits/f4_history/causal_public/pilot_i/junta_screen_v2.py screen --out /tmp/f4-i-new-public-run --seeds 8
python3 audits/f4_history/causal_public/pilot_i/junta_replay.py /tmp/f4-i-new-public-run --source audits/f4_history/causal_public/pilot_i/junta_screen_v2.py --out /tmp/f4-i-new-public-replay.json
```

Use a new output directory and a new replay output file. The
[stored receipts](v2_public/summary.json) retain
the full parameters, costs, operation counts and timing for this execution.

## Decision

Reject I as a superiority design under the tested implementations and declared
public data. Do not scale it merely because the candidate search runs faster.
There is no qualifying method to send to CG3. Continue with a distinct,
prospectively described public method if research continues; do not open D2 or
start F5.
