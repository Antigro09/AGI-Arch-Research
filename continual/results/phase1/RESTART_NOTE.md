# Phase 1 restart note

Written 2026-12-10. Branch `claude/project-thread-1kd3lg`, stacked on Phase 0
(`claude/project-thread-g15dqr`, PR 4). Worktree on the Mac: `../AGI-phase1` (the shared
`AGI` checkout belongs to the Phase 0 thread; do not switch branches there).

## State

- Harness, baselines, byte ledger, quantised-feature representation and 26 tests are
  written: `continual/phase1/`, `continual/tests/test_phase1.py`.
- **Verified:** `python -m pytest -q continual/tests/test_phase1.py` gives 26 passed
  (torch 2.15.0, Python 3.12.14, M5 Max, CPU and MPS smoke runs on synthetic pixels).
- **Not done, no evidence yet:** no run on CIFAR-100. The archive is not on disk.
  The frozen-encoder runner (track B) is not written; only its representation and
  quantiser are. The audited arms are not written.
- `PREREG_PHASE1_DRAFT.md` is a draft. Not locked. Anthony reviews before any lock.

## Unresolved gates

1. Anthony's go-ahead to download CIFAR-100 (binary archive, MD5
   `03b5dce01913d631647c71ecec9e9cb8` from the CIFAR page) and, later, an encoder.
2. Gate G0: DER++ and ER-ACE within 2.0 points of X-DER Table I (see `phase1/README.md`).
3. Anthony's go-ahead to clone and run `leoelm/ProvablySafeModelUpdates` and Mammoth.
4. The open decisions in section 9 of the draft.

## Next command (after the archive is at continual/data/CIFAR100/)

```bash
cd ../AGI-phase1 && source .venv-continual/bin/activate
python continual/phase1/run.py --method derpp --buffer 500 --seed 0 --role protocol
```

Output: `continual/results/phase1/protocol/derpp_m500_s0.json`. Expected about 55 minutes
on MPS (estimated from synthetic-data timing, not measured). Published target 38.25.
On first load, record the archive's size and SHA-256 in `data_c100.py`.
