"""Unpack the CoP2L authors' code and apply the Phase 3 patches (PREREG_PHASE3_DRAFT.md, section 3).

None of the authors' code is stored in this repository (their zip has no licence file). This
script edits their files by anchored replacement and refuses to run if the zip's SHA-256 is not
the pinned one or if any anchor is missing or not unique.

Patches applied here:
  P0   class_incremental_cifar100_10_tasks_benchmark.py: 100 classes, 10 experiences, class
       order 0..99. Their released script carries the CIFAR-10 values (10 classes, 5 tasks).
  P0b  same file: accept `-d mps` (Apple GPU). Compute only; no change to the method.
  P1   algorithms/CoP2L_algorithm.py, class CoP2L_dino only: log, after every task, the inputs of
       every bound (complement error, both compression-set sizes, dataset size, c_star list, k,
       delta), len(full_dataset), and how many old-task training indices each bound read.

Usage:
  python continual/phase3/patch_cop2l.py --zip PATH/CoP2L_paper_code-0058.zip --out DIR
DIR must not exist. It receives the patched code; the caller runs it from there.
"""
from __future__ import annotations

import argparse
import hashlib
import pathlib
import shutil
import sys
import zipfile

ZIP_SHA256 = "94ec3ca84c0c85a8d5162926c48280d0e1f976dfed648b9c7796a983fefd48e7"
BENCH = "class_incremental_cifar100_10_tasks_benchmark.py"
ALGO = "algorithms/CoP2L_algorithm.py"


def replace_once(text: str, old: str, new: str, where: str) -> str:
    n = text.count(old)
    if n != 1:
        sys.exit(f"anchor found {n} times in {where}, expected 1: {old[:80]!r}")
    return text.replace(old, new)


def replace_all(text: str, old: str, new: str, where: str, expected: int) -> str:
    n = text.count(old)
    if n != expected:
        sys.exit(f"anchor found {n} times in {where}, expected {expected}: {old[:80]!r}")
    return text.replace(old, new)


def patch_bench(text: str) -> str:
    # P0: CIFAR-100 values. Every method builder in the file carries the CIFAR-10 copy (4 each).
    text = replace_all(text, "SimpleMLP(num_classes=10,", "SimpleMLP(num_classes=100,", BENCH, 4)
    text = replace_all(text, "num_exp=5,", "num_exp=10,", BENCH, 4)
    text = replace_once(text, "fixed_class_order = np.arange(10)", "fixed_class_order = np.arange(100)", BENCH)
    # P0b: allow the Apple GPU
    text = replace_once(
        text,
        "f\"cuda:{cuda}\" if torch.cuda.is_available() and args.device == 'cuda' and cuda >= 0 else \"cpu\"",
        "f\"cuda:{cuda}\" if torch.cuda.is_available() and args.device == 'cuda' and cuda >= 0 "
        "else (\"mps\" if args.device == 'mps' and torch.backends.mps.is_available() else \"cpu\")",
        BENCH,
    )
    return text


P1_ANCHOR = (
    "        self.log_results['bound'][f\"task_{self.exp_counter-1}_futur_bound\"] = future_task_bound\n"
)
P1_ADD = (
    "        # Phase 3 patch P1 (instrumentation only)\n"
    "        _read = [int(len(self.complement_set_list[_j])) for _j in range(self.exp_counter)]\n"
    "        _all = set()\n"
    "        for _j in range(self.exp_counter):\n"
    "            _all.update(int(_i) for _i in self.complement_set_list[_j])\n"
    "        self.log_results['bound'][f\"task_{self.exp_counter-1}_p1\"] = {\n"
    "            'full_dataset_len': int(len(self.full_dataset)),\n"
    "            'complement_error': [float(_e) for _e in complement_error_list],\n"
    "            'first_compression_size': [int(_s) for _s in first_compression_size_list],\n"
    "            'second_compression_size': [int(_s) for _s in second_compression_size_list],\n"
    "            'dataset_size': [int(_s) for _s in task_dataset_size_list],\n"
    "            'c_star_list': [int(_c) for _c in self.c_star_list],\n"
    "            'k': int(self.k),\n"
    "            'delta': 0.01,\n"
    "            'complement_indices_read_per_task': _read,\n"
    "            'old_task_indices_read': int(sum(_read[:-1])),\n"
    "            'distinct_indices_read': len(_all),\n"
    "            'max_index_read': max(_all) if _all else -1,\n"
    "        }\n"
)


def patch_algo(text: str) -> str:
    start = text.index("class CoP2L_dino(SupervisedTemplate):")
    end = text.index("class CoP2L_domain_incremental(SupervisedTemplate):")
    body = text[start:end]
    body = replace_once(body, P1_ANCHOR, P1_ANCHOR + P1_ADD, ALGO + " (CoP2L_dino)")
    return text[:start] + body + text[end:]


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--zip", required=True)
    ap.add_argument("--out", required=True)
    a = ap.parse_args()
    z = pathlib.Path(a.zip)
    h = hashlib.sha256(z.read_bytes()).hexdigest()
    if h != ZIP_SHA256:
        sys.exit(f"zip SHA-256 {h} != pinned {ZIP_SHA256}")
    out = pathlib.Path(a.out)
    if out.exists():
        sys.exit(f"{out} exists; refusing to overwrite")
    with zipfile.ZipFile(z) as zf:
        for m in zf.namelist():
            p = pathlib.PurePosixPath(m)
            if p.is_absolute() or ".." in p.parts:
                sys.exit(f"unsafe path in zip: {m}")
        zf.extractall(out)
    for c in out.rglob("__pycache__"):  # stale bytecode shipped in the zip; never use it
        shutil.rmtree(c)
    for rel, fn in ((BENCH, patch_bench), (ALGO, patch_algo)):
        f = out / rel
        f.write_text(fn(f.read_text()))
    (out / "PHASE3_PATCHED").write_text(f"zip {h}\npatches P0 P0b P1\n")
    print(f"patched code in {out}")


if __name__ == "__main__":
    main()
