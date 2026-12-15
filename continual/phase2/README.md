# Phase 2: the certified audit on Split Tiny ImageNet, and without ImageNet

**Status (2026-12-14): harness written and tested on synthetic data only (cloud session, no
training). No Tiny ImageNet file has been read. Nothing here is evidence.**

The preregistration is a draft: [PREREG_PHASE2_DRAFT.md](PREREG_PHASE2_DRAFT.md). Read its
sections 2 (the lever is Clopper-Pearson arithmetic) and 10 (questions before the lock)
first. The code refuses the audit pool and seeds above 99 until `PREREG_PHASE2.md` exists
with `STATUS: LOCKED`, and refuses confirmatory Tiny ImageNet runs until the archive's
SHA-256 is pinned in `data_tiny.py`.

## Files

| File | What it is |
|---|---|
| `data_tiny.py` | Split Tiny ImageNet: reads the CS231n zip in place (MD5 checked), decodes the JPEGs to uint8, caches them, fixes the audit pool / dev val / train roles. |
| `encoders.py` | Frozen features for `tiny` and `c100`: Places365 ResNet-18, ImageNet ResNet-18, or a ResNet-18 trained on task 1 only. Cached once per (dataset, encoder). |
| `track_b2.py` | One track-B run: Phase 1's `track_b.py` generalised to 200 classes and the Phase 2 lock. Imports the Phase 1 quantiser, learner, buffer, floors and ledger unchanged. |
| `claims.py` | Claims, thresholds (unset until the lock) and the threshold rule. |
| `summarize_dev.py` | Dev table, CP-predicted lever, and the thresholds the rule gives. |
| `score_phase2.py` | The confirmatory scorer. |
| `run_dev.sh`, `run_confirmatory.sh` | The two queues for the Mac. |
| `../tests/test_phase2.py` | 14 tests, synthetic data, no download. |

No Phase 1 file is edited: Phase 1 is locked.

## How to run it on the Mac

From the repository root, in the existing `.venv-continual` (Pillow is new; torchvision
already pulls it in, but check):

```bash
git fetch origin claude/project-thread-d698kq && git switch claude/project-thread-d698kq
source .venv-continual/bin/activate
python -c "import PIL; print(PIL.__version__)"
python -m pytest -q continual/tests/test_phase2.py          # 14 passed expected

# 1. data (about 280 MB)
mkdir -p continual/data/TinyImageNet continual/data/encoders
curl -L -o continual/data/TinyImageNet/tiny-imagenet-200.zip http://cs231n.stanford.edu/tiny-imagenet-200.zip
curl -L -o continual/data/encoders/resnet18_places365.pth.tar \
  http://places2.csail.mit.edu/models_places365/resnet18_places365.pth.tar
md5 continual/data/TinyImageNet/tiny-imagenet-200.zip       # must be 90528d7ca1a48142e341f4ef8d21d0de
shasum -a 256 continual/data/TinyImageNet/tiny-imagenet-200.zip continual/data/encoders/resnet18_places365.pth.tar

# 2. dev queue (about 4 hours; restartable, skips finished cells)
nohup caffeinate -i -s continual/phase2/run_dev.sh > /dev/null 2>&1 &
tail -f continual/results/phase2/logs/dev/queue.log
# when it says "summarised":
cat continual/results/phase2/DEV_SUMMARY.md
```

Then commit `continual/results/phase2/trackB_dev/`, `DEV_SUMMARY.md`, the logs, and the two
SHA-256 values (the Tiny archive goes into `data_tiny.ARCHIVE_SHA256`), and stop. The
thresholds from `DEV_SUMMARY.md` go into `claims.py` and a locked `PREREG_PHASE2.md` only
after Anthony has reviewed them. Then:

```bash
nohup caffeinate -i -s continual/phase2/run_confirmatory.sh > /dev/null 2>&1 &   # about 10 hours
cat continual/results/phase2/CONFIRMATORY_RESULT.md
```

If the Mac sleeps or reboots, rerun the same command; cells with a result file are skipped.
Write any restart into `continual/results/phase2/logs/<stage>/queue.log`, as in Phase 1.

## What to watch for in dev

- `DEV_SUMMARY.md` prints the observed lever beside the lever predicted from accuracy alone.
  They should agree within about a point (they did in Phase 1). A big gap is a bug.
- The Tiny ImageNet / ImageNet row is contaminated (the encoder has seen these images).
  Expect high accuracy there; it means nothing.
- If Places365 accuracy on Tiny ImageNet is very low (say under 20% FAA), the floor
  threshold will come out near zero and claim T says little. That is a finding, not a
  reason to swap encoders after looking.
