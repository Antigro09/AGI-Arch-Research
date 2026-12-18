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
DEVICE=${DEVICE:-cpu}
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

# 3. three seeds. The authors' script rewrites its result file after every task, so a file
#    counts as done only when it holds the final task's bound log. On the CPU the seeds run side
#    by side (DEVICE=mps trained at chance on 2026-12-18; see logs/queue.log), on mps one at a time.
done_file() { [[ -f $1 ]] && grep -q '"task_9_p1"' $1 }
run_seed() {
  local s=$1
  f=$OUT/cop2l_dino_vit_$s.json
  done_file $f && return
  [[ -f $f ]] && mv $f $OUT/logs/partial_cop2l_dino_vit_${s}_$(date +%s).json
  say "seed $s start"
  ( cd $CODE && OMP_NUM_THREADS=${OMP_NUM_THREADS:-5} /usr/bin/time -l $VENV/bin/python class_incremental_cifar100_10_tasks_benchmark.py \
      -m cop2l -r $OUT -d $DEVICE -b vit -s $s ) > $LOG/seed_${s}_$DEVICE.log 2>&1
  say "seed $s exit $?"
}
if [[ $DEVICE == cpu ]]; then
  for s in 40 41 42; do run_seed $s & done
  wait
else
  for s in 40 41 42; do run_seed $s; done
fi
$VENV/bin/python continual/phase3/score_gate.py $OUT > $OUT/GATE_RESULT.md 2>> $LOG/score.log
say "gate queue done"
