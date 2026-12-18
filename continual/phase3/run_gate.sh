#!/bin/zsh
# Phase 3 gate G-R (PREREG_PHASE3_DRAFT.md, section 5): reproduce CoP2L on Split CIFAR-100,
# 10 tasks, DINO ViT-S/8, seeds 40-42, as published plus patches P0, P0b and P1 only.
# A seed whose result file exists is skipped, so the queue can be restarted after a crash.
# Usage, from the repository root, with the authors' zip in the repository root:
#   nohup caffeinate -i -s continual/phase3/run_gate.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
ZIP=${COP2L_ZIP:-$ROOT/CoP2L_paper_code-0058.zip}
CODE=$ROOT/.local-cop2l/code
VENV=$ROOT/.venv-cop2l
OUT=$ROOT/continual/results/phase3/gate
LOG=$OUT/logs
DEVICE=${DEVICE:-mps}
mkdir -p $LOG
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "gate queue started at $(git rev-parse HEAD), device $DEVICE"

# 1. isolated environment for the authors' code (their requirements.txt pins Linux CUDA
#    wheels, so only the packages their CIFAR-100 path imports are installed, at their versions)
if [[ ! -x $VENV/bin/python ]]; then
  python3.12 -m venv $VENV || { say "venv failed"; exit 1 }
  $VENV/bin/pip install -q torch==2.6.0 torchvision==0.21.0 avalanche-lib==0.6.0 numpy==2.2.2 scipy==1.15.1 \
    >> $LOG/pip.log 2>&1 || { say "pip failed"; exit 1 }
  $VENV/bin/pip freeze > $LOG/pip_freeze.txt
fi

# 2. patched code (refuses if the zip hash or any anchor differs)
if [[ ! -f $CODE/PHASE3_PATCHED ]]; then
  mkdir -p $ROOT/.local-cop2l
  $VENV/bin/python continual/phase3/patch_cop2l.py --zip $ZIP --out $CODE >> $LOG/patch.log 2>&1 || { say "patch failed"; exit 1 }
fi

# 3. three seeds, one at a time (the authors put a whole task through the encoder in one batch)
for s in 40 41 42; do
  f=$OUT/cop2l_dino_vit_$s.json
  [[ -f $f ]] && continue
  say "seed $s start"
  ( cd $CODE && /usr/bin/time -l $VENV/bin/python class_incremental_cifar100_10_tasks_benchmark.py \
      -m cop2l -r $OUT -d $DEVICE -b vit -s $s ) > $LOG/seed_$s.log 2>&1
  say "seed $s exit $?"
done
$VENV/bin/python continual/phase3/score_gate.py $OUT > $OUT/GATE_RESULT.md 2>> $LOG/score.log
say "gate queue done"
