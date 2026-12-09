"""Round 3 (results/round3/DECLARATION.md): replay with audit sets that only measure.

The learner is the unchanged `Replay` from arms.py with a buffer of M - a*T examples.
When a task finishes, `a` examples are drawn from its held-out pool and stored. At the end
of every task the current model is run on the audit set of every finished task and the
number correct is recorded. Nothing here gates, blends or reverts, and nothing in the run
reads the counts.

Disjointness is enforced, not assumed. Every label this arm receives carries the identity
of its example (`tag_labels`): task number and MNIST training-image index. `_sgd` is the
only place a gradient step happens, for new rows and replayed rows alike, so the check sits
there. The run fails with `AuditLeakError` if
  1. a training batch contains an example that is in an audit set already drawn,
  2. an audit set is drawn that contains an example already used in a training batch,
  3. the replay buffer holds an audit example at the end of a task.

arms.py, gate.py, data.py and run_dev.py are not modified.
"""
from __future__ import annotations

import numpy as np

from arms import EXAMPLE_BYTES, CertifiedBacktrackingReplay, Replay
from gate import int_predict

ARM_NAME = "r3_audit"
LABEL_BITS = 8
AUDIT_STREAM = 3  # first entry of the seed of the audit generator; keeps it off the learner's stream


class AuditLeakError(RuntimeError):
    """An audit example met the training path. Raised, never asserted, so `python -O`
    cannot switch it off."""


def tag_labels(y, example_ids) -> np.ndarray:
    """Pack an example id next to each label: (id << LABEL_BITS) | label."""
    y = np.asarray(y, dtype=np.int64)
    ids = np.asarray(example_ids, dtype=np.int64)
    if y.shape != ids.shape or (y < 0).any() or (y >= (1 << LABEL_BITS)).any() or (ids < 0).any():
        raise ValueError("labels or example ids out of range for tagging")
    return (ids << LABEL_BITS) | y


def untag(tagged) -> tuple[np.ndarray, np.ndarray]:
    """Inverse of tag_labels: returns (example ids, labels)."""
    t = np.asarray(tagged, dtype=np.int64)
    return t >> LABEL_BITS, t & ((1 << LABEL_BITS) - 1)


def audit_order(seed: int, task: int, pool_size: int) -> np.ndarray:
    """The declared audit draw: one random ordering of the task's pool, from a generator
    that depends only on the run seed and the task number. The first `a` entries are the
    audit set, so smaller audit sets are subsets of larger ones."""
    return np.random.default_rng([AUDIT_STREAM, int(seed), int(task)]).permutation(pool_size)


class AuditedReplay(Replay):
    """Unchanged replay learner plus held-out audit sets that are only measured.

    cfg keys beyond round 1's: r3_audit_per_task (a), r3_audit_seed (the run seed),
    r3_n_example_ids (size of the example-id space).
    Memory: a*T examples for audit, M - a*T for replay, as for the round-1 candidate.
    Compute: one unit per audit example forward pass, reserved before the task's training.
    """

    name = ARM_NAME
    _q = CertifiedBacktrackingReplay._q  # round 1's 12-bit quantiser, reused unchanged

    def __init__(self, cfg, rng, ledger):
        M, T = cfg["memory"], cfg["n_tasks"]
        self.audit_per_task = int(cfg["r3_audit_per_task"])
        capacity = M - self.audit_per_task * T
        if self.audit_per_task < 1 or capacity < 1:
            raise ValueError(
                f"{ARM_NAME} infeasible at M={M}: audit/task={self.audit_per_task}, replay={capacity}"
            )
        super().__init__(cfg, rng, ledger, capacity=capacity)
        self.audit_seed = int(cfg["r3_audit_seed"])
        n_ids = int(cfg["r3_n_example_ids"])
        self.trained = np.zeros(n_ids, dtype=bool)  # ids that were in any training batch
        self.is_audit = np.zeros(n_ids, dtype=bool)  # ids in any audit set drawn so far
        self.audits: dict[int, tuple[np.ndarray, np.ndarray, np.ndarray]] = {}  # task -> (x, y, ids)
        self.audit_pool_rows: dict[int, np.ndarray] = {}  # task -> rows of the pool that were drawn
        self.audit_counts: list[dict] = []  # one entry per finished task
        self.bounds_declared = T * (T + 1) // 2
        self.bounds_used = 0
        self.rows_checked = 0  # training rows that went through the check
        self.buffer_rows_checked = 0
        self.audit_rows_checked = 0

    # --- the only gradient step ------------------------------------------------------
    def _sgd(self, xb, yb, extra_loss=None):
        ids, y = untag(yb)
        if self.is_audit[ids].any():
            bad = ids[self.is_audit[ids]]
            raise AuditLeakError(
                f"{len(bad)} audit example(s) in a training batch, first ids {bad[:5].tolist()}"
            )
        self.trained[ids] = True
        self.rows_checked += len(ids)
        return super()._sgd(xb, y, extra_loss)

    def _check_buffer(self):
        ids, _ = untag(self.by[: self.filled])
        if self.is_audit[ids].any():
            bad = ids[self.is_audit[ids]]
            raise AuditLeakError(
                f"{len(bad)} audit example(s) in the replay buffer, first ids {bad[:5].tolist()}"
            )
        self.buffer_rows_checked += int(self.filled)

    # --- audit: draw once per task, then only count -----------------------------------
    def end_task_reserve(self, t, task):
        return self.audit_per_task * (t + 1)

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
        self.audits[t] = (task.x_pool[rows], pool_y[rows], ids)
        self.audit_pool_rows[t] = rows
        self._check_buffer()

        q = self._q()
        correct = {}
        for j in sorted(self.audits):
            xa, ya, _ = self.audits[j]
            self.ledger.charge(len(ya))
            self.bounds_used += 1
            correct[str(j)] = int((int_predict(q, xa) == ya).sum())
        if self.bounds_used > self.bounds_declared:
            raise RuntimeError("more floors computed than were declared before the run")
        self.audit_counts.append({"after_task": t, "correct": correct})

    # --- the measured model: current weights, exact integer inference ----------------
    def predict(self, x_uint8):
        return int_predict(self._q(), x_uint8)

    def memory_bytes(self):
        return int(self.cfg["memory"] * EXAMPLE_BYTES)

    def extra(self):
        if (self.trained & self.is_audit).any():  # final check over the whole run
            raise AuditLeakError("an example is both an audit example and a trained example")
        self._check_buffer()
        return {
            "audit_per_task": self.audit_per_task,
            "replay_capacity": int(self.capacity),
            "audit_examples_total": int(sum(len(a[1]) for a in self.audits.values())),
            "audit_counts": self.audit_counts,
            "bounds_declared": self.bounds_declared,
            "bounds_used": self.bounds_used,
            "disjointness": {
                "violations": 0,  # a violation raises AuditLeakError and no result is written
                "training_rows_checked": int(self.rows_checked),
                "distinct_examples_trained": int(self.trained.sum()),
                "audit_examples_drawn": int(self.is_audit.sum()),
                "audit_rows_checked_at_draw": int(self.audit_rows_checked),
                "buffer_rows_checked": int(self.buffer_rows_checked),
            },
        }
