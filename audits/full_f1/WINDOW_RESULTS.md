# Full F1 held-out audit result

The compiled Lean window adapter passed the preregistered learning and reset tests. On 2,048 primary action decisions it made 361 mistakes and paid 512 for feedback, for a total loss of **873**. The frozen learner that declined feedback scored **1,051**. An ordinary strict-majority learner achieved exactly **873**. An ordinary learner that kept the most recent nonmissing label achieved **709** on the identical paid stream. The window adapter improved on the frozen learner in all eight primary streams and trailed the last-delivered learner in all eight. The result supports adaptation under the tested conditions and supplies no evidence of an architectural advantage over ordinary updating. [Frozen protocol](WINDOW_PROTOCOL.md) · [Full machine-readable result](heldout_v1/summary.json)

## Held-out matrix

Each cell is total mistakes plus feedback price over eight paired streams, with two active scopes and 128 rounds per stream. Each row scored 2,048 active decisions. Protected-task errors were zero in both signed contexts in every row. The last column counts scope traces satisfying the theorem's strict honest-majority hypothesis at every full-window decision.

| Condition | Lean adapter | Ordinary majority | Last delivered | Frozen, no buy | Frozen, paid | Honest scope traces |
|---|---:|---:|---:|---:|---:|---:|
| Primary | 873 | 873 | 709 | 1,051 | 1,563 | 13/16 |
| Free | 361 | 361 | 197 | 1,051 | 1,051 | 13/16 |
| Expensive | 2,409 | 2,409 | 2,245 | 1,051 | 3,099 | 13/16 |
| Thin and delayed | 935 | 935 | 577 | 1,051 | 1,307 | 16/16 |
| Width one | 721 | 721 | 709 | 1,051 | 1,563 | 6/16 |
| Clean | 865 | 865 | 673 | 1,051 | 1,563 | 16/16 |
| All reports erased | 1,563 | 1,563 | 1,563 | 1,051 | 1,563 | 0/16 |
| Corruption shock | 1,391 | 1,391 | 1,217 | 1,051 | 1,563 | 0/16 |
| Stale reports | 1,879 | 1,879 | 1,709 | 1,051 | 1,563 | 0/16 |

In the primary condition, candidate errors by scope were 171 and 190. Its 512 paid reports included 10 erasures and 11 flipped labels. The frozen/no-buy learner made 1,051 mistakes. The last-delivered learner made 197 and paid the same 512 as the candidate. At four units per report the candidate's mistakes remained 361 and its feedback bill rose to 2,048. Under complete erasure it incurred exactly the frozen model's mistakes and the entire feedback bill. Per-stream, per-scope and per-prefix decisions, charges, raw vote windows, signed readouts, labels and masks are retained in the [trace archive](heldout_v1/traces.json.gz).

## Fresh-process and matched-model audit

The harness started 144 distinct native processes. Each started in a fresh empty directory with unrelated file descriptors closed, and each returned exit status zero. The driver streamed public arrivals one decision at a time. It retained private truths, the clock and outstanding reports externally. All 24 primary restarts and 22 public control restarts reproduced the continuous run exactly across the corresponding suffix. The primary reset suffixes included 775 action decisions that differed from the original frozen weights. Four controlled cases verified a changed signed forward decision in a new process supplied with weights alone, as well as subsequent continued learning when the separately disclosed windows were restored. Erasing the learning window changed subsequent learning on the registered public witness. [Launch receipts](heldout_v1/processes.json) · [Reset receipts](heldout_v1/reset_receipts.json)

The ordinary majority model matched every held-out candidate action and arrived window. It also matched all 704 public transition checks across both dynamic scopes, both weight values, all legal windows of widths one and three, and all four arrival symbols. The 18,432 protected-context checks across all rows yielded zero errors. At width three the candidate used three logical weight bits, including the protected bit, and up to six ternary vote slots across its two heads. The largest actual checkpoint payload used 11 ASCII bytes, including the field separators. The weight-only forward payload used three ASCII bytes. A maximum-size load command with width, command characters and line terminator used 16 wire bytes. The external scheduler held at most two pending reports simultaneously. These figures measure checkpoint representation and reported queue occupancy, not the Lean process's total heap.

The last-delivered comparator used one retained bit for each dynamic head and one unchanged protected bit, with **zero retained vote-window slots**. It had the same permitted window, purchase, price and information budgets as the candidate. Every one of its 512 primary purchases was charged. The difference in used state is part of its advantage in this comparison.

## Probability and hypothesis checks

For the registered finite iid channel, the exact probability of at least one dishonest full window over both heads in one 128-round stream is **0.1052369733**. The sum of the individual window bounds is **0.172119140625**. For a single head the exact failure probability is 0.0540808561. Across all 16 independent heads in the eight-stream panel it is 0.5891680229. The calculation tracks overlap among the 30 distinct windows per head. Direct enumeration agreed with 27 small exact cases. These numbers describe the specified synthetic channel.

In the primary realization 13 of 16 head traces satisfied the hypothesis. Across all nine rows the harness checked 9,933 qualifying prefixes and found zero violations of the paid regret inequality. Outside the hypothesis, complete erasure produced 933 exceeding prefixes, the corruption shock 978, stale feedback 1,193 and width one 49. The three unqualified primary traces had no exceeding prefixes. Deterministic controls and atypical noise outcomes remain in the denominator. [Exact arithmetic and row summaries](heldout_v1/summary.json)

## Reproduction and integrity

The custodian generated the four seed commitments at 06:53:11 UTC. The exact fixed-model protocol was frozen before evaluating held-out data. Two public dummy-key rehearsals preceded the lock. Between them the harness made the ordinary majority policy consume only its previous state and one legal arrival, with a separate source-index oracle checking equivalence. At **07:00:43.292709 UTC** the 12-input lock fixed the implementation, toolchain, fixture/scorer/driver, protocol and native executable. The four keys were released at **07:00:54.141118 UTC**. All commitments matched. The first and only held-out run finished at **07:00:55.253471 UTC**. No locked source changed in response to scores. [Input lock](WINDOW_LOCK.json) · [Seed openings](WINDOW_OPENINGS.json)

The [reproduction archive](heldout_v1/locked_reproduction.tar.gz) contains the exact locked sources and native macOS ARM64 binary, together with the lock and openings. For a portable source review, inspect its source files. For the registered executable reproduction, extract to an empty directory on a compatible host and run from that directory. The harness requires a fresh output directory and validates all input hashes.

```sh
python3 -B audits/full_f1/window_audit.py run \
  --lock audits/full_f1/WINDOW_LOCK.json \
  --openings audits/full_f1/WINDOW_OPENINGS.json \
  --out reproduction-run
```

| Artifact | SHA-256 |
|---|---|
| Fixed-model protocol | `3cff97254c0c96cda9d584718e533fd26e8865c93d09b84e3e2a3876a1823f8e` |
| Input lock | `263e3fd669f0a073076b4ef394a1685a3653d05e697f30517d15733771d36a59` |
| Seed openings | `2a16362f7965befd0d5597ada9c67ff9aef7ddf3d7ec830818d0ba3458db4526` |
| Native executable | `f9e6a2db0f430a31bd67a7d47b9ffe9a14cbabf6260b605c9850b95e63d6dfe2` |
| Result summary | `5a0f457a38896537361b50a4bd02dc51a875384609b9f4dee13423ac3f1d9f35` |
| Full traces | `ae20fda72d95b0719109825292a4339c66496f7d86d7c1297aec6a5a5b14b34f` |
| Launch receipts | `a1dde094b875309c09881a32cd01555996908868ff26b3d66dca25f5cd31d35d` |
| Reset receipts | `43dbf9060aa9d453e73916f1b856f5d17387650f50da195fcb5a72deae9e79fe` |
| Reproduction archive | `04b70e3cf40bb9b1c9c3f2b5c5cf36808b26dac5a89493ea57dafe3d731c4a98` |
