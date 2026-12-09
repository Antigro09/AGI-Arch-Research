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

Memory is counted in bytes against M stored raw examples (M * 785 on MNIST): replay slots *
r4_replay_bytes plus audit examples * (785 or 99). With r4_charged, see below.

Added by addendum 1 to the declaration (results/round4/DECLARATION_ADDENDUM_1.md):
  r4_charged         True: the variant also pays for the id of every stored example (4
                     bytes), for the audit outcome log (1 bit per audit example per floor)
                     and for the count of each floor (2 bytes). Labels are then held in 1
                     byte and ids in 4, the log as packed bits, and bytes_used() fails the
                     run if more is held than is charged. Only with codec "b1" and 1-bit
                     replay rows.
  r4_input_dim       values per input (784 for MNIST, 3072 for CIFAR-10). A raw example
                     costs r4_input_dim + 1 bytes, a 1-bit example r4_input_dim / 8 + 1,
                     and total memory is M * (r4_input_dim + 1) bytes.
`ControlReplay` is the uncertified control of the addendum: the same replay learner on the
same 1-bit rows, with every byte of the budget in the replay buffer and no audit.
"""
from __future__ import annotations

import numpy as np
import torch
import torch.nn as nn

from arms import EXAMPLE_BYTES, Arm, Replay
from arms_round3 import AuditedReplay, AuditLeakError, audit_order, tag_labels, untag
from gate import int_predict

ARM_NAME = "r4"
B1_BYTES = 99  # 784 bits = 98 bytes, plus one label byte
STORED_BYTES = {"u8": EXAMPLE_BYTES, "b1": B1_BYTES}
B1_THRESHOLD = 128  # fixed, not tuned
MNIST_DIM = 784
ID_BYTES = 4  # a stored example id, as one 4-byte unsigned integer (addendum 1, section A)
COUNT_BYTES = 2  # the count of correct audit examples of one floor
CONTROL_NAME = "r4_control"


def b1_bytes(input_dim: int) -> int:
    """Bytes of one stored 1-bit example: its packed input values plus one label byte."""
    return (int(input_dim) + 7) // 8 + 1


def make_mlp(input_dim: int, hidden: int) -> nn.Sequential:
    """arms.make_model with another input width (the hidden layers and the head are the same)."""
    return nn.Sequential(
        nn.Linear(input_dim, hidden), nn.ReLU(), nn.Linear(hidden, hidden), nn.ReLU(), nn.Linear(hidden, 10)
    )


def _widen(arm, input_dim: int):
    """Replace the 784-input model that arms.Arm built by one with `input_dim` inputs, with a
    fresh Adam optimiser at the same learning rate. Nothing is done for 784 inputs, so the
    MNIST runs are bit for bit what they were."""
    if input_dim != MNIST_DIM:
        arm.model = make_mlp(input_dim, arm.cfg["hidden"])
        arm.opt = torch.optim.Adam(arm.model.parameters(), lr=arm.cfg["lr"])


def encode_b1(x_uint8) -> np.ndarray:
    """1 bit per pixel, written back as 0 or 255 so the unchanged model code can read it."""
    return np.where(np.asarray(x_uint8) >= B1_THRESHOLD, 255, 0).astype(np.uint8)


def pack_b1(x_b1) -> np.ndarray:
    """(n, d) rows of 0/255 -> (n, ceil(d / 8)) bytes: (n, 98) for MNIST. This is what is stored."""
    return np.packbits(np.asarray(x_b1) >= B1_THRESHOLD, axis=1)


def unpack_b1(packed, n_bits: int = MNIST_DIM) -> np.ndarray:
    return (np.unpackbits(np.asarray(packed), axis=1)[:, :n_bits] * 255).astype(np.uint8)


class PackedRows:
    """Replay rows held at 1 bit per pixel: 98 bytes each. It stands in for the (capacity,
    784) array of the unchanged `Replay` learner, which only ever writes one row at a time
    and reads rows by index. A row read back is the 0/255 row that was written, so the
    learner trains on exactly what it would with an unpacked buffer of the same capacity.
    Writing a row that is not 0/255 is an error: nothing but 1-bit rows fits."""

    def __init__(self, capacity: int, n_bits: int = MNIST_DIM):
        self.n_bits = int(n_bits)
        self.data = np.zeros((int(capacity), (self.n_bits + 7) // 8), dtype=np.uint8)

    def __setitem__(self, i, x):
        x = np.asarray(x)
        if x.shape[-1] != self.n_bits or not np.isin(x, (0, 255)).all():
            raise ValueError(f"only {self.n_bits}-value rows of 0/255 can be stored at 1 bit per value")
        self.data[i] = np.packbits(x >= B1_THRESHOLD, axis=-1)

    def __getitem__(self, i):
        return (np.unpackbits(self.data[i], axis=-1)[..., : self.n_bits] * 255).astype(np.uint8)

    def __len__(self):
        return len(self.data)

    @property
    def nbytes(self) -> int:
        return int(self.data.nbytes)


class PackedTags:
    """Replay labels with their example ids, held in 5 bytes per slot: the label in 1 byte
    and the id in one 4-byte unsigned integer. It stands in for the (capacity,) int64 array
    of tagged labels of the unchanged `Replay` learner, which writes one entry at a time and
    reads by index. An entry read back is the tagged label that was written."""

    def __init__(self, capacity: int):
        self.labels = np.zeros(int(capacity), dtype=np.uint8)
        self.ids = np.zeros(int(capacity), dtype=np.uint32)

    def __setitem__(self, i, tagged):
        ids, y = untag(tagged)
        if (np.asarray(ids) > np.iinfo(np.uint32).max).any():
            raise ValueError("an example id does not fit in 4 bytes")
        self.labels[i], self.ids[i] = y, ids

    def __getitem__(self, i):
        return tag_labels(self.labels[i], self.ids[i])

    def __len__(self):
        return len(self.labels)

    @property
    def nbytes(self) -> int:
        return int(self.labels.nbytes + self.ids.nbytes)


class Round4Arm(AuditedReplay):
    name = ARM_NAME

    def __init__(self, cfg, rng, ledger):
        M, T = cfg["memory"], cfg["n_tasks"]
        self.codec = cfg.get("r4_codec", "u8")
        if self.codec not in STORED_BYTES:
            raise ValueError(f"unknown codec {self.codec!r}")
        self.input_dim = int(cfg.get("r4_input_dim", MNIST_DIM))
        self.example_bytes = self.input_dim + 1  # a raw example: one byte per value plus the label
        self.audit_bytes = self.example_bytes if self.codec == "u8" else b1_bytes(self.input_dim)
        self.replay_bytes = int(cfg.get("r4_replay_bytes", self.example_bytes))
        if self.replay_bytes not in (self.example_bytes, self.audit_bytes):
            raise ValueError(
                f"replay slots cost {self.example_bytes} bytes, or {self.audit_bytes} with codec {self.codec}"
            )
        a = int(cfg["r4_audit_per_task"])
        self.bytes_budget = int(M * self.example_bytes)
        self.charged = bool(cfg.get("r4_charged", False))
        n_floors = T * (T + 1) // 2
        if self.charged:
            if self.codec != "b1" or self.replay_bytes != self.audit_bytes:
                raise ValueError("charged accounting is defined for 1-bit audit and replay rows only")
            if a >= 1 << (8 * COUNT_BYTES):
                raise ValueError(f"a count of up to {a} correct audit examples does not fit in {COUNT_BYTES} bytes")
            self.id_bytes = ID_BYTES
            self.log_bytes = n_floors * ((a + 7) // 8)
            self.count_bytes = n_floors * COUNT_BYTES
        else:
            self.id_bytes = self.log_bytes = self.count_bytes = 0
        self.slot_bytes = self.replay_bytes + self.id_bytes  # what one replay slot is charged
        self.audit_example_bytes = self.audit_bytes + self.id_bytes  # what one audit example is charged
        capacity = (
            self.bytes_budget - a * T * self.audit_example_bytes - self.log_bytes - self.count_bytes
        ) // self.slot_bytes
        if a < 1 or capacity < 1:
            raise ValueError(f"{ARM_NAME} infeasible at M={M}: audit/task={a}, replay slots={capacity}")
        Replay.__init__(self, cfg, rng, ledger, capacity=capacity)
        _widen(self, self.input_dim)
        if self.codec == "b1" and self.replay_bytes == self.audit_bytes:
            # packed pixels per row held, 1 more byte charged for the label
            self.bx = PackedRows(capacity, self.input_dim)
        elif self.input_dim != MNIST_DIM:
            self.bx = np.zeros((capacity, self.input_dim), dtype=np.uint8)
        if self.charged:
            self.by = PackedTags(capacity)  # label in 1 byte, id in 4: what a slot is charged
            self.log = np.zeros((n_floors, (a + 7) // 8), dtype=np.uint8)  # outcome log, as charged
            self.counts = np.zeros(n_floors, dtype=np.uint16)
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
        if self.charged:
            # held as charged: packed pixels, the label in 1 byte, the id in 4. The pool rows
            # that were drawn are not kept; audit_order gives them again from the seed.
            self.audits[t] = (pack_b1(x), pool_y[rows].astype(np.uint8), ids.astype(np.uint32))
        else:
            self.audits[t] = (pack_b1(x) if self.codec == "b1" else x, pool_y[rows], ids)
            self.audit_pool_rows[t] = rows
        self._check_buffer()

        q = self._q()
        correct, outcomes = {}, {}
        for j in sorted(self.audits):
            stored, ya, _ = self.audits[j]
            xa = unpack_b1(stored, self.input_dim) if self.codec == "b1" else stored
            self.ledger.charge(len(ya))
            self.bounds_used += 1
            ok = int_predict(q, xa) == ya
            if self.charged:  # into the log and the counts that are charged
                if self.bounds_used > self.bounds_declared:
                    raise RuntimeError("more floors computed than were declared before the run")
                k = self.bounds_used - 1
                self.log[k] = np.packbits(ok)
                self.counts[k] = int(ok.sum())
            else:
                correct[str(j)] = int(ok.sum())
                outcomes[str(j)] = np.packbits(ok).tobytes().hex()
        if self.bounds_used > self.bounds_declared:
            raise RuntimeError("more floors computed than were declared before the run")
        if not self.charged:
            self.audit_counts.append({"after_task": t, "correct": correct})
            self.audit_outcomes.append({"after_task": t, "n": self.audit_per_task, "outcomes": outcomes})

    def _records_from_log(self):
        """The charged log and counts in the format the uncharged runs record them in. Row k
        is the k-th floor of the run: after task t, tasks 0 to t in order. So which row is
        which follows from the row number, and nothing is held to say it."""
        counts, outcomes = {}, {}
        order = [(t, j) for t in range(self.cfg["n_tasks"]) for j in range(t + 1)]
        for k, (t, j) in enumerate(order[: self.bounds_used]):
            counts.setdefault(t, {})[str(j)] = int(self.counts[k])
            outcomes.setdefault(t, {})[str(j)] = self.log[k].tobytes().hex()
        return (
            [{"after_task": t, "correct": c} for t, c in counts.items()],
            [{"after_task": t, "n": self.audit_per_task, "outcomes": o} for t, o in outcomes.items()],
        )

    # --- the measured system ------------------------------------------------------------
    def predict(self, x_uint8):
        return int_predict(self._q(), self._enc(x_uint8))

    def bytes_used(self) -> dict:
        audit = self.audit_per_task * self.cfg["n_tasks"] * self.audit_example_bytes
        replay = int(self.capacity) * self.slot_bytes
        # pixels actually held by the buffer, without labels: never more than is charged
        held = int(self.bx.nbytes)
        if not self.charged:
            if held + int(self.capacity) > replay:
                raise RuntimeError(f"the replay buffer holds {held} bytes of pixels but is charged {replay}")
            return {"replay": replay, "audit": audit, "total": replay + audit, "budget": self.bytes_budget,
                    "replay_pixel_bytes_held": held}
        # Charged accounting: every item is compared with what is really held.
        held_items = {
            "replay": held + self.by.nbytes,
            "audit": int(sum(x.nbytes + y.nbytes + ids.nbytes for x, y, ids in self.audits.values())),
            "outcome_log": int(self.log.nbytes),
            "counts": int(self.counts.nbytes),
        }
        charged = {"replay": replay, "audit": audit, "outcome_log": self.log_bytes, "counts": self.count_bytes}
        for item, h in held_items.items():
            if h > charged[item]:
                raise RuntimeError(f"{item}: {h} bytes held but {charged[item]} charged")
        return {
            **charged,
            "total": int(sum(charged.values())),
            "budget": self.bytes_budget,
            "replay_pixel_bytes_held": held,
            "held": held_items,
            "of_which_ids": (int(self.capacity) + self.audit_per_task * self.cfg["n_tasks"]) * self.id_bytes,
            # the checker's two lookup tables: reported, not charged (addendum 1, section A)
            "assertion_tables_not_charged": int(self.trained.nbytes + self.is_audit.nbytes),
        }

    def memory_bytes(self):
        used = self.bytes_used()
        if used["total"] > used["budget"]:
            raise RuntimeError(f"memory over budget: {used}")
        return int(used["total"])

    def extra(self):
        if self.charged:
            self.audit_counts, self.audit_outcomes = self._records_from_log()
        out = super().extra()
        out.update(
            codec=self.codec,
            audit_bytes_per_example=self.audit_bytes,
            replay_bytes_per_slot=self.replay_bytes,
            bytes=self.bytes_used(),
            audit_outcomes=self.audit_outcomes,
        )
        if self.charged or self.input_dim != MNIST_DIM:
            out.update(charged=self.charged, input_dim=self.input_dim, id_bytes_per_example=self.id_bytes,
                       charged_bytes_per_replay_slot=self.slot_bytes,
                       charged_bytes_per_audit_example=self.audit_example_bytes)
        return out


class ControlReplay(Replay):
    """The uncertified control (addendum 1, section B): the unchanged replay learner on the
    same 1-bit inputs as the variant, with every byte of the budget in the replay buffer.
    No audit sets, no example ids, no outcome log, no floors. It predicts with the float
    model, as the harness's replay arm does. Rows are held packed and labels in 1 byte, so
    what is charged is what is held."""

    name = CONTROL_NAME

    def __init__(self, cfg, rng, ledger):
        self.input_dim = int(cfg.get("r4_input_dim", MNIST_DIM))
        self.row_bytes = b1_bytes(self.input_dim)
        self.bytes_budget = int(cfg["memory"] * (self.input_dim + 1))
        capacity = self.bytes_budget // self.row_bytes
        super().__init__(cfg, rng, ledger, capacity=capacity)
        _widen(self, self.input_dim)
        self.bx = PackedRows(capacity, self.input_dim)
        self.by = np.zeros(capacity, dtype=np.uint8)

    def step(self, xb, yb):
        super().step(encode_b1(xb), yb)

    def predict(self, x_uint8):
        return Arm.predict(self, encode_b1(x_uint8))

    def bytes_used(self) -> dict:
        charged = int(self.capacity) * self.row_bytes
        held = int(self.bx.nbytes + self.by.nbytes)
        if held > charged:
            raise RuntimeError(f"the replay buffer holds {held} bytes but is charged {charged}")
        return {"replay": charged, "audit": 0, "total": charged, "budget": self.bytes_budget, "held": {"replay": held}}

    def memory_bytes(self):
        used = self.bytes_used()
        if used["total"] > used["budget"]:
            raise RuntimeError(f"memory over budget: {used}")
        return int(used["total"])

    def extra(self):
        return {"codec": "b1", "input_dim": self.input_dim, "replay_capacity": int(self.capacity),
                "replay_bytes_per_slot": self.row_bytes, "bytes": self.bytes_used(), "certifies": "nothing"}


def unpack_outcomes(hex_string: str, n: int) -> np.ndarray:
    """Inverse of the packing in end_task: n outcomes (1 = correct) in storage order."""
    raw = np.frombuffer(bytes.fromhex(hex_string), dtype=np.uint8)
    if len(raw) != (n + 7) // 8:
        raise ValueError(f"{len(raw)} stored bytes do not hold exactly {n} outcomes")
    bits = np.unpackbits(raw)
    if bits[n:].any():
        raise ValueError("padding bits are set")
    return bits[:n]
