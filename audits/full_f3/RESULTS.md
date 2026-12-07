# Full F3 held-out results

Across 12 independently generated source mechanisms, the native learner made 0 whole-word errors on 52 eligible target mechanisms using 128 target parity probes. The ordinary syndrome learner agreed on 52/52 terminal actions and 52/52 complete probe transcripts. The belief learner used fewer probes on 12 targets and tied on 40. The tested condition used a partition inferred from source responses and preserved in the target, with at most one factor changed. The matched comparisons leave architectural superiority open.

The official opening produced 12 distinct action partitions, 12 distinct public sources and 64 distinct warm source/target compositions among 64 tested including the two-flip stress panel (0 duplicates). The dimensions were held out jointly with their generated laws. The action groups were surjective and identified through separating contexts. The scorer kept the latent labels private from all warm processes and scored exact equality of the entire committed action word.

## Interventions and decision errors

Counts are totals over independently instantiated learners. Source probes give one Boolean response apiece. Target probes are action masks with one parity reply apiece. The Lean problem assigns each probe price zero. Interventions and binary terminal error are separate measures.

| a / k / c | Target panel | Arm | Deployments | Source probes | Target probes | Mean target probes | Max target probes | Whole-word errors |
|---|---|---|---:|---:|---:|---:|---:|---:|
| 5/2/2 | primary | native | 12 | 180 | 24 | 2.000 | 2 | 0 |
| 5/2/2 | primary | syndrome | 12 | 180 | 24 | 2.000 | 2 | 0 |
| 5/2/2 | primary | belief | 12 | 180 | 20 | 1.667 | 2 | 0 |
| 5/2/2 | primary | source_only | 12 | 180 | 0 | 0.000 | 0 | 8 |
| 5/2/2 | two_flip | native | 4 | 60 | 8 | 2.000 | 2 | 4 |
| 5/2/2 | two_flip | syndrome | 4 | 60 | 8 | 2.000 | 2 | 4 |
| 5/2/2 | two_flip | belief | 4 | 60 | 4 | 1.000 | 1 | 4 |
| 5/2/2 | two_flip | source_only | 4 | 60 | 0 | 0.000 | 0 | 4 |
| 5/2/2 | cold_all | cold_grouped | 16 | 0 | 32 | 2.000 | 2 | 0 |
| 5/2/2 | cold_all | cold_truncated | 16 | 0 | 32 | 2.000 | 2 | 0 |
| 8/3/3 | primary | native | 16 | 512 | 32 | 2.000 | 2 | 0 |
| 8/3/3 | primary | syndrome | 16 | 512 | 32 | 2.000 | 2 | 0 |
| 8/3/3 | primary | belief | 16 | 512 | 32 | 2.000 | 2 | 0 |
| 8/3/3 | primary | source_only | 16 | 512 | 0 | 0.000 | 0 | 12 |
| 8/3/3 | two_flip | native | 4 | 128 | 8 | 2.000 | 2 | 4 |
| 8/3/3 | two_flip | syndrome | 4 | 128 | 8 | 2.000 | 2 | 4 |
| 8/3/3 | two_flip | belief | 4 | 128 | 8 | 2.000 | 2 | 4 |
| 8/3/3 | two_flip | source_only | 4 | 128 | 0 | 0.000 | 0 | 4 |
| 8/3/3 | cold_all | cold_grouped | 32 | 0 | 96 | 3.000 | 3 | 0 |
| 8/3/3 | cold_all | cold_truncated | 32 | 0 | 64 | 2.000 | 2 | 16 |
| 12/5/4 | primary | native | 24 | 1440 | 72 | 3.000 | 3 | 0 |
| 12/5/4 | primary | syndrome | 24 | 1440 | 72 | 3.000 | 3 | 0 |
| 12/5/4 | primary | belief | 24 | 1440 | 64 | 2.667 | 3 | 0 |
| 12/5/4 | primary | source_only | 24 | 1440 | 0 | 0.000 | 0 | 20 |
| 12/5/4 | two_flip | native | 4 | 240 | 12 | 3.000 | 3 | 4 |
| 12/5/4 | two_flip | syndrome | 4 | 240 | 12 | 3.000 | 3 | 4 |
| 12/5/4 | two_flip | belief | 4 | 240 | 10 | 2.500 | 3 | 4 |
| 12/5/4 | two_flip | source_only | 4 | 240 | 0 | 0.000 | 0 | 4 |
| 12/5/4 | cold_all | cold_grouped | 128 | 0 | 640 | 5.000 | 5 | 0 |
| 12/5/4 | cold_all | cold_truncated | 128 | 0 | 384 | 3.000 | 3 | 96 |

## Controls and charges

Across dimensions, the native, ordinary, belief and source-only learners each paid 2,132 source probes for 52 primary deployments. Their target probe totals were 128, 128, 116 and zero. The first three recovered every target. source-only missed 40/52. Each warm arm paid 428 source probes for the two-flip panel. There the target probe counts were 28, 28, 22 and zero. All four missed all 12 targets.

The full cold learner missed 0/176 targets and paid 768 target probes. Truncation missed 112/176 and paid 480.

The evaluator executed 428 actual Boolean source calls across 12 distinct source schedules and shared their deterministic public transcripts. Each deployment's reported source charge is the full counterfactual cost of reacquiring that transcript. Cold rows receive the grouping with zero old-effect bits, probe one representative per examined group, and are tested on every possible assignment under that grouping. In the truncated arm, unexamined groups receive zero. The full and truncated cold rows use different target budgets when the number of groups exceeds the warm cap.

Different-action/same-observation checks used 480 separately recorded singleton probes on pairs of distinct actions in the same group. No-change and one-flip targets agreed on the zero mask and disagreed on a separating singleton, using 48 further control probes. In the out-of-promise two-flip panel the native learner missed 12/12 targets. This panel retains the source topology while violating the one-change premise. No arbitrary target topology or general change law was tested.

## Computation and process resources

All 608 deployments used separate subprocesses. The common per-deployment limits were 5 seconds of CPU and 5 seconds of wall time including startup. Darwin rejected the initially specified address-space limit before testing. The prospective platform amendment uses a 256 MiB per-process peak RSS acceptance check at exit. The largest measured peak was 14.78 MiB and the largest wall time was 0.0588 seconds. Interpreter startup and I/O affect these finite time measurements.

The ordinary learner looks up a public fingerprint per action. The belief learner starts from k+1 possible whole words and searches all 2^k representative subsets each round, with k at most five. The native implementation computes fingerprint ranks and representatives. Each rank evaluation has an analytic upper bound of a²+a row comparisons, each representative evaluation at most a. a row comparison uses at most c Boolean entries. The formal author's conservative whole-episode bound is (2B+1)·a·(a+1)² fingerprint equalities, allowing full catalog rebuilds at each lookup, where B is the target budget. On the executed path there are B target parities, at most B old-word parities, k distinct fingerprint rows, B transcript bits and no target-word hypothesis enumeration. Compiler sharing can reduce the work. The belief mask/parity counts below were measured.

Across the primary panel the ordinary syndrome process recorded 476 class lookups and 128 old-word parity evaluations. It enumerated zero target-word hypotheses.

| Panel | Arm | CPU s, total | Wall s, total | Peak MiB | Wire in / out bytes | Belief masks | Belief hypothesis parities | Peak active hypotheses |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| primary | native | 0.1514 | 0.2357 | 4.45 | 2274 / 1747 | — | — | — |
| primary | syndrome | 2.0239 | 2.2029 | 14.62 | 2274 / 1747 | — | — | — |
| primary | belief | 2.0069 | 2.1809 | 14.16 | 2250 / 1548 | 2384 | 8912 | 6 |
| primary | source_only | 2.0114 | 2.1844 | 14.78 | 2018 / 566 | — | — | — |
| two_flip | native | 0.0355 | 0.0551 | 4.45 | 475 / 382 | — | — | — |
| two_flip | syndrome | 0.4654 | 0.5079 | 14.12 | 475 / 382 | — | — | — |
| two_flip | belief | 0.4793 | 0.5244 | 14.77 | 463 / 313 | 400 | 1520 | 6 |
| two_flip | source_only | 0.4671 | 0.5080 | 14.17 | 419 / 128 | — | — | — |
| cold_all | cold_grouped | 6.7846 | 7.3946 | 14.41 | 5280 / 8682 | — | — | — |
| cold_all | cold_truncated | 6.8070 | 7.4114 | 14.73 | 4704 / 5783 | — | — | — |

## Reproduction

From a checkout of this workspace run the following commands, substituting its actual location for REPO. They verify the source lock, replay the completed report and check its bytes. No second official opening is required.

```sh
cd "$REPO"
python3 -c 'import hashlib,json,pathlib; r=pathlib.Path.cwd(); d=json.loads((r/"audits/full_f3/heldout_v1/lock.json").read_text()); assert all(hashlib.sha256((r/p).read_bytes()).hexdigest()==h for p,h in d.items()); print(len(d),"locked files verified")'
python3 -B audits/full_f3/review.py audits/full_f3/heldout_v1
python3 -B audits/full_f3/report.py audits/full_f3/heldout_v1 | cmp - audits/full_f3/RESULTS.md
gzip -dc audits/full_f3/heldout_v1/evidence.jsonl.gz | head -n 1
```

The official invocation used the committed raw opening in its custody location and the exclusive evidence directory.

```sh
python3 -B audits/full_f3/audit.py --heldout .lake/f3-custody/seed.bin --lock audits/full_f3/SOURCE_LOCK.json --commitment audits/full_f3/COMMITMENT.json --output audits/full_f3/heldout_v1 --confirm-after-proof
```

For a separate native reproduction on Darwin, run the following from the same repository root. It rebuilds the original raw bytes from the released opening in a new temporary directory and preserves all reproduction evidence there. Timing, process identifiers, peak RSS and their evidence hashes may vary.

```sh
python3 -B - <<'PYTHON'
import json, pathlib, subprocess, sys, tempfile
audit = pathlib.Path('audits/full_f3')
destination = pathlib.Path(tempfile.mkdtemp(prefix='full-f3-reproduction-'))
seed = destination / 'released-seed.bin'
seed.write_bytes(bytes.fromhex(json.loads((audit / 'heldout_v1/opening.json').read_text())['seed_hex']))
output = destination / 'results'
subprocess.run([sys.executable, '-B', str(audit / 'audit.py'), '--heldout', str(seed), '--lock', str(audit / 'SOURCE_LOCK.json'), '--commitment', str(audit / 'COMMITMENT.json'), '--output', str(output), '--confirm-after-proof'], check=True)
subprocess.run([sys.executable, '-B', str(audit / 'review.py'), str(output)], check=True)
print(output)
PYTHON
```

Source lock contains 22 entries. Compressed evidence SHA-256 `143781f01f574eb0ecdcc25b724dbf3591a4626d4aeebf723033062b5932d7dc`. Summary SHA-256 `928dc862d03f81b9a5fa21572857b050fb8f5936c8da0b80885005acd10c8e34`. The official evidence directory retains the released opening, commitment, source lock, per-process wire records, generated laws and decisions.
