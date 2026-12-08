"""Round-2 variants of the certified candidate. See results/round2/DECLARATION.md.

One class, three switches read from cfg. With every switch off it is the round-1 `cbr`
arm exactly (tests/test_round2.py checks that). Nothing in arms.py, gate.py, data.py or
run_dev.py is modified.

  r2_fallback     (change A) after a full reject, keep the K plain replay steps in the
                  working weights instead of reverting them. The deployed model is still
                  the last ACCEPTED weights.
  bound           (change B) "clopper_pearson" instead of "hoeffding". The gate already
                  supports both; this file only selects it.
  r2_audit_reuse  (change C) audit examples of finished tasks are also replay data. The
                  memory split and the byte count are unchanged.
"""
from __future__ import annotations

import copy

import numpy as np

from arms import CertifiedBacktrackingReplay

# arm name -> cfg overrides on top of run_dev.DEFAULT_CFG
ROUND2_FLAGS = {
    "cbrA_fallback": {"r2_fallback": True},
    "cbrB_cp": {"bound": "clopper_pearson"},
    "cbrC_reuse": {"r2_audit_reuse": True},
    "cbrD_all": {"r2_fallback": True, "bound": "clopper_pearson", "r2_audit_reuse": True},
}


class Round2CBR(CertifiedBacktrackingReplay):
    name = "cbr_round2"

    def __init__(self, cfg, rng, ledger):
        super().__init__(cfg, rng, ledger)
        self.fallback = bool(cfg.get("r2_fallback", False))
        self.audit_reuse = bool(cfg.get("r2_audit_reuse", False))
        self.fallbacks = 0  # full rejects where the plain replay steps were kept
        self.replay_draws = 0  # replay examples drawn while audit reuse was active
        self.audit_replay_draws = 0  # of those, how many were audit examples
        self._kept_working = None  # working weights kept by the last gate round, if any
        # Index-convenience copy of the gate's audit sets (the same stored examples; each
        # one is counted once in memory_bytes, exactly as in round 1).
        self._aud_x = np.zeros((0, 784), dtype=np.uint8)
        self._aud_y = np.zeros((0,), dtype=np.int64)

    # --- change A ---------------------------------------------------------------
    def _gate_round(self):
        if not self.fallback:
            return super()._gate_round()
        self._kept_working = None
        if not self.gate.floors:  # nothing to protect yet
            self.accepted = copy.deepcopy(self.model.state_dict())
            return
        proposal = copy.deepcopy(self.model.state_dict())  # K plain replay steps
        for attempt in range(self.retries + 1):
            self.ledger.charge(self._gate_cost())
            ok, _ = self.gate.check(self._q())
            if ok:
                self.accepted = copy.deepcopy(self.model.state_dict())
                return
            if attempt < self.retries:
                self.backtracks += 1
                self._blend_toward_accepted(0.5)
        # Round 1 reverts to self.accepted here. Change A keeps the plain replay steps in
        # the working weights; self.accepted (the deployed model) is untouched.
        self.fallbacks += 1
        self.model.load_state_dict(proposal)
        self._kept_working = proposal

    def end_task(self, t, task):
        # Round-1 end_task: final gate round, then the floor for task t is set from the
        # deployed (accepted) weights.
        super().end_task(t, task)
        if self.fallback and self._kept_working is not None:
            # the learner carries its plain-replay weights across the task boundary
            self.model.load_state_dict(self._kept_working)
        self._kept_working = None
        if self.audit_reuse:
            js = sorted(self.gate.audits)
            self._aud_x = np.concatenate([self.gate.audits[j][0] for j in js])
            self._aud_y = np.concatenate([self.gate.audits[j][1] for j in js])

    # --- change C ---------------------------------------------------------------
    def step(self, xb, yb):
        n_aud = len(self._aud_y)
        if not (self.audit_reuse and n_aud > 0 and self.filled > 0):
            return super().step(xb, yb)
        # Same as Replay.step, except that the replay half is drawn uniformly from the
        # buffer plus the audit sets of finished tasks.
        k = self.batch - len(yb)
        idx = self.rng.integers(0, self.filled + n_aud, size=k)
        from_buf = idx < self.filled
        xr = np.empty((k, 784), dtype=np.uint8)
        yr = np.empty((k,), dtype=np.int64)
        xr[from_buf], yr[from_buf] = self.bx[idx[from_buf]], self.by[idx[from_buf]]
        a = idx[~from_buf] - self.filled
        xr[~from_buf], yr[~from_buf] = self._aud_x[a], self._aud_y[a]
        x = np.concatenate([xb, xr])
        y = np.concatenate([yb, yr])
        self._sgd(x, y)
        self.ledger.charge(3 * len(y))
        self._reservoir(xb, yb)
        self.replay_draws += k
        self.audit_replay_draws += int((~from_buf).sum())
        # gate cadence, as in CertifiedBacktrackingReplay.step
        self.steps_since += 1
        if self.steps_since >= self.K:
            self.steps_since = 0
            self._gate_round()

    def extra(self):
        e = super().extra()
        e.update(
            {
                "r2_fallback": self.fallback,
                "r2_audit_reuse": self.audit_reuse,
                "fallbacks": self.fallbacks,
                "replay_draws_with_reuse": self.replay_draws,
                "audit_replay_draws": self.audit_replay_draws,
            }
        )
        return e
