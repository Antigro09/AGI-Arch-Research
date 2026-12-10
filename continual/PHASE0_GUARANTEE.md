# The 95% guarantee of the per-task floors: statement, proof sketch, exact conditions

Phase 0, written 2026-12-10, before any phase-0 run. This is a hand proof sketch. It has not
been formalised or machine-checked in Lean or any other proof assistant.

## 1. Setting

A run has tasks `1, ..., T`. After task `t` the deployed system is a fixed map `h_t` from an
input to a label: here the 1-bit input reduction followed by the 12-bit exact-integer network
(`arms_round4.Round4Arm.predict`). Task `j` has a distribution `D_j` over labelled examples
`(x, y)`, defined in section 3. The quantity certified is

    p_{t,j} = P_{(x,y) ~ D_j} [ h_t(x) = y ],      for every pair j <= t.

There are `N = T(T+1)/2` such pairs: 15 on Split-MNIST (T = 5), 55 on Permuted-MNIST (T = 10).

Each task `j` has an audit sample `Z_j = ((x_{j,1}, y_{j,1}), ..., (x_{j,n}, y_{j,n}))`, drawn
once when task `j` ends and reused at every later time point. With
`K_{t,j} = #{ i : h_t(x_{j,i}) = y_{j,i} }`, the floor is

    L_{t,j} = CP_{alpha/N}(K_{t,j}, n),   alpha = 0.05,

where `CP_delta(0, n) = 0` and, for `k >= 1`, `CP_delta(k, n) = sup { q in [0,1] : P(Bin(n, q) >= k) <= delta }`.
The code (`gate.clopper_pearson_lb`) computes this supremum by bisection from below, so the
value it returns is never above it.

Let `G` denote everything that determines the models `h_1, ..., h_T`: the algorithm and its
settings, the training images and labels of every task, the initialisation and every random
choice of training and replay.

## 2. Conditions

- **(C1) Sampling.** For every task `j`, conditional on `G`, the `n` examples of `Z_j` are
  independent draws from `D_j`.
- **(C2) No feedback.** `h_1, ..., h_T` are functions of `G` alone: nothing in the learner
  reads an audit example or an audit outcome.
- **(C3) Fixed family.** `N`, `alpha` and the split `alpha / N` are fixed before the run.
- **(C4) Design fixed without the audit sample.** The algorithm and every analysis choice
  (what is scored, how) do not depend on `Z = (Z_1, ..., Z_T)`.

Nothing is assumed about how the floors of different tasks or time points depend on each other,
nor about `D_j` beyond its existence.

## 3. Proposition 1 (all floors hold at once)

Under (C1) to (C4),

    P( p_{t,j} >= L_{t,j} for every j <= t ) >= 1 - alpha,

where the probability is over the draw of the audit samples, conditional on `G` (and therefore
also without conditioning).

**Lemma (exact Clopper-Pearson coverage).** For `K ~ Bin(n, p)` and any `delta`,
`P(CP_delta(K, n) > p) <= delta`.

*Proof.* For fixed `k`, `g_k(q) = P(Bin(n, q) >= k)` is non-decreasing in `q`. If
`CP_delta(k, n) > p`, there is `q > p` with `g_k(q) <= delta`, so `g_k(p) <= delta`. For fixed `p`,
`g_k(p)` is non-increasing in `k`; let `k*` be the smallest `k` with `g_k(p) <= delta` (if there is
none, the event is empty). Then `{CP_delta(K, n) > p}` is contained in `{K >= k*}`, whose probability
is `g_{k*}(p) <= delta`. A computed value below the supremum only shrinks the event. QED.

*Proof of the proposition.* Condition on `G`. By (C2) every `h_t` is fixed, so every `p_{t,j}` is
a constant. By (C1) the indicators `1[h_t(x_{j,i}) = y_{j,i}]`, `i = 1..n`, are independent with
mean `p_{t,j}`, so `K_{t,j} ~ Bin(n, p_{t,j})`. By the lemma at `delta = alpha/N` (fixed by (C3)),
`P(L_{t,j} > p_{t,j} | G) <= alpha/N` for each pair. By the union bound over the `N` pairs,
`P(some L_{t,j} > p_{t,j} | G) <= alpha`. This holds for every `G`, so it holds after averaging over
`G`. (C4) is what makes it legitimate to treat the scored floors as the ones fixed in advance;
without it the statement is about a family that was chosen after looking. QED.

The same audit sample `Z_j` is reused at every time point `t >= j`. That is allowed: the union
bound needs no independence between floors.

## 4. Proposition 2 (selection among a finite set of designs)

Suppose the design that is run is chosen from a finite set `d_1, ..., d_K` fixed in advance, by
any rule at all, including one that looks at `Z`. Suppose that for every `k` the run that
design `d_k` would produce, with its own `G_k`, satisfies (C1) to (C3) with the same `Z`. If every
floor is computed at `alpha / (N K)`, then all floors of the chosen design hold at once with
probability at least `1 - alpha`.

*Proof.* The event "some floor of the chosen design fails" is contained in the union over `k` of
"some floor of design `d_k` fails". By proposition 1 at level `alpha / K`, each has probability at
most `alpha / K`. QED.

Phase 0 reports floors at `K = 6` (the six design attempts of round 4, `results/round4/LOG.md`)
and, for robustness, `K = 100`. The six attempts were themselves generated one after another,
and earlier rounds made other choices. `K = 6` covers selection among the recorded attempts only;
it is not a bound on every unrecorded choice.

## 5. Why (C1) to (C4) hold in phase 0, and what each rests on

- **(A1) The data assumption, not testable here.** The 60,000 labelled images of the MNIST
  training file are independent draws from one distribution `D`. Then `D_j` is: on Split-MNIST,
  `D` conditioned on the label being one of task `j`'s two classes; on Permuted-MNIST, `D` with
  the pixels in task `j`'s order. The MNIST test file is **not** assumed to come from `D`. Round 4
  detected a small difference between the two files (`PREREG_R4.md`, section 7). The floors
  certify accuracy under `D_j`, the training-file distribution, not on the test file.
- **(A2) Selection independent of content.** Which images become audit images is decided by
  image index and label only, with generators fixed before the run: the pools of `data.py`
  (excluded), the phase-0 pools (`data_phase0.PHASE0_SEED`), the Permuted-MNIST chunk order
  (`CHUNK_STREAM`, run seed) and the arm's audit generator (`audit_order`, run seed). A subset of
  an independent sample, chosen in a way that does not depend on the values beyond the label
  that defines the task, is again an independent sample from the same conditional law. So under
  (A1), each `Z_j` is `n` independent draws from `D_j`.
- **(A3) Image-level disjointness, enforced.** No audit image of any task is a training or
  replay image of any task, under any pixel order. `data_phase0.check_split` checks this on the
  indices every time a split is built, and `arms_phase0.ImageLevel` raises `AuditLeakError` if a
  training batch, the replay buffer or an audit draw ever breaks it. Training images and audit
  images are then disjoint subsets of the independent sample of (A1), chosen without looking at
  their content, so `G` and `Z` are independent. With (A2) this gives (C1).
  Round 4 did not satisfy this on Permuted-MNIST: an audit image of one task was a training
  image of the other tasks, under another pixel order, so `G` depended on `Z` and (C1) failed
  there.
- **(A4) No feedback.** The audited arms only count audit outcomes; nothing in training reads
  them (`arms_round3.py`, `arms_round4.py`; the round-3 tests compare the learner's state with
  and without audit sets). This gives (C2).
- **(A5) Fixed before looking.** The frozen variant is round 4's, unchanged. The phase-0 split,
  arms, scoring and every reported analysis were committed in `PREREG_PHASE0.md` with code hashes
  before any phase-0 run. The phase-0 audit images were never audit, certificate or pool images
  in any earlier round, so no earlier design decision was scored on them. They were training
  images in earlier dev runs. A design choice informed by those runs depends on their content
  only through training, which proposition 2 covers for the recorded attempts. This gives (C3)
  and (C4) for phase 0, with the caveat of section 4.

## 6. What the guarantee does not say

- Nothing about the test file. The validity check against test accuracy compares across two
  files that are known to differ slightly.
- It is a per-run statement. Across the 20 runs of phase 0 the audit images come from one fixed
  set of held-back images (per benchmark), so the 20 runs are not independent trials of the
  guarantee, and a count of runs with a failing floor is not a binomial count.
- Nothing about a model on raw inputs: `h_t` includes the 1-bit reduction and integer inference.
- No finite-population statement (accuracy on the particular held-back images) is claimed.
- Nothing has been machine-checked.

## 7. Checks on the code

- Exact enumeration: for `n` = 100, 200, 600 and `N` = 15, 55, the computed floor exceeds `p` with
  probability at most `alpha/N` on a grid of 120 values of `p` (`tests/test_phase0.py`).
- Round 4's simulation of the bound code (196 settings, largest share of runs with any floor
  above the truth 4.53% against 5%) applies unchanged: the bound code is the same.
