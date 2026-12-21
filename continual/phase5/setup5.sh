#!/bin/zsh
# Phase 5 environment (PREREG_PHASE5_DRAFT.md, section 3). From the repo root:
#   continual/phase5/setup5.sh
# Clones the PSMU authors' repository (MIT) at the pinned commit into .local-psmu (gitignored,
# never committed), builds .venv-psmu with their pinned requirements on Python 3.12, and fetches
# MNIST into .local-psmu/run/data (their loader reads ./data from the working directory).
set -e
cd "$(dirname "$0")/../.."
ROOT=$PWD
if [[ ! -d .local-psmu/repo/.git ]]; then
  git clone https://github.com/leoelm/ProvablySafeModelUpdates.git .local-psmu/repo
fi
git -C .local-psmu/repo checkout -q 1aa3f5a
[[ "$(git -C .local-psmu/repo rev-parse --short=7 HEAD)" == 1aa3f5a ]] || { echo "wrong PSMU commit"; exit 1 }
if [[ ! -x .venv-psmu/bin/python ]]; then
  uv venv --python 3.12 .venv-psmu
  # their requirements.txt, minus tooling the method does not import (pre-commit, scienceplots)
  grep -v -E '^(pre-commit|scienceplots)' .local-psmu/repo/requirements.txt > .local-psmu/req.txt
  uv pip install --python .venv-psmu/bin/python -r .local-psmu/req.txt
fi
mkdir -p .local-psmu/run
cd .local-psmu/run
$ROOT/.venv-psmu/bin/python -c "import torchvision as tv; tv.datasets.MNIST('./data', train=True, download=True); tv.datasets.MNIST('./data', train=False, download=True)"
$ROOT/.venv-psmu/bin/python -c "import sys; sys.path.insert(0, '$ROOT/.local-psmu/repo'); from src.trainer import IntervalTrainer; from src.trainer.BufferTrainer import BufferTrainer; print('PSMU imports ok')"
