"""Batched CIFAR augmentation on the training device.

Same distribution as torchvision's RandomCrop(32, padding=4) (zero padding of the [0, 1]
image, i.e. black pixels, before normalisation) followed by RandomHorizontalFlip(0.5),
ToTensor and Normalize(MEAN, STD), which is Mammoth's seq-cifar100 TRANSFORM. The random
offsets and flips are drawn on the CPU from a seeded generator, so a run's augmentation
does not depend on the device. tests/test_phase1.py checks the crop and flip against
torchvision on fixed offsets.
"""
from __future__ import annotations

import torch

MEAN = (0.5071, 0.4867, 0.4408)
STD = (0.2675, 0.2565, 0.2761)
PAD = 4


def to_float(x_uint8: torch.Tensor) -> torch.Tensor:
    """(B, 3072) uint8 in CIFAR byte order -> (B, 3, 32, 32) float in [0, 1]."""
    return x_uint8.view(-1, 3, 32, 32).float().div_(255.0)


def normalize(x: torch.Tensor) -> torch.Tensor:
    m = torch.tensor(MEAN, device=x.device).view(1, 3, 1, 1)
    s = torch.tensor(STD, device=x.device).view(1, 3, 1, 1)
    return (x - m) / s


def crop_flip(x: torch.Tensor, oy: torch.Tensor, ox: torch.Tensor, flip: torch.Tensor) -> torch.Tensor:
    """x (B, 3, 32, 32) float; oy, ox in [0, 2*PAD]; flip bool. Pure function, for tests."""
    b = x.shape[0]
    xp = torch.nn.functional.pad(x, (PAD, PAD, PAD, PAD))
    ar = torch.arange(32, device=x.device)
    rows = (oy.to(x.device)[:, None] + ar)  # (B, 32)
    cols = (ox.to(x.device)[:, None] + ar)
    cols = torch.where(flip.to(x.device)[:, None], cols.flip(1), cols)
    bi = torch.arange(b, device=x.device)[:, None, None]
    out = xp.permute(0, 2, 3, 1)[bi, rows[:, :, None], cols[:, None, :]]  # (B, 32, 32, 3)
    return out.permute(0, 3, 1, 2).contiguous()


class Augmenter:
    def __init__(self, seed: int):
        self.g = torch.Generator().manual_seed(seed)

    def __call__(self, x_uint8: torch.Tensor) -> torch.Tensor:
        b = x_uint8.shape[0]
        oy = torch.randint(0, 2 * PAD + 1, (b,), generator=self.g)
        ox = torch.randint(0, 2 * PAD + 1, (b,), generator=self.g)
        flip = torch.rand(b, generator=self.g) < 0.5
        return normalize(crop_flip(to_float(x_uint8), oy, ox, flip))


def plain(x_uint8: torch.Tensor) -> torch.Tensor:
    """Test-time transform: ToTensor + Normalize."""
    return normalize(to_float(x_uint8))
