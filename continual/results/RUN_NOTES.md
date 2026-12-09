# Dev run notes (Stage S1 dev grid, seeds 0-4 only)

Code revision run: `e4a020ccf6cc509d8c687efd291f2dba9b800482` (no source file changed).
Machine: Apple M5 Max, macOS, CPU, `--threads 4` (default). Python 3.12.14, torch 2.15.0,
torchvision 0.29.2, numpy 2.5.5 (full list in `logs/00_pip_freeze.txt`).

## Commands, in order

```
python3.12 -m venv .venv-continual && source .venv-continual/bin/activate
pip install -r continual/requirements.txt
python -m pytest -q continual/tests                                    # 6 passed
python continual/run_dev.py --benchmark split --arms finetune cumulative joint --seeds 0
python continual/run_dev.py --benchmark split --skip-existing           # 2 min 57 s
python continual/run_dev.py --benchmark permuted --skip-existing        # 51 min 53 s
python continual/summarize.py > continual/results/dev/SUMMARY.md
python -I continual/results/logs/05_extra_tables.py continual/results/dev   # tables below
```

Only deviation from the README: the system `python3` is 3.9.6, so the venv was made with a
Python 3.12 interpreter that was already installed. The three seed-0 sanity JSONs were kept
and skipped by `--skip-existing`, as the README's commands imply.

## What ran and what failed

- 120 of 120 grid runs finished; no arm errored; `cbr` was feasible at every M.
- Held-out seeds were not touched. `PREREG_S1.md` was not created.
- Sanity check (split, seed 0): finetune 0.1964, joint 0.9648, cumulative 0.9476. This passes
  the README stop rule (finetune <= ~0.30, joint >= ~0.95, cumulative > 0.90). Joint is about
  1.5 pp below the 0.98 reference; the 5-seed mean is 0.9686.
- Certificate violations: 0 on both benchmarks. Gate evaluation budget never exhausted.

## Things that look wrong or worth a look (reported, not changed)

1. `SUMMARY.md` starts with an empty `## SUMMARY.md` section: `summarize.py` globs
   `results/dev/*`, which includes its own output file.
2. `summarize.py` does not print compute used; it is in the tables below, read from
   `units_used_per_task` in the JSONs.
3. Ledger compute is matched (every arm used 97.0-100.0% of the budget), but wall time is not:
   `cbr` took 170-197 s per Permuted run against about 8 s for `er` (8-11 s against 0.8 s on
   Split). The ledger charges 1 unit per audit example per gate check; the int64 gate and the
   per-check requantization cost much more wall time than that.
4. `cbr` often fails to learn the new task at all. Mean test accuracy on a task right after
   training on it is 0.46-0.59 on Split and 0.66-0.83 on Permuted, and some floors equal
   exactly minus the Hoeffding slack, i.e. 0 of n audit examples correct when the task
   finished. Gate reject rate is 0.75-0.88.
5. 36-52% of floors at M=200 and M=500 (and 8/25 on Split, 4/50 on Permuted at M=2000) are <= 0, so the
   certificate for those tasks says nothing.
6. G1 feasibility: on Split, `cumulative` keeps every old task within 2 pp of its best on
   only 1 of 5 seeds (max forgetting 0.016-0.042). On Permuted it does on 5 of 5.
7. `joint` reports `memory_bytes = -1` (declared in the code as "unbounded").

Spread in the tables: `sd` is the sample standard deviation over 5 seeds; `95% half-width`
is the t-interval half-width, the same number `summarize.py` prints after `±`.

## split: accuracy, spread, compute

| arm | M | seeds | ACC mean | sd | min | max | 95% half-width | units used / budget | used % | wall s/run | bytes |
|---|---|---|---|---|---|---|---|---|---|---|---|
| finetune | 0 | 5 | 0.1959 | 0.0005 | 0.1953 | 0.1965 | 0.0007 | 323,328 / 324,006 | 99.79 | 0.8 | 0 |
| joint | 0 | 5 | 0.9686 | 0.0035 | 0.9648 | 0.9722 | 0.0043 | 323,712 / 324,006 | 99.91 | 0.7 | -1 |
| cumulative | 0 | 5 | 0.9493 | 0.0022 | 0.9475 | 0.9524 | 0.0027 | 323,328 / 324,006 | 99.79 | 0.8 | 42390785 |
| er | 200 | 5 | 0.7902 | 0.0132 | 0.7760 | 0.8041 | 0.0165 | 323,328 / 324,006 | 99.79 | 0.8 | 157000 |
| er | 500 | 5 | 0.8601 | 0.0113 | 0.8424 | 0.8726 | 0.0140 | 323,328 / 324,006 | 99.79 | 0.8 | 392500 |
| er | 2000 | 5 | 0.9129 | 0.0069 | 0.9047 | 0.9200 | 0.0085 | 323,328 / 324,006 | 99.79 | 0.8 | 1570000 |
| ewc | 0 | 5 | 0.2027 | 0.0114 | 0.1954 | 0.2224 | 0.0142 | 322,872 / 324,006 | 99.65 | 1.3 | 3827280 |
| si | 0 | 5 | 0.1957 | 0.0004 | 0.1953 | 0.1963 | 0.0004 | 323,328 / 324,006 | 99.79 | 1.4 | 7654560 |
| lwf | 0 | 5 | 0.1947 | 0.0012 | 0.1931 | 0.1962 | 0.0015 | 322,816 / 324,006 | 99.63 | 0.7 | 1913640 |
| cbr | 200 | 5 | 0.4757 | 0.1455 | 0.3564 | 0.6995 | 0.1809 | 322,333 / 324,006 | 99.48 | 7.9 | 157000 |
| cbr | 500 | 5 | 0.6177 | 0.1244 | 0.4357 | 0.7445 | 0.1547 | 320,751 / 324,006 | 99.00 | 8.5 | 392500 |
| cbr | 2000 | 5 | 0.6347 | 0.1782 | 0.3931 | 0.8457 | 0.2216 | 314,357 / 324,006 | 97.02 | 11.0 | 1570000 |

### split: cbr vs er at matched M (paired by seed, cbr minus er)

| M | seeds | cbr ACC | er ACC | cbr - er mean | sd | min | max | seeds cbr > er |
|---|---|---|---|---|---|---|---|---|
| 200 | 5 | 0.4757 | 0.7902 | -0.3144 | 0.1493 | -0.4478 | -0.0931 | 0/5 |
| 500 | 5 | 0.6177 | 0.8601 | -0.2423 | 0.1264 | -0.4228 | -0.0979 | 0/5 |
| 2000 | 5 | 0.6347 | 0.9129 | -0.2782 | 0.1813 | -0.5269 | -0.0590 | 0/5 |

### split: cbr certified floor vs measured test accuracy

floor_j = lower bound set when task j finished; the certificate promises accuracy >= floor_j - eps afterwards. 'acc at finish' = test accuracy on task j right after task j; 'min later acc' = lowest test accuracy on task j from then to the end. Averages are over all (seed, task) pairs.

| M | audit/task | Hoeffding slack sqrt(ln(1/delta_each)/2n) | mean floor | min floor | max floor | floors <= 0 | mean acc at finish | mean (acc at finish - floor) | mean min later acc | mean (min later acc - (floor - eps)) | min margin | violations | gate queries | reject rate | reverts/run | gate exhausted runs |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 200 | 20 | 0.568 | -0.108 | -0.568 | 0.432 | 13/25 | 0.457 | 0.565 | 0.443 | 0.571 | +0.481 | 0 | 289 | 0.875 | 9.8 | 0/5 |
| 500 | 50 | 0.359 | 0.230 | -0.359 | 0.641 | 9/25 | 0.588 | 0.358 | 0.572 | 0.362 | +0.240 | 0 | 257 | 0.802 | 6.8 | 0/5 |
| 2000 | 200 | 0.180 | 0.403 | -0.180 | 0.820 | 8/25 | 0.582 | 0.179 | 0.575 | 0.192 | +0.158 | 0 | 239 | 0.795 | 5.8 | 0/5 |

### split: G1 feasibility (cumulative max forgetting per seed, threshold 0.02)

s0=0.0160, s1=0.0235, s2=0.0294, s3=0.0224, s4=0.0416 -> 1/5 seeds within 0.02

## permuted: accuracy, spread, compute

| arm | M | seeds | ACC mean | sd | min | max | 95% half-width | units used / budget | used % | wall s/run | bytes |
|---|---|---|---|---|---|---|---|---|---|---|---|
| finetune | 0 | 5 | 0.6283 | 0.0275 | 0.5861 | 0.6561 | 0.0341 | 3,237,120 / 3,240,000 | 99.91 | 7.6 | 0 |
| joint | 0 | 5 | 0.9691 | 0.0012 | 0.9675 | 0.9705 | 0.0014 | 3,239,808 / 3,240,000 | 99.99 | 6.9 | -1 |
| cumulative | 0 | 5 | 0.9606 | 0.0007 | 0.9597 | 0.9616 | 0.0009 | 3,237,120 / 3,240,000 | 99.91 | 7.8 | 423900000 |
| er | 200 | 5 | 0.8585 | 0.0055 | 0.8519 | 0.8667 | 0.0069 | 3,237,120 / 3,240,000 | 99.91 | 7.8 | 157000 |
| er | 500 | 5 | 0.9085 | 0.0059 | 0.8989 | 0.9126 | 0.0073 | 3,237,120 / 3,240,000 | 99.91 | 7.9 | 392500 |
| er | 2000 | 5 | 0.9420 | 0.0017 | 0.9394 | 0.9442 | 0.0022 | 3,237,120 / 3,240,000 | 99.91 | 7.9 | 1570000 |
| ewc | 0 | 5 | 0.9000 | 0.0149 | 0.8815 | 0.9159 | 0.0186 | 3,239,280 / 3,240,000 | 99.98 | 11.3 | 3827280 |
| si | 0 | 5 | 0.9255 | 0.0063 | 0.9148 | 0.9305 | 0.0078 | 3,237,120 / 3,240,000 | 99.91 | 13.3 | 7654560 |
| lwf | 0 | 5 | 0.7368 | 0.0311 | 0.7055 | 0.7842 | 0.0387 | 3,235,968 / 3,240,000 | 99.88 | 7.4 | 1913640 |
| cbr | 200 | 5 | 0.7215 | 0.0964 | 0.6107 | 0.8481 | 0.1198 | 3,235,739 / 3,240,000 | 99.87 | 170.1 | 157000 |
| cbr | 500 | 5 | 0.6614 | 0.1044 | 0.5278 | 0.7996 | 0.1298 | 3,233,069 / 3,240,000 | 99.79 | 176.9 | 392500 |
| cbr | 2000 | 5 | 0.8705 | 0.0367 | 0.8319 | 0.9231 | 0.0457 | 3,215,309 / 3,240,000 | 99.24 | 197.2 | 1570000 |

### permuted: cbr vs er at matched M (paired by seed, cbr minus er)

| M | seeds | cbr ACC | er ACC | cbr - er mean | sd | min | max | seeds cbr > er |
|---|---|---|---|---|---|---|---|---|
| 200 | 5 | 0.7215 | 0.8585 | -0.1370 | 0.0918 | -0.2462 | -0.0186 | 0/5 |
| 500 | 5 | 0.6614 | 0.9085 | -0.2471 | 0.1095 | -0.3840 | -0.0993 | 0/5 |
| 2000 | 5 | 0.8705 | 0.9420 | -0.0715 | 0.0355 | -0.1076 | -0.0195 | 0/5 |

### permuted: cbr certified floor vs measured test accuracy

floor_j = lower bound set when task j finished; the certificate promises accuracy >= floor_j - eps afterwards. 'acc at finish' = test accuracy on task j right after task j; 'min later acc' = lowest test accuracy on task j from then to the end. Averages are over all (seed, task) pairs.

| M | audit/task | Hoeffding slack sqrt(ln(1/delta_each)/2n) | mean floor | min floor | max floor | floors <= 0 | mean acc at finish | mean (acc at finish - floor) | mean min later acc | mean (min later acc - (floor - eps)) | min margin | violations | gate queries | reject rate | reverts/run | gate exhausted runs |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 200 | 10 | 0.803 | -0.067 | -0.803 | 0.197 | 18/50 | 0.727 | 0.794 | 0.690 | 0.778 | +0.504 | 0 | 2304 | 0.837 | 84.6 | 0/5 |
| 500 | 25 | 0.508 | 0.154 | -0.508 | 0.492 | 18/50 | 0.656 | 0.501 | 0.645 | 0.510 | +0.412 | 0 | 2462 | 0.869 | 92.6 | 0/5 |
| 2000 | 100 | 0.254 | 0.572 | -0.164 | 0.736 | 4/50 | 0.830 | 0.258 | 0.819 | 0.267 | +0.211 | 0 | 1870 | 0.748 | 54.4 | 0/5 |

### permuted: G1 feasibility (cumulative max forgetting per seed, threshold 0.02)

s0=0.0068, s1=0.0043, s2=0.0035, s3=0.0059, s4=0.0072 -> 5/5 seeds within 0.02
