"""Frozen DINO ViT-S/8 features of Split Tiny ImageNet, cached once (arms C0, C1, E0, E1).

Input path = the CoP2L authors': PIL RGB image -> Resize((64, 64)) (the identity on Tiny's 64x64
images) -> ToTensor -> Normalize(0.5, 0.5). Encoder = torch.hub facebookresearch/dino:main
dino_vits8 (384-d CLS output), eval mode, no gradients. Images come from Phase 2's decoded
archive (data_tiny.load_tiny: RGB, uint8 channel planes), in Phase 2's order and labels.

Cache layout = Phase 2/3's: train, train_flip (flip before the transform), test, y_train,
y_test (Phase 2 labels), encoder_params, weights_sha256. The Places365 control reads Phase 2's
own cache, phase2_features/tiny_places365.npz, which has the same layout and labels.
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
import data_tiny  # noqa: E402

DINO_REPO, DINO_NAME = "facebookresearch/dino:main", "dino_vits8"


def cache_path(data_root: str, encoder: str = "dino") -> str:
    if encoder == "dino":
        return os.path.join(data_root, "phase4_features", f"tiny_{DINO_NAME}.npz")
    if encoder == "places365":
        return os.path.join(data_root, "phase2_features", "tiny_places365.npz")
    raise ValueError(encoder)


def dino_transform():
    import torchvision.transforms as transforms

    return transforms.Compose([
        transforms.Resize((64, 64)),
        transforms.ToTensor(),
        transforms.Normalize(mean=[0.5, 0.5, 0.5], std=[0.5, 0.5, 0.5]),
    ])


@torch.no_grad()
def extract(net, x_uint8: np.ndarray, dev, flip: bool, batch: int = 500) -> np.ndarray:
    from PIL import Image

    tf = dino_transform()
    s_ = data_tiny.SIDE
    out = []
    for s in range(0, len(x_uint8), batch):
        imgs = []
        for row in x_uint8[s:s + batch]:
            im = Image.fromarray(row.reshape(3, s_, s_).transpose(1, 2, 0))
            if flip:
                im = im.transpose(Image.FLIP_LEFT_RIGHT)
            imgs.append(tf(im))
        out.append(net(torch.stack(imgs).to(dev)).float().cpu().numpy())
    return np.concatenate(out)


def build(dev, data_root: str, check_n: int = 64) -> str:
    path = cache_path(data_root)
    if os.path.exists(path):
        print("exists:", path)
        return path
    xtr, ytr, xte, yte = data_tiny.load_tiny(data_root)
    net = torch.hub.load(DINO_REPO, DINO_NAME).eval().to(dev)
    if dev.type != "cpu":  # extraction device is not part of the method: check it against the CPU
        cpu = torch.hub.load(DINO_REPO, DINO_NAME).eval()
        a = extract(net, xtr[:check_n], dev, False)
        b = extract(cpu, xtr[:check_n], torch.device("cpu"), False)
        err = float(np.max(np.abs(a - b)))
        print(f"{dev} vs cpu on {check_n} images: max abs diff {err:.2e}")
        if err > 1e-3:
            raise SystemExit("device features differ from the CPU; rerun with --device cpu")
    n_params = sum(p.numel() for p in net.parameters())
    os.makedirs(os.path.dirname(path), exist_ok=True)
    np.savez(path, train=extract(net, xtr, dev, False), train_flip=extract(net, xtr, dev, True),
             test=extract(net, xte, dev, False), y_train=ytr, y_test=yte,
             encoder_params=np.array(n_params), weights_sha256=np.array(f"torch.hub {DINO_REPO} {DINO_NAME}"))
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
