# F4 audit design: from latent symbols to grounded actions
Status: DRAFT. Do not open a holdout from this document; there are no F4 empirical results.

## Claim and scope
Use rendered doors-and-keys / inspection rooms before continuous robot control:
ground truth about blocked passages, locks, carried keys, and check outcomes is
available to the scorer; the agent sees only partial rendered RGB, short sensor
messages, prior public metadata, and paid replies. The core gets typed candidate
worlds and a goal; never let the renderer expose hidden IDs, true key/rule states,
unseen layouts, or the eventual oracle action. Physical-world generalization and
optimal long-horizon control are not claimed by this phase.

Report normalized oracle excess task loss and all check costs (including
erasures), as well as wrong commitments, abstention/coverage, contract
violations, and timing. A simulated check must represent a feasible action such
as a local status signal with a fixed reply partition and prospective latency
or time price, never a full simulator-state lookup. Maintain the same decision
opportunities in paired formal bridge traces; additionally score a separate
closed-loop rollout, labeled empirical. Changes in reachable states must not
be claimed under the same-context Lean bound.

## D1: exhaustive, independently scored finite cases
Generate 4–8 worlds with at least three actions, two to four failure groups, and
two or more query types including nonseparating and partially separating checks.
Enumerate packet patterns from a finite alphabet (including missing), world
truth, goal, budget, and tapes of length E+1 for E=0,1,2. Use factorized panels
to keep exact enumeration manageable; freeze and report actual cardinalities.
Include two correlated stale groups, within-group cloned agreement, aliases
that change by public epoch, budget shortage and erasure bursts. Enumerate
separate stale anchor-reply violations and unseen-world packets; flag those
with an independent scorer, not with the agent. Do not require a formal bound
outside its premise except the unconditional spend cap and flagged-loss bound.

A separate scorer enumerates candidate worlds, immediate actions and reply
cells for each legal one-type retry plan. For a small subset also enumerate
multi-type decision trees and report gaps to that stronger oracle, rather than
claiming the one-type policy is globally optimal. Compare actual native traces
(selection, attempts, legal cost, action, loss) against the independent scorer.
Gates: zero mismatches, zero budget overspend (even on violations), zero
in-contract bound violations, zero flagged-loss-bound violations, and a
strict paid-improvement family where identical public packets demand different
actions. Include both cases where a paid query helps and where it cannot help.

## D2: held-out rendering and mechanism stress
Construct at least three independently generated room families: forked
door routes, compound key/door dependencies, and cluttered inspection rooms
with duplicated/correlated captions. Scale from small 7×7 debug rooms to held-out
11×11 and 17×17 layouts with multiple locks, varying inventory, and at least
three consequential action choices. Use a small learned RGB+history encoder
to emit per-sensor symbols or explicit missing, not an encoder given truth
as an input. Freeze the model weights and thresholds before opening. Evaluate
oracle symbolic perception separately. Declare how expected packet symbols,
candidate catalogs, public source identities, alias maps and legal checks
are obtained. Charge their acquisition costs equally on all matched arms.
Measure the rate the catalog excludes the true state, even when action loss
happens to be zero. Record raw confidence, but do not equate its calibration
with a worst-case group cap.

Hold out disjoint layout structures, renderer asset/alias combinations, and
mechanism instances, not just new random paths in the same maps. Separate
training, calibration and test by generator IDs with canonical hashes and
a leakage/duplicate check. Use paired factorial cells:
- frozen mechanics + fresh sensors; frozen mechanics + stale/conflicting sensors;
- held-out mechanics with public check semantics held fixed + fresh sensors;
- held-out mechanics + stale/conflicting sensors.
Add shared frame and caption staleness bursts, delayed/out-of-order messages,
occlusion, joint dropout, and sensor copies. Stress unregistered dependence,
hidden alias drift and corrupt successful anchors outside contract and report
them separately. Include two simultaneous rule changes as a transfer stress
case; do not use F3's one-change guarantee to score that stratum.

## Controls, receipts, and performance gate
Use identical instances, history, sensor stream, check menu, timing budget,
catalog access, and charge schedule. Include: best validation-selected single
view; passive minimax; naive independent fusion; a dependence-aware joint
belief or robust planner with the same checks and budget; and always-check
subject to the same budget. Privileged oracle symbols and perfect-information
actions are diagnostics, not matched opponents. Report full-strength control
and ablations (remove provenance, verification, or held-out source mechanism
evidence) with equal access, and memory, bytes, latency and check counts.
Attribute changes to learned perception vs the verification rule using frozen
swaps, not attribution from aggregate score.

For a superiority claim, pre-register a positive practical margin on
oracle-normalized regret plus price (default 0.05 of the per-decision maximum
loss, minimum to be frozen), an error/coverage non-inferiority tolerance
(default 0.01 of opportunities), and sample size informed by public pilot
variance only. Target at least 100 independently generated held-out layouts
per family if the public runtime pilot permits. Bootstrap paired by layout,
not frame, with pre-registered simultaneous intervals across families and
baselines; publish interval widths and all cells. A strong pass requires the
lower confidence bound on improvement to clear the frozen margin against the
best matched control in each primary family, with no unacceptable drop in
coverage or error. No post-hoc baseline exclusions. A rigorous tie or negative
result closes the audit execution gate, not the performance gate. Separate
implementation divergence from violations of model assumptions.

Before official opening: record and hash code, executable, data generator,
weights, menus, oracle, metric definitions and exact split/analysis; save
a hidden seed commitment. Publish command, source lock, raw per-opportunity
evidence, independent scorer, resource logs and reproduced summary. Run the
native audit executable over public fixtures before opening. Never replace
an unsuccessful official run with a curated second opening.

## Starting references, not novelty evidence
- [DeepMDP](https://proceedings.mlr.press/v97/gelada19a.html): use rewards and
  action-conditioned transitions to judge abstraction quality.
- [Neural Discrete Representation Learning](https://proceedings.neurips.cc/paper/2017/hash/7a98af17e63a0ac09ce2e96d03992fbc-Abstract.html):
  discrete codes alone are prior art, not a certificate of correct grounding.
- The local full F2 and F3 held-out reports provide motivating stress failures,
  not evidence that the new system beats matched controls.
