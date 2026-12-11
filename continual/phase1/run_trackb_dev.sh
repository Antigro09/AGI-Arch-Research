#!/bin/zsh
# Track B dev grid: dev seeds 10-12, dev validation split only. The audit pool and the test
# file are not read. Usage: run_trackb_dev.sh <encoder> [workers]
cd "$(dirname "$0")/../.." || exit 1
source .venv-continual/bin/activate
ENC=${1:-imagenet}; W=${2:-10}
OUT=continual/results/phase1
mkdir -p $OUT/logs
{
for s in 10 11 12; do for B in 384125 1536500 6146000; do
  for m in ncm er_ace er derpp; do for q in fp32 int8 int4 bit1; do
    echo "$m $q $B 0 code $s"
    for sh in 0.1 0.25 0.5; do
      echo "$m $q $B $sh code $s"
      [[ $q != fp32 ]] && echo "$m $q $B $sh fp32 $s"
    done
    [[ $m == ncm ]] && echo "$m $q $B 0.75 code $s"
  done; done
done; done
} | xargs -P $W -L 1 zsh -c '
  f='$OUT'/trackB_dev/'$ENC'_${1}_${2}_B${3}_sh$(printf "%.0f" $(( $4 * 100 )))_${5}_s${6}.json
  [[ -f $f ]] && exit 0
  python continual/phase1/track_b.py --encoder '$ENC' --method $1 --quant $2 --budget-bytes $3 \
    --audit-share $4 --audit-store $5 --seed $6 --lr 0.01 --role dev 2>&1 | tail -1' _ >> $OUT/logs/trackb_dev_$ENC.log
echo "track B dev grid ($ENC) finished $(date)" >> $OUT/logs/trackb_dev_$ENC.log
