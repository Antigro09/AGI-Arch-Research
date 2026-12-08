"""Round 4 (results/round4/DECLARATION.md): the round-3 audited replay arm, with options.

The learner is still the unchanged `Replay` of arms.py. Audit sets are still only measured:
nothing gates, blends or reverts, and nothing in the run reads the audit outcomes. The
disjointness checks of round 3 (`AuditedReplay`) are inherited and stay on.

Options (cfg keys beyond round 3's):
  r4_audit_per_task  audit examples per task.
  r4_codec           "u8": inputs as they are, 785 bytes per stored example (round 3).
                     "b1": the system reduces every input to 1 bit per pixel (pixel >= 128)
                     before the model sees it. Training rows, replayed rows, audit rows and
                     test rows all go through the same reduction, so a floor measured on
                     stored 1-bit audit examples is a floor for the system that is tested.
                     A stored 1-bit example costs 99 bytes (98 for pixels, 1 for the label).
  r4_replay_bytes    bytes charged per replay slot: 785 (default), or 99 with codec "b1".
                     At 99 the buffer really is stored at 98 bytes per row (PackedRows)
                     plus the label, so the charge is what is held, not what could be.

Memory is counted in bytes against M * 785: replay slots * r4_replay_bytes plus
audit examples * (785 or 99).
"""
from __future__ import annotations

import numpy as np

from arms import EXAMPLE_BYTES, Replay
from arms_round3 import AuditedReplay, AuditLeakError, audit_order, untag
from gate import int_predict

ARM_NAME = "r4"
B1_BYTES = 99  # 784 bits = 98 bytes, plus one label byte
STORED_BYTES = {"u8": EXAMPLE_BYTES, "b1": B1_BYTES}
B1_THRESHOLD = 128  # fixed, not tuned


def encode_b1(x_uint8) -> np.ndarray:
    """1 bit per pixel, written back as 0 or 255 so the unchanged model code can read it."""
    return np.where(np.asarray(x_uint8) >= B1_THRESHOLD, 255, 0).astype(np.uint8)


def pack_b1(x_b1) -> np.ndarray:
    """(n, 784) rows of 0/255 -> (n, 98) bytes. This is what is stored."""
    return np.packbits(np.asarray(x_b1) >= B1_THRESHOLD, axis=1)


def unpack_b1(packed) -> np.ndarray:
    return (np.unpackbits(np.asarray(packed), axis=1)[:, :784] * 255).astype(np.uint8)


class PackedRows:
    """Replay rows held at 1 bit per pixel: 98 bytes each. It stands in for the (capacity,
    784) array of the unchanged `Replay` learner, which only ever writes one row at a time
    and reads rows by index. A row read back is the 0/255 row that was written, so the
    learner trains on exactly what it would with an unpacked buffer of the same capacity.
    Writing a row that is not 0/255 is an error: nothing but 1-bit rows fits."""

    def __init__(self, capacity: int):
        self.data = np.zeros((int(capacity), 98), dtype=np.uint8)

    def __setitem__(self, i, x):
        x = np.asarray(x)
        if x.shape[-1] != 784 or not np.isin(x, (0, 255)).all():
            raise ValueError("only 784-pixel rows of 0/255 can be stored at 1 bit per pixel")
        self.data[i] = np.packbits(x >= B1_THRESHOLD, axis=-1)

    def __getitem__(self, i):
        return (np.unpackbits(self.data[i], axis=-1)[..., :784] * 255).astype(np.uint8)

    def __len__(self):
        return len(self.data)

    @property
    def nbytes(self) -> int:
        return int(self.data.nbytes)


class Round4Arm(AuditedReplay):
    name = ARM_NAME

    def __init__(self, cfg, rng, ledger):
        M, T = cfg["memory"], cfg["n_tasks"]
        self.codec = cfg.get("r4_codec", "u8")
        if self.codec not in STORED_BYTES:
            raise ValueError(f"unknown codec {self.codec!r}")
        self.audit_bytes = STORED_BYTES[self.codec]
        self.replay_bytes = int(cfg.get("r4_replay_bytes", EXAMPLE_BYTES))
        if self.replay_bytes not in (EXAMPLE_BYTES, self.audit_bytes):
            raise ValueError(f"replay slots cost 785 bytes, or {self.audit_bytes} with codec {self.codec}")
        a = int(cfg["r4_audit_per_task"])
        self.bytes_budget = int(M * EXAMPLE_BYTES)
        capacity = (self.bytes_budget - a * T * self.audit_bytes) // self.replay_bytes
        if a < 1 or capacity < 1:
            raise ValueError(f"{ARM_NAME} infeasible at M={M}: audit/task={a}, replay slots={capacity}")
        Replay.__init__(self, cfg, rng, ledger, capacity=capacity)
        if self.replay_bytes == B1_BYTES:
            self.bx = PackedRows(capacity)  # 98 bytes per row held, 1 more charged for the label
        # the same state AuditedReplay.__init__ sets up (tests compare the two arms)
        self.audit_per_task = a
        self.audit_seed = int(cfg["r3_audit_seed"])
        n_ids = int(cfg["r3_n_example_ids"])
        self.trained = np.zeros(n_ids, dtype=bool)
        self.is_audit = np.zeros(n_ids, dtype=bool)
        self.audits = {}
        self.audit_pool_rows = {}
        self.audit_counts = []
        self.audit_outcomes = []  # per finished task: packed 0/1 outcomes in storage order
        self.bounds_declared = T * (T + 1) // 2
        self.bounds_used = 0
        self.rows_checked = 0
        self.buffer_rows_checked = 0
        self.audit_rows_checked = 0

    # --- the system's fixed input reduction ---------------------------------------------
    def _enc(self, x_uint8):
        return encode_b1(x_uint8) if self.codec == "b1" else x_uint8

    def step(self, xb, yb):
        # Reduced before anything else, so training and the replay buffer only ever see
        # what the system sees. _sgd (inherited) still checks every row for audit ids.
        super().step(self._enc(xb), yb)

    def _check_buffer(self):
        super()._check_buffer()
        if self.codec == "b1" and not np.isin(self.bx[: self.filled], (0, 255)).all():
            raise RuntimeError("the replay buffer holds a value that does not fit in 1 bit")

    # --- audit: draw once per task, store in the declared format, then only count --------
    def end_task(self, t, task):
        pool_ids, pool_y = untag(task.y_pool)
        rows = audit_order(self.audit_seed, t, len(pool_y))[: self.audit_per_task]
        ids = pool_ids[rows]
        if len(ids) != self.audit_per_task:
            raise ValueError(f"audit pool of task {t} has only {len(pool_y)} examples")
        if self.trained[ids].any():
            bad = ids[self.trained[ids]]
            raise AuditLeakError(
                f"{len(bad)} drawn audit example(s) were already trained on, first ids {bad[:5].tolist()}"
            )
        if self.is_audit[ids].any():
            raise AuditLeakError("an example was drawn into two audit sets")
        self.is_audit[ids] = True
        self.audit_rows_checked += len(ids)
        x = self._enc(task.x_pool[rows])
        self.audits[t] = (pack_b1(x) if self.codec == "b1" else x, pool_y[rows], ids)
        self.audit_pool_rows[t] = rows
        self._check_buffer()

        q = self._q()
        correct, outcomes = {}, {}
        for j in sorted(self.audits):
            stored, ya, _ = self.audits[j]
            xa = unpack_b1(stored) if self.codec == "b1" else stored
            self.ledger.charge(len(ya))
            self.bounds_used += 1
            ok = int_predict(q, xa) == ya
            correct[str(j)] = int(ok.sum())
            outcomes[str(j)] = np.packbits(ok).tobytes().hex()
        if self.bounds_used > self.bounds_declared:
            raise RuntimeError("more floors computed than were declared before the run")
        self.audit_counts.append({"after_task": t, "correct": correct})
        self.audit_outcomes.append({"after_task": t, "n": self.audit_per_task, "outcomes": outcomes})

    # --- the measured system ------------------------------------------------------------
    def predict(self, x_uint8):
        return int_predict(self._q(), self._enc(x_uint8))

    def bytes_used(self) -> dict:
        audit = self.audit_per_task * self.cfg["n_tasks"] * self.audit_bytes
        replay = int(self.capacity) * self.replay_bytes
        # pixels actually held by the buffer, without labels: never more than is charged
        held = int(self.bx.nbytes)
        if held + int(self.capacity) > replay:
            raise RuntimeError(f"the replay buffer holds {held} bytes of pixels but is charged {replay}")
        return {"replay": replay, "audit": audit, "total": replay + audit, "budget": self.bytes_budget,
                "replay_pixel_bytes_held": held}

    def memory_bytes(self):
        used = self.bytes_used()
        if used["total"] > used["budget"]:
            raise RuntimeError(f"memory over budget: {used}")
        return int(used["total"])

    def extra(self):
        out = super().extra()
        out.update(
            codec=self.codec,
            audit_bytes_per_example=self.audit_bytes,
            replay_bytes_per_slot=self.replay_bytes,
            bytes=self.bytes_used(),
            audit_outcomes=self.audit_outcomes,
        )
        return out


def unpack_outcomes(hex_string: str, n: int) -> np.ndarray:
    """Inverse of the packing in end_task: n outcomes (1 = correct) in storage order."""
    raw = np.frombuffer(bytes.fromhex(hex_string), dtype=np.uint8)
    if len(raw) != (n + 7) // 8:
        raise ValueError(f"{len(raw)} stored bytes do not hold exactly {n} outcomes")
    bits = np.unpackbits(raw)
    if bits[n:].any():
        raise ValueError("padding bits are set")
    return bits[:n]
