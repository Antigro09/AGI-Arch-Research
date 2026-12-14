"""Frozen-encoder features for Phase 2, computed once per (dataset, encoder) and cached.

Datasets: `tiny` (Split Tiny ImageNet, 64x64, data_tiny.py) and `c100` (Split CIFAR-100,
32x32, ../phase1/data_c100.py, the archive and roles of Phase 1).

Encoders (PREREG_PHASE2_DRAFT.md, section 3):

  places365  ResNet-18 trained with labels on Places365-Standard (scene photographs, 365
             scene classes, no ImageNet images by construction) by the Places authors:
             http://places2.csail.mit.edu/models_places365/resnet18_places365.pth.tar
             Loaded with torch.load(weights_only=True): tensors only, no code. The file's
             SHA-256 is written into the cache and every result. Classifier removed
             (512-d). Input: the image upsampled to 224x224 (bilinear), ImageNet
             normalisation (what the Places code uses). The same input path as Phase 1's
             ImageNet encoder, so only the encoder's training data changes.
  imagenet   torchvision ResNet-18, IMAGENET1K_V1, as in Phase 1. On `tiny` this encoder
             has seen the benchmark's images; reported, never claimed.
  task1      this project's ResNet-18 (../phase1/model.py) trained from scratch on task 1
             of the dataset only (its `train`-role images: no audit-pool image, no dev val
             image), 50 epochs, SGD lr 0.03 with steps at 35 and 45, batch 32, random crop
             (4-pixel padding) and flip. No outside data. `--enc-seed` seeds it. On
             `tiny`, task 1 is 20 classes x 405 images.

Cached per (dataset, encoder): float32 features of every training-file image, unflipped and
horizontally flipped, and of every test image, plus the labels and the encoder's parameter
count. Features of audit-pool images are in the cache (indexed by training-file position);
track_b2.py reads them only in the confirmatory role, which needs the lock.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import sys

import numpy as np
import torch
import torch.nn.functional as F

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "..", "phase1"))
import data_c100  # noqa: E402
import data_tiny  # noqa: E402
from model import resnet18_cifar  # noqa: E402

IMNET_MEAN, IMNET_STD = (0.485, 0.456, 0.406), (0.229, 0.224, 0.225)
NORM = {"c100": ((0.5071, 0.4867, 0.4408), (0.2675, 0.2565, 0.2761)),  # Mammoth seq-cifar100
        "tiny": ((0.4802, 0.4480, 0.3975), (0.2770, 0.2691, 0.2821))}  # Mammoth seq-tinyimg
SIDE = {"c100": 32, "tiny": 64}
PLACES_FILE = os.path.join("encoders", "resnet18_places365.pth.tar")
PAD = 4


def dataset_info(dataset: str) -> dict:
    if dataset == "tiny":
        m = data_tiny
        return {"T": m.N_TASKS, "CPT": m.CLASSES_PER_TASK, "n_classes": m.N_CLASSES, "side": 64,
                "load": m.load_tiny, "roles": m.role_indices}
    if dataset == "c100":
        m = data_c100
        return {"T": m.N_TASKS, "CPT": m.CLASSES_PER_TASK, "n_classes": m.N_CLASSES, "side": 32,
                "load": m.load_cifar100, "roles": m.role_indices}
    raise ValueError(dataset)


def cache_path(root: str, dataset: str, encoder: str, enc_seed: int) -> str:
    name = f"{dataset}_{encoder}" + (f"_s{enc_seed}" if encoder == "task1" else "")
    return os.path.join(root, "phase2_features", f"{name}.npz")


def to_float(x_uint8: torch.Tensor, side: int) -> torch.Tensor:
    return x_uint8.view(-1, 3, side, side).float().div_(255.0)


def normalize(x, mean, std):
    m = torch.tensor(mean, device=x.device).view(1, 3, 1, 1)
    s = torch.tensor(std, device=x.device).view(1, 3, 1, 1)
    return (x - m) / s


def crop_flip(x: torch.Tensor, oy, ox, flip) -> torch.Tensor:
    """Random crop with PAD zero padding and horizontal flip, any square side."""
    b, side = x.shape[0], x.shape[-1]
    xp = F.pad(x, (PAD, PAD, PAD, PAD))
    ar = torch.arange(side, device=x.device)
    rows = oy.to(x.device)[:, None] + ar
    cols = ox.to(x.device)[:, None] + ar
    cols = torch.where(flip.to(x.device)[:, None], cols.flip(1), cols)
    bi = torch.arange(b, device=x.device)[:, None, None]
    out = xp.permute(0, 2, 3, 1)[bi, rows[:, :, None], cols[:, None, :]]
    return out.permute(0, 3, 1, 2).contiguous()


class Augmenter:
    def __init__(self, seed: int, dataset: str):
        self.g = torch.Generator().manual_seed(seed)
        self.side, (self.mean, self.std) = SIDE[dataset], NORM[dataset]

    def __call__(self, x_uint8):
        b = x_uint8.shape[0]
        oy = torch.randint(0, 2 * PAD + 1, (b,), generator=self.g)
        ox = torch.randint(0, 2 * PAD + 1, (b,), generator=self.g)
        flip = torch.rand(b, generator=self.g) < 0.5
        return normalize(crop_flip(to_float(x_uint8, self.side), oy, ox, flip), self.mean, self.std)


def sha256_file(path: str) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def load_places_state(path: str) -> dict:
    """State dict of the Places365 ResNet-18, tensors only. The checkpoint wraps it in
    {'state_dict': ...} with DataParallel's 'module.' prefix (the Places demo code strips it)."""
    ck = torch.load(path, map_location="cpu", weights_only=True)
    sd = ck["state_dict"] if "state_dict" in ck else ck
    return {k.replace("module.", "", 1): v for k, v in sd.items()}


def resnet18_224(dev, side: int, state: dict | None):
    """torchvision ResNet-18 with the classifier removed; input upsampled to 224."""
    import torchvision

    if state is None:
        net = torchvision.models.resnet18(weights=torchvision.models.ResNet18_Weights.IMAGENET1K_V1)
    else:
        net = torchvision.models.resnet18(num_classes=365)
        net.load_state_dict(state)
    n = sum(p.numel() for p in net.parameters() if p is not net.fc.weight and p is not net.fc.bias)
    net.fc = torch.nn.Identity()
    net = net.eval().to(dev)

    def f(x_uint8):
        x = F.interpolate(to_float(x_uint8, side), size=224, mode="bilinear", align_corners=False)
        return net(normalize(x, IMNET_MEAN, IMNET_STD))

    return f, n


def task1_encoder(dataset: str, x_task1: np.ndarray, y_task1: np.ndarray, n_classes: int, enc_seed: int, dev,
                  n_epochs: int = 50):
    x = torch.as_tensor(x_task1, device=dev)
    y = torch.as_tensor(y_task1, dtype=torch.long, device=dev)
    torch.manual_seed(enc_seed)
    net = resnet18_cifar(n_classes).to(dev)
    aug = Augmenter(enc_seed, dataset)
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
    mean, std = NORM[dataset]
    side = SIDE[dataset]
    n = sum(p.numel() for p in net.parameters()) - sum(p.numel() for p in net.classifier.parameters())
    return (lambda xb: net.features(normalize(to_float(xb, side), mean, std))), n


@torch.no_grad()
def extract(f, x_uint8: np.ndarray, side: int, dev, flip: bool, batch: int = 250) -> np.ndarray:
    out = []
    for s in range(0, len(x_uint8), batch):
        xb = torch.as_tensor(x_uint8[s:s + batch], device=dev)
        if flip:
            xb = xb.view(-1, 3, side, side).flip(3).reshape(len(xb), -1)
        out.append(f(xb).float().cpu().numpy())
    return np.concatenate(out)


def build(dataset: str, encoder: str, enc_seed: int, dev, data_root: str, data=None, n_epochs: int = 50) -> str:
    """Write the cache file and return its path. `data` overrides the loader (tests)."""
    info = dataset_info(dataset)
    path = cache_path(data_root, dataset, encoder, enc_seed)
    if os.path.exists(path):
        print("exists:", path)
        return path
    xtr, ytr, xte, yte = data if data is not None else info["load"](data_root)
    weights_sha = ""
    if encoder == "places365":
        wpath = os.path.join(data_root, PLACES_FILE)
        if not os.path.exists(wpath):
            raise FileNotFoundError(f"put resnet18_places365.pth.tar at {wpath}")
        weights_sha = sha256_file(wpath)
        f, n_params = resnet18_224(dev, info["side"], load_places_state(wpath))
    elif encoder == "imagenet":
        f, n_params = resnet18_224(dev, info["side"], None)
    elif encoder == "task1":
        idx = info["roles"](ytr)["train"]
        idx = idx[ytr[idx] < info["CPT"]]
        f, n_params = task1_encoder(dataset, xtr[idx], ytr[idx], info["n_classes"], enc_seed, dev, n_epochs)
    else:
        raise ValueError(encoder)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    side = info["side"]
    np.savez(path, train=extract(f, xtr, side, dev, False), train_flip=extract(f, xtr, side, dev, True),
             test=extract(f, xte, side, dev, False), y_train=ytr, y_test=yte,
             encoder_params=np.array(n_params), weights_sha256=np.array(weights_sha))
    print("wrote", path, ("weights sha256 " + weights_sha) if weights_sha else "")
    return path


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--dataset", required=True, choices=["tiny", "c100"])
    ap.add_argument("--encoder", required=True, choices=["places365", "imagenet", "task1"])
    ap.add_argument("--enc-seed", type=int, default=0)
    ap.add_argument("--device", default="mps")
    ap.add_argument("--data-root", default=os.path.join(HERE, "..", "data"))
    a = ap.parse_args(argv)
    return build(a.dataset, a.encoder, a.enc_seed, torch.device(a.device), a.data_root)


if __name__ == "__main__":
    main()
