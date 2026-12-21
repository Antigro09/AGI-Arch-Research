#!/bin/zsh
# Phase 5 dev queue (PREREG_PHASE5_DRAFT.md, section 5): seeds 70-74, all four arms, CPU.
# Only allowed once the draft is approved for dev. A result that exists is skipped, so the
# queue can be restarted. From the repo root, after setup5.sh:
#   nohup caffeinate -i -s continual/phase5/run_dev5.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
ROOT=$PWD
OUT=$ROOT/continual/results/phase5/dev
LOG=$OUT/logs
mkdir -p $LOG
VPY=$ROOT/.venv-psmu/bin/python
REPO=$ROOT/.local-psmu/repo
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "dev queue started at $(git rev-parse HEAD)"
cd $ROOT/.local-psmu/run
{
  for s in 70 71 72 73 74; do echo "P2 $s"; done          # longest first
  for s in 70 71 72 73 74; do echo "P1 $s"; echo "U $s"; echo "Ubox $s"; done
} | xargs -P ${WORKERS:-4} -L 1 zsh -c '
  case $1 in
    P1|P2) cmd=('$VPY' '$ROOT'/continual/phase5/run_psmu5.py --arm $1) ;;
    U)     cmd=('$VPY' '$ROOT'/continual/phase5/run_ours5.py --budget 1570000) ;;
    Ubox)  cmd=('$VPY' '$ROOT'/continual/phase5/run_ours5.py --budget box) ;;
  esac
  OMP_NUM_THREADS=2 $cmd --repo '$REPO' --seed $2 --out '$OUT' --threads 2 > '$LOG'/${1}_s${2}.log 2>&1
  echo "$(date "+%F %T") $1 seed $2 exit $?"' _ >> $LOG/queue.log
cd $ROOT
$VPY continual/phase5/score5.py --res $OUT --dev > $OUT/DEV_SUMMARY.json 2>> $LOG/score.log
say "dev done; thresholds in DEV_SUMMARY.json"
