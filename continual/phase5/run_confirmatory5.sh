#!/bin/zsh
# Phase 5 confirmatory queue (PREREG_PHASE5.md, section 7): seeds 700-719, all four arms, CPU.
# Only allowed after PREREG_PHASE5.md is marked STATUS: LOCKED. A result that exists is skipped, so the
# queue can be restarted. From the repo root, after setup5.sh:
#   nohup caffeinate -i -s continual/phase5/run_confirmatory5.sh > /dev/null 2>&1 &
cd "$(dirname "$0")/../.." || exit 1
grep -q "^STATUS: LOCKED" continual/phase5/PREREG_PHASE5.md 2>/dev/null || { echo "not locked"; exit 1 }
ROOT=$PWD
OUT=$ROOT/continual/results/phase5/confirmatory
LOG=$OUT/logs
mkdir -p $LOG
VPY=$ROOT/.venv-psmu/bin/python
REPO=$ROOT/.local-psmu/repo
say() { echo "$(date '+%F %T') $*" >> $LOG/queue.log }
say "confirmatory queue started at $(git rev-parse HEAD)"
cd $ROOT/.local-psmu/run
{
  for s in {700..719}; do echo "P2 $s"; done          # longest first
  for s in {700..719}; do echo "P1 $s"; echo "U $s"; echo "Ubox $s"; done
} | xargs -P ${WORKERS:-4} -L 1 zsh -c '
  case $1 in
    P1|P2) cmd=('$VPY' '$ROOT'/continual/phase5/run_psmu5.py --arm $1) ;;
    U)     cmd=('$VPY' '$ROOT'/continual/phase5/run_ours5.py --budget 1570000) ;;
    Ubox)  cmd=('$VPY' '$ROOT'/continual/phase5/run_ours5.py --budget box) ;;
  esac
  OMP_NUM_THREADS=2 $cmd --repo '$REPO' --seed $2 --out '$OUT' --threads 2 > '$LOG'/${1}_s${2}.log 2>&1
  echo "$(date "+%F %T") $1 seed $2 exit $?"' _ >> $LOG/queue.log
cd $ROOT
$VPY continual/phase5/score5.py --res $OUT --confirmatory --lock continual/phase5/PREREG_PHASE5.md > $OUT/CONFIRMATORY_RESULT.json 2>> $LOG/score.log
say "confirmatory done; verdict in CONFIRMATORY_RESULT.json"
