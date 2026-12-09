#!/bin/sh
# Round 4 held-out run. NOT run in round 4, and not to be run before the owner has locked the
# preregistration: every command below is refused by the runner until continual/PREREG_R4.md
# exists with its status line set to locked (see results/round4/PREREG_DRAFT.md).
#
# Run from the repo root, once, with nothing else on the machine. A held-out result file that
# exists is never replaced: the runner stops instead. If the run is interrupted, rerun only
# the commands and seeds that have no result file yet.
set -e
PY=".venv-continual/bin/python -I"
SEEDS="100 101 102 103 104 105 106 107 108 109 110 111 112 113 114 115 116 117 118 119"

# 1. The frozen variant: 1-bit inputs, 600 audit examples per task, replay rows at 99 bytes.
for B in split permuted; do
  $PY continual/run_round4.py --benchmark $B --codec b1 --audit 600 --replay-bytes 99 --seeds $SEEDS --heldout
done

# 2. Baseline (a): the unchanged round-3 arm at its dev-best audit size for claim 1, then claim 2.
$PY continual/run_round4.py --benchmark split --baseline r3 --audit 200 --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark split --baseline r3 --audit 50 --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark permuted --baseline r3 --audit 100 --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark permuted --baseline r3 --audit 50 --seeds $SEEDS --heldout

# 3. Baseline (b): lid at its dev-best declared configuration, and the extra configuration
#    that scored higher on dev (the paper's literal 200 iterations).
$PY continual/run_round4.py --benchmark split --baseline lid --lid-memory 2000 --lid-min-acc 0.80 --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark split --baseline lid --lid-memory 0 --lid-min-acc 0.65 --lid-literal --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark permuted --baseline lid --lid-memory 0 --lid-min-acc 0.90 --seeds $SEEDS --heldout
$PY continual/run_round4.py --benchmark permuted --baseline lid --lid-memory 0 --lid-min-acc 0.65 --lid-literal --seeds $SEEDS --heldout

# 4. Score. Prints the two claims separately, each with its rule and its validity check.
$PY continual/summarize_round4.py --heldout --json continual/results/round4/heldout/summary_heldout.json \
  > continual/results/round4/heldout/SUMMARY_HELDOUT.md
