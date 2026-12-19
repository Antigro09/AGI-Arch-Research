"""Frozen DINO ViT-S/8 features of Split CIFAR-100 for arms E0 and E1, cached once.

Input path = the CoP2L authors' (common3.dino_transform): the 32x32 image as a PIL image,
Resize((64, 64)), ToTensor, Normalize(0.5, 0.5). Encoder = torch.hub
facebookresearch/dino:main dino_vits8 (384-d CLS output), eval mode, no gradients.

Cache (same layout as Phase 2's, so the Phase 1/2 track-B code reads it): float32 features of
every training-file image, unflipped and horizontally flipped (flip before resize), and of
every test image, plus labels and the encoder's parameter count. Audit-pool features are in
the cache (indexed by training-file position); track_b3.py reads them only in the
confirmatory role, which needs the lock.
"""
from __future__ import annotations

import argparse
import os
import sys

import numpy as np
import torch

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import common3  # noqa: E402
import data_c100  # noqa: E402  (on the path through common3)


def cache_path(data_root: str) -> str:
    return os.path.join(data_root, "phase3_features", f"c100_{common3.DINO_NAME}.npz")


def load_dino(dev):
    net = torch.hub.load(common3.DINO_REPO, common3.DINO_NAME)
    return net.eval().to(dev)


@torch.no_grad()
def extract(net, x_uint8: np.ndarray, dev, flip: bool, batch: int = 500) -> np.ndarray:
    from PIL import Image

    tf = common3.dino_transform()
    out = []
    for s in range(0, len(x_uint8), batch):
        imgs = []
        for row in x_uint8[s:s + batch]:
            im = Image.fromarray(row.reshape(3, 32, 32).transpose(1, 2, 0))
            if flip:
                im = im.transpose(Image.FLIP_LEFT_RIGHT)
            imgs.append(tf(im))
        out.append(net(torch.stack(imgs).to(dev)).float().cpu().numpy())
    return np.concatenate(out)


def build(dev, data_root: str) -> str:
    path = cache_path(data_root)
    if os.path.exists(path):
        print("exists:", path)
        return path
    xtr, ytr, xte, yte = data_c100.load_cifar100(data_root)
    net = load_dino(dev)
    n_params = sum(p.numel() for p in net.parameters())
    os.makedirs(os.path.dirname(path), exist_ok=True)
    np.savez(path, train=extract(net, xtr, dev, False), train_flip=extract(net, xtr, dev, True),
             test=extract(net, xte, dev, False), y_train=ytr, y_test=yte,
             encoder_params=np.array(n_params), weights_sha256=np.array(f"torch.hub {common3.DINO_REPO} {common3.DINO_NAME}"))
    print("wrote", path)
    return path


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--device", default="mps")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    a = ap.parse_args(argv)
    return build(torch.device(a.device), a.data_root)


if __name__ == "__main__":
    main()
