"""Frozen-encoder features for track B, computed once and cached (not committed).

Encoders (PREREG_PHASE1_DRAFT.md, section 9, decision 1):

  imagenet  torchvision ResNet-18, IMAGENET1K_V1 weights, classifier removed (512-d).
            Input: the 32x32 image upsampled to 224x224 (bilinear), ImageNet normalisation.
            Known objection: ImageNet-1k contains most CIFAR-100 concepts.
  task1     this project's CIFAR ResNet-18 trained from scratch on task 1 only (classes 0-9,
            the `train` role images: no audit-pool image, no validation image), 50 epochs,
            the G0 protocol, then frozen. No outside data. `--enc-seed` seeds it.

Cached per encoder: float32 features of every training-file image, unflipped and
horizontally flipped, and of every test image. Features of audit-pool images are in the
cache (they are indexed by training-file position) but track_b.py only reads them in the
confirmatory role, which needs the lock.
"""
from __future__ import annotations

import argparse
import os
import sys

import numpy as np
import torch
import torch.nn.functional as F

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import augment  # noqa: E402
import data_c100  # noqa: E402
from model import resnet18_cifar  # noqa: E402

IMNET_MEAN, IMNET_STD = (0.485, 0.456, 0.406), (0.229, 0.224, 0.225)


def cache_path(root: str, encoder: str, enc_seed: int) -> str:
    name = encoder if encoder == "imagenet" else f"{encoder}_s{enc_seed}"
    return os.path.join(root, "phase1_features", f"{name}.npz")


def imagenet_encoder(dev):
    import torchvision

    net = torchvision.models.resnet18(weights=torchvision.models.ResNet18_Weights.IMAGENET1K_V1)
    net.fc = torch.nn.Identity()
    net = net.eval().to(dev)
    m = torch.tensor(IMNET_MEAN, device=dev).view(1, 3, 1, 1)
    s = torch.tensor(IMNET_STD, device=dev).view(1, 3, 1, 1)

    def f(x_uint8):
        x = augment.to_float(x_uint8)
        x = F.interpolate(x, size=224, mode="bilinear", align_corners=False)
        return net((x - m) / s)

    return f


def task1_encoder(root: str, enc_seed: int, dev, n_epochs: int = 50):
    xtr, ytr, _, _ = data_c100.load_cifar100(root)
    idx = data_c100.role_indices(ytr)["train"]
    idx = idx[ytr[idx] < data_c100.CLASSES_PER_TASK]
    x = torch.as_tensor(xtr[idx], device=dev)
    y = torch.as_tensor(ytr[idx], dtype=torch.long, device=dev)
    torch.manual_seed(enc_seed)
    net = resnet18_cifar(100).to(dev)
    aug = augment.Augmenter(enc_seed)
    rng = np.random.default_rng([enc_seed, 21])
    opt = torch.optim.SGD(net.parameters(), lr=0.03)
    sched = torch.optim.lr_scheduler.MultiStepLR(opt, [35, 45], 0.1)
    net.train()
    for _ in range(n_epochs):
        perm = torch.as_tensor(rng.permutation(len(y)), device=dev)
        for s in range(0, len(y), 32):
            b = perm[s:s + 32]
            opt.zero_grad(set_to_none=True)
            F.cross_entropy(net(aug(x[b])), y[b]).backward()
            opt.step()
        sched.step()
    net.eval()
    return lambda x_uint8: net.features(augment.plain(x_uint8))


@torch.no_grad()
def extract(f, x_uint8: np.ndarray, dev, flip: bool, batch: int = 500) -> np.ndarray:
    out = []
    for s in range(0, len(x_uint8), batch):
        xb = torch.as_tensor(x_uint8[s:s + batch], device=dev)
        if flip:
            xb = xb.view(-1, 3, 32, 32).flip(3).reshape(-1, 3072)
        out.append(f(xb).float().cpu().numpy())
    return np.concatenate(out)


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--encoder", required=True, choices=["imagenet", "task1"])
    ap.add_argument("--enc-seed", type=int, default=0)
    ap.add_argument("--device", default="mps")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    a = ap.parse_args(argv)
    dev = torch.device(a.device)
    path = cache_path(a.data_root, a.encoder, a.enc_seed)
    if os.path.exists(path):
        print("exists:", path)
        return path
    xtr, ytr, xte, yte = data_c100.load_cifar100(a.data_root)
    f = imagenet_encoder(dev) if a.encoder == "imagenet" else task1_encoder(a.data_root, a.enc_seed, dev)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    np.savez(path, train=extract(f, xtr, dev, False), train_flip=extract(f, xtr, dev, True),
             test=extract(f, xte, dev, False), y_train=ytr, y_test=yte)
    print("wrote", path)
    return path


if __name__ == "__main__":
    main()
