"""What the learner stores and what the network sees.

ImageRep (from-scratch ResNet-18, the standard protocol):
  stream(x)  = normalize(augment(x))        augmented stream batch
  store(x)   = x                            raw uint8 image, 3072 bytes
  replay(s)  = normalize(augment(s))        independent augmentation of the stored image
  eval(x)    = normalize(x)

FeatureRep (frozen encoder E, trainable head h; the "cheap storage" lever):
  stream(x)  = D(Q(E(normalize(augment(x)))))     augmentation before the frozen encoder
  store(x)   = Q(E(normalize(x)))                 quantised feature code
  replay(s)  = D(s)                               no augmentation of a stored feature
  eval(x)    = D(Q(E(normalize(x))))              matched inference: the deployed system
                                                  quantises its own features, so accuracy
                                                  measured on stored codes is accuracy of
                                                  the deployed system on those images.

Quantisers (Q, D) and their byte cost per item and fixed overhead:
  fp32   4 d bytes                     no overhead
  fp16   2 d bytes                     no overhead
  int8   d bytes                       per-dimension scale and offset (8 d bytes, fp32)
  int4   d / 2 bytes                   per-dimension scale and offset (8 d bytes)
  bit1   d / 8 bytes                   per-dimension threshold and two levels (12 d bytes)

The quantiser's parameters are fitted once, on the first task's training features only
(never on later tasks, never on the audit pool, never on test), then frozen and charged.
"""
from __future__ import annotations

import torch

from augment import Augmenter, normalize, plain, to_float
from budget import IMAGE_BYTES


class ImageRep:
    kind = "image"

    def __init__(self, seed: int, device):
        self.aug = Augmenter(seed)
        self.device = device

    def stream(self, x):
        return self.aug(x)

    def store(self, x):
        return x

    def replay(self, s):
        return self.aug(s)

    def eval(self, x):
        return plain(x.to(self.device))

    def bytes_per_item(self) -> float:
        return IMAGE_BYTES

    def fixed_bytes(self) -> int:
        return 0


class Quantizer:
    BITS = {"fp32": 32, "fp16": 16, "int8": 8, "int4": 4, "bit1": 1}

    def __init__(self, kind: str, dim: int):
        if kind not in self.BITS:
            raise ValueError(kind)
        self.kind, self.dim = kind, dim
        self.fitted = kind in ("fp32", "fp16")
        self.lo = self.scale = self.thr = self.lvl0 = self.lvl1 = None

    def fit(self, z: torch.Tensor) -> None:
        """Fit on first-task training features only. Called once."""
        if self.fitted:
            raise RuntimeError("the quantiser is fitted once and then frozen")
        z = z.float()
        if self.kind in ("int8", "int4"):
            levels = 2 ** self.BITS[self.kind] - 1
            lo, hi = z.min(0).values, z.max(0).values
            self.lo, self.scale = lo, torch.clamp((hi - lo) / levels, min=1e-8)
        else:  # bit1: threshold at the per-dim median, levels = conditional means
            thr = z.median(0).values
            above = z > thr
            cnt1 = above.sum(0).clamp(min=1)
            cnt0 = (~above).sum(0).clamp(min=1)
            self.thr = thr
            self.lvl1 = (z * above).sum(0) / cnt1
            self.lvl0 = (z * ~above).sum(0) / cnt0
        self.fitted = True

    def encode(self, z: torch.Tensor) -> torch.Tensor:
        if not self.fitted:
            raise RuntimeError("quantiser not fitted")
        if self.kind == "fp32":
            return z.float()
        if self.kind == "fp16":
            return z.half()
        if self.kind in ("int8", "int4"):
            levels = 2 ** self.BITS[self.kind] - 1
            q = torch.round((z - self.lo.to(z.device)) / self.scale.to(z.device)).clamp(0, levels)
            return q.to(torch.uint8)  # int4 codes are held one per byte in memory, charged at 4 bits
        return (z > self.thr.to(z.device)).to(torch.uint8)

    def decode(self, s: torch.Tensor) -> torch.Tensor:
        if self.kind in ("fp32", "fp16"):
            return s.float()
        if self.kind in ("int8", "int4"):
            return s.float() * self.scale.to(s.device) + self.lo.to(s.device)
        b = s.bool()
        return torch.where(b, self.lvl1.to(s.device), self.lvl0.to(s.device))

    def bytes_per_item(self) -> float:
        return self.dim * self.BITS[self.kind] / 8

    def fixed_bytes(self) -> int:
        if self.kind in ("fp32", "fp16"):
            return 0
        if self.kind in ("int8", "int4"):
            return 8 * self.dim
        return 12 * self.dim


class FeatureRep:
    kind = "feature"

    def __init__(self, encoder, quantizer: Quantizer, seed: int, device, augment_stream: bool = True):
        self.enc = encoder.eval().to(device)
        for p in self.enc.parameters():
            p.requires_grad_(False)
        self.q = quantizer
        self.aug = Augmenter(seed)
        self.augment_stream = augment_stream
        self.device = device

    @torch.no_grad()
    def _feat(self, xn):
        return self.enc(xn)

    @torch.no_grad()
    def stream(self, x):
        xn = self.aug(x) if self.augment_stream else plain(x)
        return self.q.decode(self.q.encode(self._feat(xn)))

    @torch.no_grad()
    def store(self, x):
        return self.q.encode(self._feat(plain(x)))

    def replay(self, s):
        return self.q.decode(s)

    @torch.no_grad()
    def eval(self, x):
        return self.q.decode(self.q.encode(self._feat(plain(x.to(self.device)))))

    def bytes_per_item(self) -> float:
        return self.q.bytes_per_item()

    def fixed_bytes(self) -> int:
        return self.q.fixed_bytes()


__all__ = ["ImageRep", "FeatureRep", "Quantizer", "normalize", "to_float"]
