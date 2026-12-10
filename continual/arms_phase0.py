"""Phase 0 arms (continual/PREREG_PHASE0.md, section 4). The learners and what they store are
the frozen ones, unchanged: this file only adds checks and measurements around them.

`ImageLevel` adds, to an audited arm, the disjointness assertion at the level of MNIST
training-file images (round 3 and 4 asserted it for (task, image) pairs only):
  1. no training batch, new rows or replayed rows, of any task holds an image that is in an
     audit set of any task drawn so far;
  2. no audit set is drawn that holds an image already trained on in any task, or an image
     already drawn into an audit set of any task;
  3. the replay buffer never holds an audit image (checked at the end of every task);
  4. at the end of the run, no image of any verification set was ever trained on, and no
     verification image of a task is in that task's audit set.
Any failure raises AuditLeakError. It also measures, after every task, the accuracy of the
measured system on each finished task's verification set (data_phase0.verification_sets).
Nothing in the run reads that accuracy, and it is not charged to the compute ledger, as the
harness's test accuracy is not.

`MatchedControl` is round 4's uncertified control with one change: it predicts with the same
12-bit exact integer inference as the audited arms, so control and variant are measured
through the same inference path (the round-4 control used the float forward pass). Its
training is round 4's control, unchanged.
"""
from __future__ import annotations

import numpy as np

from arms import CertifiedBacktrackingReplay
from arms_round3 import AuditedReplay, AuditLeakError, audit_order, untag
from arms_round4 import ControlReplay, Round4Arm, encode_b1
from gate import int_predict

VARIANT_NAME = "p0_variant"
BASELINE_NAME = "p0_baseline_a"
CONTROL_NAME = "p0_control_int"


def _measure(arm, t: int):
    """Accuracy of the measured system (arm.predict) on the verification set of every
    finished task, after task t. Measurement only."""
    acc, n = {}, {}
    for j in range(t + 1):
        xv, yv, _ = arm.p0_verify[j]
        acc[str(j)] = float((arm.predict(xv) == yv).mean())
        n[str(j)] = int(len(yv))
    arm.verify_acc.append({"after_task": t, "acc": acc, "n": n})


class ImageLevel:
    def _p0_setup(self):
        self.p0_n = int(self.cfg["p0_n_images"])
        self.img_trained = np.zeros(self.p0_n, dtype=bool)
        self.img_audit = np.zeros(self.p0_n, dtype=bool)
        self.img_drawn = {}  # task -> MNIST indices of its audit set
        self.img_rows_checked = 0
        self.img_buffer_rows_checked = 0
        self.p0_verify = None  # set by the runner before the run: task -> (x, y, MNIST indices)
        self.verify_acc = []

    def _sgd(self, xb, yb, extra_loss=None):
        ids, _ = untag(yb)
        img = ids % self.p0_n
        if self.img_audit[img].any():
            bad = np.unique(img[self.img_audit[img]])
            raise AuditLeakError(f"{len(bad)} audit image(s) in a training batch, first {bad[:5].tolist()}")
        out = super()._sgd(xb, yb, extra_loss)
        self.img_trained[img] = True
        self.img_rows_checked += len(img)
        return out

    def _check_buffer_images(self):
        ids, _ = untag(self.by[: self.filled])
        img = np.asarray(ids) % self.p0_n
        if self.img_audit[img].any():
            raise AuditLeakError("the replay buffer holds an audit image")
        self.img_buffer_rows_checked += int(self.filled)

    def end_task(self, t, task):
        pool_ids, _ = untag(task.y_pool)
        rows = audit_order(self.audit_seed, t, len(pool_ids))[: self.audit_per_task]  # the arm's own draw
        img = pool_ids[rows] % self.p0_n
        if self.img_trained[img].any():
            bad = img[self.img_trained[img]]
            raise AuditLeakError(f"{len(bad)} drawn audit image(s) were trained on in some task, first {bad[:5].tolist()}")
        if self.img_audit[img].any():
            raise AuditLeakError("an image was drawn into two audit sets")
        self.img_audit[img] = True
        self.img_drawn[t] = np.sort(img)
        super().end_task(t, task)
        self._check_buffer_images()
        _measure(self, t)

    def extra(self):
        out = super().extra()
        if (self.img_trained & self.img_audit).any():
            raise AuditLeakError("an image is both an audit image and a trained image")
        self._check_buffer_images()
        for j, (_, _, v) in self.p0_verify.items():
            if self.img_trained[v].any():
                raise AuditLeakError(f"a verification image of task {j} was trained on")
            if j in self.img_drawn and np.intersect1d(v, self.img_drawn[j]).size:
                raise AuditLeakError(f"a verification image of task {j} is in its audit set")
        out["image_level"] = {
            "violations": 0,  # a violation raises and no result is written
            "distinct_images_trained": int(self.img_trained.sum()),
            "audit_images_drawn": int(self.img_audit.sum()),
            "training_rows_checked": int(self.img_rows_checked),
            "buffer_rows_checked": int(self.img_buffer_rows_checked),
        }
        out["verify_acc"] = self.verify_acc
        return out


class P0Variant(ImageLevel, Round4Arm):
    name = VARIANT_NAME

    def __init__(self, cfg, rng, ledger):
        Round4Arm.__init__(self, cfg, rng, ledger)
        self._p0_setup()


class P0BaselineA(ImageLevel, AuditedReplay):
    name = BASELINE_NAME

    def __init__(self, cfg, rng, ledger):
        AuditedReplay.__init__(self, cfg, rng, ledger)
        self._p0_setup()


class MatchedControl(ControlReplay):
    name = CONTROL_NAME
    _q = CertifiedBacktrackingReplay._q  # the same 12-bit quantiser as the audited arms

    def __init__(self, cfg, rng, ledger):
        super().__init__(cfg, rng, ledger)
        self.p0_verify = None
        self.verify_acc = []

    def predict(self, x_uint8):
        return int_predict(self._q(), encode_b1(x_uint8))

    def end_task(self, t, task):
        _measure(self, t)

    def extra(self):
        out = super().extra()
        out.update(inference="int12", verify_acc=self.verify_acc)
        return out
