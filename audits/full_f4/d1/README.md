# F4.D1

The [protocol](PROTOCOL.md) defines the deterministic input grid, finite episode gates and stronger adaptive-tree oracle. [The source lock](SOURCE_LOCK.json) pins the native binary and run inputs after public rehearsal. The independent scorer uses only Python's standard library and imports no Lean code or generator policy.

Run from the repository root. The public and official opening commands create new evidence directories and refuse to overwrite earlier results. Replay reads saved inputs and outputs, rechecks their identity against the complete ordered grid, rebuilds all minimax offers and violation flags, re-evaluates the finite episode and tree bounds, and checks the saved scores.

```sh
lake -f lakefile.f4.toml --wfail build f4D1
python3 -B audits/full_f4/d1/grid.py
python3 -B audits/full_f4/d1/run.py public
python3 -B audits/full_f4/d1/run.py lock
python3 -B audits/full_f4/d1/run.py official
python3 -B audits/full_f4/d1/run.py replay
```

Each line of raw.jsonl.gz is a JSON array of seven fields: panel, panel-local case ID, catalog size, initial episode budget, list of round inputs, flattened native output, and list of independently derived violation reasons for each round. The first four native outputs are episode totals. Sixteen fields per round follow in the order named in SOURCE_LOCK.json.

The 15 round inputs are group count, public epoch, goal, fault cap, erasure cap, legal ID mask, extra within-group copies of sensor 0, five sensor symbols, latent scorer truth, packed availability tapes, and packed reply payloads. The five symbol entries use zero for missing and one/two for binary zero/one. Tapes use bit 3q+t for the availability of query q on zero-indexed attempt t, with E+1 tape positions used. Payloads store a two-bit value per query. Receipt truth and the precommitted channel enter only the external fixture, channel handler and post-action scorer. The policy receives the packet and current budget, and observes a delivered payload only after purchase. An absent purchase or absent delivery is encoded by zero in the native plus-one fields.
