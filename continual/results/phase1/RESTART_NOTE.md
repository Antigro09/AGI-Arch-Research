# Phase 1 restart note

Written 2026-12-10. Branch `claude/project-thread-1kd3lg`, stacked on Phase 0
(`claude/project-thread-g15dqr`, PR 4). Worktree on the Mac: `../AGI-phase1` (the shared
`AGI` checkout belongs to the Phase 0 thread; do not switch branches there).

## State (updated 2026-12-10, 16:45 EST)

- **Gate G0: PASS.** `continual/results/phase1/G0_RESULT.md`. DER++ 36.48 / 51.93 and
  ER-ACE 38.28 / 50.41 at buffers 500 / 2000 (3-seed means; published 38.25 / 53.63 and
  38.75 / 49.72). DER++ is systematically about 1.7 low; not diagnosed.
- **The authors' `lid` code reproduces its paper**: `results/phase1/external_psmu/NOTES.md`.
- CIFAR-100 archive is at `continual/data/CIFAR100/` (checksums in `data_c100.py`).
- Tests: `python -m pytest -q continual/tests/test_phase1.py`, 26 passed.
- **Not written:** the audited arms (track A), the frozen-encoder runner (track B).
- `PREREG_PHASE1_DRAFT.md` is a draft. Not locked. Anthony reviews before any lock; his
  blanket approval of Phase 1 (2026-12-10) did not say he had reviewed it, so it was not
  treated as a review.

## Unresolved gates

1. Anthony's decisions on section 9 of the draft (encoder, whether track A is a claim,
   tolerances), then the lock.
2. Optional: one Mammoth DER++ run on this machine to explain the 1.7-point gap.

## Next command

Reproduce the score: `python continual/phase1/score_g0.py`. Rerun the gate from scratch:
`caffeinate -i -s continual/phase1/run_g0.sh 3` (about 8 hours; skips existing JSONs).
Next work: write the track A audited arms and run them on dev seeds with `--role dev`.

## 2026-12-12 01:25 EST: confirmatory stage started

- Revision: ec5520f (lock commit; `continual/phase1/PREREG_PHASE1.md`, STATUS: LOCKED, locked under Anthony's delegation without his review).
- Tests before the lock: `python -m pytest -q continual/tests/test_phase1.py`, 32 passed.
- Running: `nohup caffeinate -i -s continual/phase1/run_confirmatory.sh > /dev/null 2>&1 &` from the worktree root.
- Outputs: `continual/results/phase1/trackB_confirmatory/`, `continual/results/phase1/confirmatory/`, logs in `continual/results/phase1/logs/confirmatory/` (`queue.log` has the stage markers).
- Verified so far: nothing. No confirmatory number has been looked at.
- Unresolved gates: claims B, B-control, A (PREREG_PHASE1.md section 4).
- If the queue dies: run the same command again; cells with a result file are skipped; report any restart.
- Next command after the queue ends: `cat continual/results/phase1/CONFIRMATORY_RESULT.md`, then commit results and report each part.
