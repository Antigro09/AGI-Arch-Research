"""Baselines for Phase 1, written to match Mammoth's implementations step for step.

  sgd     fine-tuning, lower bound
  joint   one network trained offline on the union of all tasks, upper bound
  er      experience replay, reservoir buffer; Mammoth `er`: the replay batch is
          concatenated to the stream batch, one forward pass, one cross-entropy
  derpp   DER++; Mammoth `derpp`: CE on the stream + alpha * MSE(logits) on one replay
          batch + beta * CE on a second, independent replay batch. Logits are stored at
          insertion, computed on the augmented stream input, as in Mammoth
  er_ace  ER-ACE; Mammoth `er_ace` as of the X-DER release (commit 0d727a7, 2022): from the
          second task on, the stream loss masks every logit not of a class present in the
          batch, except classes from max(seen class) upward; replay CE on all logits

Each observe() is one optimiser step on one stream batch. Stream inputs and replayed inputs
are augmented independently. The buffer holds unaugmented uint8 images (image mode) or
stored representations (feature mode, see representations.py).
"""
from __future__ import annotations

import numpy as np
import torch
import torch.nn.functional as F


class ReservoirBuffer:
    """Reservoir sampling (Vitter's algorithm R), as Mammoth's Buffer. Storage on `device`."""

    def __init__(self, capacity: int, seed: int, device):
        self.capacity = int(capacity)
        self.rng = np.random.default_rng([seed, 7])
        self.device = device
        self.num_seen = 0
        self.x = self.y = self.logits = None
        self.n = 0

    def _init(self, x, y, logits):
        self.x = torch.empty((self.capacity, *x.shape[1:]), dtype=x.dtype, device=self.device)
        self.y = torch.empty((self.capacity,), dtype=torch.long, device=self.device)
        if logits is not None:
            self.logits = torch.empty((self.capacity, logits.shape[1]), dtype=torch.float32, device=self.device)

    def add(self, x, y, logits=None):
        if self.capacity == 0:
            return
        if self.x is None:
            self._init(x, y, logits)
        slot = {}  # buffer slot -> batch row; a later row overwrites an earlier one, as in a loop
        for i in range(x.shape[0]):
            if self.num_seen < self.capacity:
                j = self.num_seen
                self.n += 1
            else:
                r = int(self.rng.integers(0, self.num_seen + 1))
                j = r if r < self.capacity else -1
            self.num_seen += 1
            if j >= 0:
                slot[j] = i
        if slot:
            js = torch.as_tensor(list(slot.keys()), device=self.device)
            rows = torch.as_tensor(list(slot.values()), device=x.device)
            self.x[js] = x[rows].to(self.device)
            self.y[js] = y[rows].to(self.device)
            if logits is not None:
                self.logits[js] = logits[rows].to(self.device)

    def __len__(self):
        return self.n

    def sample(self, size: int):
        k = min(size, self.n)
        idx = torch.as_tensor(self.rng.choice(self.n, size=k, replace=False), device=self.device)
        lg = self.logits[idx] if self.logits is not None else None
        return self.x[idx], self.y[idx], lg


class Learner:
    """One continual learner. `rep` turns raw uint8 stream batches into network inputs and
    stored items into replay inputs (representations.py)."""

    def __init__(self, method: str, net, rep, cfg: dict, buffer: ReservoirBuffer | None, num_classes: int):
        self.method, self.net, self.rep, self.cfg, self.buffer = method, net, rep, cfg, buffer
        self.num_classes = num_classes
        self.task = 0
        self.seen = torch.tensor([], dtype=torch.long)

    def begin_task(self, t: int):
        self.task = t

    def observe(self, opt, x_raw, y):
        m, cfg = self.method, self.cfg
        inputs = self.rep.stream(x_raw)
        opt.zero_grad(set_to_none=True)
        if m in ("sgd", "joint"):
            loss = F.cross_entropy(self.net(inputs), y)
        elif m == "er":
            if len(self.buffer):
                bx, by, _ = self.buffer.sample(cfg["minibatch_size"])
                out = self.net(torch.cat([inputs, self.rep.replay(bx)]))
                loss = F.cross_entropy(out, torch.cat([y, by]))
            else:
                loss = F.cross_entropy(self.net(inputs), y)
        elif m == "derpp":
            out = self.net(inputs)
            loss = F.cross_entropy(out, y)
            if len(self.buffer):
                bx, _, bl = self.buffer.sample(cfg["minibatch_size"])
                loss = loss + cfg["alpha"] * F.mse_loss(self.net(self.rep.replay(bx)), bl)
                bx, by, _ = self.buffer.sample(cfg["minibatch_size"])
                loss = loss + cfg["beta"] * F.cross_entropy(self.net(self.rep.replay(bx)), by)
        elif m == "er_ace":
            present = y.unique().cpu()
            self.seen = torch.cat([self.seen, present]).unique()
            logits = self.net(inputs)
            if self.task > 0:
                mask = ace_mask(present, int(self.seen.max()), self.num_classes, logits.shape[0], logits.device)
                logits = logits.masked_fill(~mask, torch.finfo(logits.dtype).min)
            loss = F.cross_entropy(logits, y)
            if self.task > 0 and len(self.buffer):
                bx, by, _ = self.buffer.sample(cfg["minibatch_size"])
                loss = loss + F.cross_entropy(self.net(self.rep.replay(bx)), by)
        else:
            raise ValueError(m)
        loss.backward()
        opt.step()
        if self.buffer is not None and m in ("er", "derpp", "er_ace"):
            lg = out.detach().float() if m == "derpp" else None
            self.buffer.add(self.rep.store(x_raw), y, lg)
        return float(loss.detach())


def ace_mask(present: torch.Tensor, seen_max: int, num_classes: int, batch: int, device) -> torch.Tensor:
    """Mammoth 2022 ER-ACE mask: classes present in the batch, plus every class index from
    the largest seen class upward (`if seen.max() < num_classes - 1: mask[:, seen.max():] = 1`)."""
    keep = torch.zeros(num_classes, dtype=torch.bool)
    keep[present] = True
    if seen_max < num_classes - 1:
        keep[seen_max:] = True
    return keep.to(device).unsqueeze(0).expand(batch, -1)


@torch.no_grad()
def evaluate(net, rep, tasks_eval, n_tasks_seen: int, classes_per_task: int, batch: int = 500, correct_out=None):
    """Per task j < n_tasks_seen: class-IL accuracy over the classes seen so far (Mammoth's
    evaluate), class-IL over all 100 logits, and task-IL. Returns three lists of floats.
    If `correct_out` is a dict, the per-example outcomes of the first metric (the deployed
    system: argmax over the classes seen so far) are appended to it per task, in data order."""
    net.eval()
    n_seen = n_tasks_seen * classes_per_task
    cil, cil_full, til = [], [], []
    for j in range(n_tasks_seen):
        x, y = tasks_eval[j]
        c1 = c2 = c3 = 0
        for s in range(0, len(y), batch):
            out = net(rep.eval(x[s:s + batch]))
            yy = y[s:s + batch]
            hit = out[:, :n_seen].argmax(1) == yy
            c1 += int(hit.sum())
            if correct_out is not None:
                correct_out.setdefault(j, []).append(hit.cpu().numpy())
            c2 += int((out.argmax(1) == yy).sum())
            lo = j * classes_per_task
            c3 += int((out[:, lo:lo + classes_per_task].argmax(1) + lo == yy).sum())
        cil.append(c1 / len(y))
        cil_full.append(c2 / len(y))
        til.append(c3 / len(y))
    net.train()
    return cil, cil_full, til
