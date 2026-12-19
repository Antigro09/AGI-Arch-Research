"""Phase 4 diagnostic after gate G-R failed (reported, not a claim; changes nothing preregistered).

Checks that the cached path (patch P2) feeds CoP2L's learner exactly what the authors' own
Avalanche pipeline would, on the points where a Tiny-specific bug could hide:
  1. Class numbering: Avalanche's TinyImagenet label of every training image equals
     common4.avalanche_map applied to Phase 2's label of the same file.
  2. Task membership: SplitTinyImageNet(40, fixed_class_order=arange(200), seed) puts Avalanche
     classes 5t..5t+4 in experience t, for the gate seeds.
  3. Features: for N random training and test images, DINO ViT-S/8 on the image as Avalanche
     loads it (default loader, the authors' transform) equals the cached row (CPU, max abs diff).
Needs Avalanche's copy of the archive at ~/.avalanche/data/tinyimagenet (run_spot4.sh puts it
there; Avalanche extracts it on first use). Run with .venv-cop2l from the repo root:
  .venv-cop2l/bin/python continual/phase4/check_pipeline4.py --n 300
"""
from __future__ import annotations

import argparse
import os
import sys

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common4  # noqa: E402
import encoders4  # noqa: E402


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--n", type=int, default=300)
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    a = ap.parse_args()
    from avalanche.benchmarks.classic import SplitTinyImageNet
    from avalanche.benchmarks.datasets import TinyImagenet

    tr_av = TinyImagenet(train=True)
    te_av = TinyImagenet(train=False)
    wn = common4.wnids_file_order(a.data_root)
    amap = common4.avalanche_map(wn)
    srt = sorted(wn)
    pos2 = {w: i for i, w in enumerate(srt)}

    def our_train_index(p):  # Phase 2 order: sorted wnid, then k in <wnid>_<k>.JPEG
        w, k = p.name[:-5].rsplit("_", 1)
        return pos2[w] * 500 + int(k)

    with np.load(encoders4.cache_path(a.data_root)) as z:
        Ftr, Fte, y2tr, y2te = z["train"], z["test"], z["y_train"], z["y_test"]
    # 1. labels
    bad = 0
    idx_tr = np.empty(len(tr_av.data), dtype=np.int64)
    for i, (p, y) in enumerate(zip(tr_av.data, tr_av.targets)):
        j = our_train_index(p)
        idx_tr[i] = j
        bad += int(amap[y2tr[j]] != int(y))
    print(f"1. train labels: {bad} of {len(idx_tr)} differ (Avalanche label vs mapped Phase 2 label)")
    # test: Phase 2 rows are val_annotations sorted by file name
    names = sorted(p.name for p in te_av.data)
    row = {n: r for r, n in enumerate(names)}
    idx_te = np.array([row[p.name] for p in te_av.data])
    bad_te = int(np.sum(amap[y2te[idx_te]] != np.asarray(te_av.targets)))
    print(f"   test labels: {bad_te} of {len(idx_te)} differ")
    # 2. task membership
    for s in common4.GATE_SEEDS:
        sc = SplitTinyImageNet(40, return_task_id=False, seed=s, fixed_class_order=np.arange(200), shuffle=True,
                               class_ids_from_zero_in_each_exp=False, train_transform=None, eval_transform=None)
        ok = all(sorted(e.classes_in_this_experience) == list(range(5 * t, 5 * t + 5))
                 for t, e in enumerate(sc.train_stream))
        print(f"2. seed {s}: experience t holds classes 5t..5t+4 for all 40 tasks: {ok}")
    # 3. features
    net = torch.hub.load(encoders4.DINO_REPO, encoders4.DINO_NAME).eval()
    tf = encoders4.dino_transform()
    rng = np.random.default_rng(0)
    for name, ds, F, idx in (("train", tr_av, Ftr, idx_tr), ("test", te_av, Fte, idx_te)):
        pick = rng.choice(len(ds.data), a.n, replace=False)
        with torch.no_grad():
            x = torch.stack([tf(ds.loader(ds.data[i])) for i in pick])
            f = net(x).float().numpy()
        d = np.abs(f - F[idx[pick]]).max(axis=1)
        print(f"3. {name}: {a.n} images, max abs diff {d.max():.2e}, median {np.median(d):.2e}, "
              f"rows above 1e-3: {int(np.sum(d > 1e-3))}")


if __name__ == "__main__":
    main()
