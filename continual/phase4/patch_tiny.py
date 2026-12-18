"""Unpack the CoP2L authors' code and apply the Phase 4 patches (PREREG_PHASE4_DRAFT.md, section 3).

Same rules as ../phase3/patch_cop2l.py (whose functions are reused unchanged): the zip's SHA-256
must be the pinned one, every edit is an anchored replacement with an exact count, and none of
the authors' code is stored in this repository.

  P0-T  class_incremental_tinyimagenet_40_tasks_benchmark.py: 200 classes, 40 experiences, class
        order 0..199. Their released script carries the CIFAR-10 values (10 classes, 5 tasks).
  P0b   same file: accept `-d mps`.
  P1    algorithms/CoP2L_algorithm.py, class CoP2L_dino: Phase 3's instrumentation, unchanged.

Usage:
  python continual/phase4/patch_tiny.py --zip PATH/CoP2L_paper_code-0058.zip --out DIR
"""
from __future__ import annotations

import argparse
import hashlib
import pathlib
import shutil
import sys
import zipfile

HERE = pathlib.Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "phase3"))
import patch_cop2l as p3  # noqa: E402

BENCH = "class_incremental_tinyimagenet_40_tasks_benchmark.py"
P0B_OLD = "f\"cuda:{cuda}\" if torch.cuda.is_available() and args.device == 'cuda' and cuda >= 0 else \"cpu\""
P0B_NEW = ("f\"cuda:{cuda}\" if torch.cuda.is_available() and args.device == 'cuda' and cuda >= 0 "
           "else (\"mps\" if args.device == 'mps' and torch.backends.mps.is_available() else \"cpu\")")


def patch_bench(text: str) -> str:
    text = p3.replace_all(text, "SimpleMLP(num_classes=10,", "SimpleMLP(num_classes=200,", BENCH, 4)
    text = p3.replace_all(text, "num_exp=5,", "num_exp=40,", BENCH, 4)
    text = p3.replace_once(text, "fixed_class_order = np.arange(10)", "fixed_class_order = np.arange(200)", BENCH)
    text = p3.replace_once(text, P0B_OLD, P0B_NEW, BENCH)
    return text


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--zip", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    z = pathlib.Path(a.zip)
    h = hashlib.sha256(z.read_bytes()).hexdigest()
    if h != p3.ZIP_SHA256:
        sys.exit(f"zip SHA-256 {h} != pinned {p3.ZIP_SHA256}")
    out = pathlib.Path(a.out)
    if out.exists():
        sys.exit(f"{out} exists; refusing to overwrite")
    with zipfile.ZipFile(z) as zf:
        for m in zf.namelist():
            p = pathlib.PurePosixPath(m)
            if p.is_absolute() or ".." in p.parts:
                sys.exit(f"unsafe path in zip: {m}")
        zf.extractall(out)
    for c in out.rglob("__pycache__"):
        shutil.rmtree(c)
    for rel, fn in ((BENCH, patch_bench), (p3.ALGO, p3.patch_algo)):
        f = out / rel
        f.write_text(fn(f.read_text()))
    (out / "PHASE4_PATCHED").write_text(f"zip {h}\npatches P0-T P0b P1\n")
    print(f"patched code in {out}")


if __name__ == "__main__":
    main()
