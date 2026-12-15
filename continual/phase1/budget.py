"""Byte ledger for Phase 1: every stored byte is charged.

Rules (README.md, "Budget accounting"):

1. A stored item is charged at the size of its stored representation, not at "one example".
   A raw CIFAR image is 3072 bytes; a label is 1 byte (100 classes fit in a uint8); a
   DER++ logit vector is 100 x 4 = 400 bytes in float32. Mammoth's "buffer 500" counts
   examples and ignores the logits; this ledger does not.
2. Fixed overheads are charged once: quantiser scales and offsets, codebooks, the audit
   generator's state, anything a decoder needs.
3. Model parameters. The trainable network that every arm of a comparison has is reported
   but not charged against the memory budget (every arm pays it equally). Anything one arm
   keeps that another does not is charged to that arm: a teacher copy, a Fisher matrix, a
   frozen encoder used by only some arms. A frozen pretrained encoder that all arms of a
   comparison share is reported as `shared_encoder_bytes`, and the comparison must say so.
4. Nothing is free because it is "only metadata": task boundaries an arm stores, per-task
   counters and audit outcomes are charged at their declared width.
"""
from __future__ import annotations

from dataclasses import dataclass, field

IMAGE_BYTES = 3072
LABEL_BYTES = 1


@dataclass
class Ledger:
    items: dict = field(default_factory=dict)  # name -> (count, bytes_each)
    fixed: dict = field(default_factory=dict)  # name -> bytes
    reported: dict = field(default_factory=dict)  # name -> bytes, not charged (shared by all arms)

    def add_items(self, name: str, count: int, bytes_each: float) -> None:
        self.items[name] = (int(count), float(bytes_each))

    def add_fixed(self, name: str, nbytes: int) -> None:
        self.fixed[name] = int(nbytes)

    def report(self, name: str, nbytes: int) -> None:
        self.reported[name] = int(nbytes)

    def charged(self) -> int:
        import math

        tot = sum(math.ceil(c * b) for c, b in self.items.values())
        return int(tot + sum(self.fixed.values()))

    def to_dict(self) -> dict:
        return {
            "items": {k: {"count": c, "bytes_each": b} for k, (c, b) in self.items.items()},
            "fixed": dict(self.fixed),
            "reported_not_charged": dict(self.reported),
            "charged_bytes": self.charged(),
        }


def param_bytes(net, bytes_per_param: int = 4) -> int:
    return sum(p.numel() for p in net.parameters()) * bytes_per_param


def buffer_capacity(budget_bytes: int, bytes_per_item: float) -> int:
    """How many items of a given stored size fit a byte budget (floor)."""
    return int(budget_bytes // bytes_per_item)


# Byte budgets that correspond to the standard example counts with raw images and labels.
# M examples of (image, label) = M * 3073 bytes. DER++ at the same byte budget holds fewer
# examples because it also stores logits.
def standard_budget(m_examples: int) -> int:
    return m_examples * (IMAGE_BYTES + LABEL_BYTES)
