#!/bin/zsh
# Phase 4 uncached spot check (PREREG_PHASE4_DRAFT.md, section 5; reported, not gating):
# the authors' Tiny ImageNet script with P0-T, P0b and P1, seed 60, CPU, at low priority.
# Avalanche reads ~/.avalanche/data/tinyimagenet; the pinned Phase 2 archive is copied there
# (torchvision's download_url skips the download when the MD5 matches). From the repo root:
#   nohup caffeinate -i -s continual/phase4/run_spot4.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
CODE=$ROOT/.local-cop2l-tiny/code
VPY=$ROOT/.venv-cop2l/bin/python
OUT=$ROOT/continual/results/phase4/spot
mkdir -p $OUT/logs
say() { echo "$(date '+%F %T') $*" >> $OUT/logs/queue.log }
[[ -f $CODE/PHASE4_PATCHED ]] || { say "no patched code; run run_dev4.sh first"; exit 1 }
AV=$HOME/.avalanche/data/tinyimagenet
mkdir -p $AV
if [[ ! -f $AV/tiny-imagenet-200.zip ]]; then
  $VPY -c "import sys; sys.path.insert(0, 'continual/phase2'); import data_tiny; print(data_tiny.check_archive('continual/data/TinyImageNet/tiny-imagenet-200.zip'))" \
    >> $OUT/logs/queue.log 2>&1 || { say "archive check failed"; exit 1 }
  cp continual/data/TinyImageNet/tiny-imagenet-200.zip $AV/
fi
f=$OUT/cop2l_dino_vit_60.json
grep -qs '"task_39_p1"' $f && { say "spot already done"; exit 0 }
[[ -f $f ]] && mv $f $OUT/logs/partial_cop2l_dino_vit_60_$(date +%s).json
say "spot seed 60 start at $(git rev-parse HEAD)"
( cd $CODE && OMP_NUM_THREADS=${OMP_NUM_THREADS:-8} nice -n 19 /usr/bin/time -l $VPY class_incremental_tinyimagenet_40_tasks_benchmark.py \
    -m cop2l -r $OUT -d cpu -b vit -s 60 ) > $OUT/logs/seed_60_cpu.log 2>&1
say "spot seed 60 exit $?"
$VPY continual/phase4/score4.py spot --code $CODE > $OUT/SPOT_RESULT.md 2>> $OUT/logs/score.log
say "spot done"
