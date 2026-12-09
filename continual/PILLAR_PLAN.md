# Continual & Transfer Learning Pillar: Prior Art, Staged Roadmap, First Prototype

Status: DRAFT for review. Written 2026-12-08. Prototype code is in this folder (see README.md); nothing has been run.
Nothing below has been run yet. Every number marked "dev pilot" is a placeholder
that must be measured before a gate is locked.

---

## 0. Bottom line (read this if nothing else)

1. **The angle "a verified gate that only accepts updates that provably don't hurt
   old skills" is already done**, in three published forms (InterContiNet, ICML 2022;
   Certified Continual Learning, 2024; Provably Safe Model Updates, 2025). Pitching it
   as new would get you caught by any reviewer who knows the area.
2. **"Never forget" alone is trivial.** Freeze the old weights and forgetting is zero.
   Your own R0 theorem already proves exactly that: protected keys never move. That
   proof says nothing about whether the system can still *learn* or *transfer*. The
   unsolved part of the pillar is plasticity and transfer under a fixed budget, not
   protection.
3. **"Solve the whole pillar" is provably impossible in its strongest form.** Optimal
   continual learning needs perfect memory of the past and is NP-hard (Knoblauch et al.,
   ICML 2020). So the real target is a *trade-off*: how much new learning and transfer
   you get per byte of memory and per unit of compute, with forgetting held below a
   certified tolerance.
4. **The novel gap that remains is narrow but real**: (a) an end-to-end machine-checked
   certificate for a continual update (exact arithmetic, statistical bound proved in
   Lean, honest accounting of adaptive re-use of the audit data), and (b) using that
   certified stability as a fixed constraint so the scientific question becomes a clean,
   measurable Pareto claim about plasticity and transfer. (a) is very likely doable;
   (b) is where a genuine new idea is needed and is where the odds drop.
5. **Odds, candidly** (my estimates, not measured): Stage 0 (verified gate) ~90%.
   Stage 1 matching strong baselines with a certificate ~50%; *beating* replay at matched
   memory with a genuinely new learner ~10–20%. Stages 3–4 (real transfer) a meaningful
   positive result ~5%. Solving the full pillar: effectively 0%, and part of it is
   provably impossible. The tiny chance you mention is real only in the sense that any
   stage can surprise you, so the roadmap is built so that every stage is a publishable
   result whether it passes or fails.

---

## 1. Should this be set up like the math-AI efforts (Lean target + AI prover)?

### How those efforts actually work

| Effort | What the target was | What AI did | What checked it |
|---|---|---|---|
| Erdős / OEIS problems (DeepMind, Tsoukalas et al., 2026) | Open problems already written as precise Lean statements (the `formal-conjectures` repo) | LLM agents alternate proof generation with Lean checking; 9 of 353 Erdős problems and 44 of 492 OEIS conjectures resolved | Lean kernel |
| Navier–Stokes, unstable singularities (DeepMind, Sept 2025) | Find candidate blow-up solutions for related fluid equations | Physics-informed neural nets + high-precision optimization *discovered* numerical candidates | **No Lean.** Numerics pushed to near machine precision so a later computer-assisted proof is possible; no Navier–Stokes singularity claimed |
| Navier–Stokes, forced blow-up (OpenAI, Sept 2026; Buckmaster & Alpöge on forced Euler the day before) | A precisely stated version of the problem (with forcing) | ~10,000 agents at a time, reported cost in the millions of dollars | Lean confirmed the proof; per Science News, the 166-page paper had not been fully human-reviewed |
| Riemann hypothesis | Stated formally in Lean | Nobody, AI or human, has proved it | n/a |

### Where the analogy holds and where it breaks

The common pattern is: **a fixed, precise target that nobody can quietly weaken, an
untrusted search process (AI) that proposes, and a trusted checker that cannot be
argued with.** That pattern is exactly right for you. Copy it.

What does *not* transfer is "write the end goal as one Lean theorem." Navier–Stokes and
RH are already mathematical statements. "Learns new skills without forgetting and
transfers across domains" quantifies over real-world task distributions that have no
formal definition. Any Lean statement of the full pillar ends up in one of three traps:

- **Toy trap:** it is about a model you defined yourself, so you can choose the model to
  make the theorem true. This is what happened to F1–F4: real proofs, about hand-built
  toys, that said nothing about capability.
- **Vacuous trap:** it is true for a useless system. "Protected weights never change" is
  provable (R0 proves it) and is satisfied by a system that never learns anything.
- **False trap:** a strong enough statement is false, by no-free-lunch arguments and by
  Knoblauch et al.'s impossibility result.

### What this project does instead (same pattern, two kinds of checker)

- **Math layer, checked by Lean:** gate soundness, the statistical bound behind the
  certificate, and any trade-off or impossibility theorem. These are genuinely
  mathematical, so Lean is the right referee.
- **Capability layer, checked by a frozen evaluation harness:** the "kernel" here is a
  hashed, preregistered benchmark harness with locked thresholds, held-out seeds, and a
  declared compute/memory budget that binds every baseline. The proposer → falsifier →
  verifier loop from AGENTS.md runs over both layers unchanged.
- **Optional theory branch (OR node T):** if you want a single Lean root theorem that is
  real math, pick a learning-theory statement (for example a sample-complexity or
  forgetting–memory trade-off bound for a stated task class), not "the pillar." Worth
  reading first: Balcan, Blum & Vempala (COLT 2015) on lifelong representation learning
  and Pentina & Lampert (ICML 2014) on PAC-Bayes lifelong learning. I did not re-check
  these two in this session.

---

## 2. Prior art (checked 2026-12-08)

### Directly overlapping with "verified protection of old skills"

- **InterContiNet** (Wołczyk et al., ICML 2022): each task gets a hyperrectangle in weight
  space nested inside the previous tasks' boxes; interval arithmetic gives guaranteed
  no-forgetting, single-head, no replay. Cost: plasticity lost to the box constraint;
  results "competitive", not superior. Follow-up HINT (2024) uses a hypernetwork.
- **Certified Continual Learning** (Pham & Sun, SMU, 2024): keeps DeepPoly-verified
  properties (robustness, ACAS Xu safety, fairness) through retraining; claims 100% of
  verified properties preserved. Small networks only; MNIST 0–4 → 5–9, CIFAR-10 split.
- **Provably Safe Model Updates** (Elmecker-Plakolm, …, Wicker, 2025): computes a
  "locally invariant domain" in parameter space with interval bound propagation, projects
  updates onto it, gives Hoeffding/Chebyshev finite-sample bounds. Split-MNIST and
  Split-CIFAR-10 in Task-, Domain- and Class-IL, against EWC, LwF, A-GEM and
  InterContiNet. **This is the closest prior work to your angle and must be a baseline.**
  Limits: float arithmetic, not machine-checked; bounds loosen with depth; certified
  accuracy on CIFAR falls below baselines.

### Theory of guaranteed no-forgetting

- **Ideal Continual Learner** (Peng, Giampouras & Vidal, ICML 2023): never forgets if all
  tasks share a common minimizer; finding it is NP-hard in general.
- **Towards guarantees for parameter isolation** (Lanzillotta et al., ETH, 2023): zero
  forgetting iff the update is flat for the old tasks' Hessians (quadratic regime); covers
  OGD and GPM.
- **Optimal Continual Learning has Perfect Memory and is NP-hard** (Knoblauch, Husain &
  Diethe, ICML 2020): the impossibility result that caps "solve it all".

### Machine-checked checkers for neural-network certificates

- **Certified proof checker for Marabou in Imandra** (Desmartin et al., ITP 2025): exact
  real arithmetic, soundness proved; ~4.6× slower than verification itself.
- **TorchLean** (George et al., 2026 preprint): neural nets in Lean 4 with a sound IBP core
  and a Lean checker that replays CROWN-style certificates. No continual learning.
  This is the toolkit you'd build Stage 0 on instead of from scratch.

### Standard baselines and the numbers they set

Split-MNIST, from van de Ven & Tolias, *Three scenarios for continual learning* (Table 4,
20 runs): class-incremental accuracy is ~20% for EWC, online EWC and SI (no better than
doing nothing), 23.9% for LwF, 90.8% for generative replay, 94.6% for iCaRL with a
2,000-sample buffer, and 97.9% for offline joint training. In task-incremental,
almost everything is above 98.6%, so **task-IL Split-MNIST is solved and useless as a
claim.** Use class-IL.

Under a fixed compute budget, no tested continual-learning method beat plain uniform
replay from memory (Prabhu et al., CVPR 2023). **Replay is the baseline to beat, and the
compute it gets must equal yours.**

Parameter-isolation methods (PackNet, HAT, Progressive Networks, Supermasks) get zero
forgetting by construction when task identity is given at test time. That's why the
interesting setting is class-incremental, no task IDs, bounded parameter growth.

Plasticity: deep nets lose the ability to learn new tasks over long sequences (Dohare et
al., *Nature* 2024); continual backprop is the reference fix. Any long-stream claim must
report plasticity, not just forgetting.

Transfer benchmarks with forward/backward-transfer metrics exist (e.g. Continual World for
RL, 2021). FWT and BWT are standard; don't invent new metric names for them.

### So what's left (the gap)

| Candidate contribution | Already done? | Remaining gap | Difficulty |
|---|---|---|---|
| Gate that rejects harmful updates | Yes (3 papers above) | None as an idea | — |
| Gate whose soundness is **machine-checked end to end** (exact arithmetic, statistical bound proved in Lean) | Partly: checkers exist, not for continual updates | Integration + the statistics proof + adaptive-reuse accounting | Moderate, high odds |
| Honest accounting that the audit data costs memory and repeated gate queries are adaptive | Not that I found | A clear, falsifiable methods point | Low–moderate |
| A learner that **beats replay at matched memory and compute** while certified | No | Needs a genuinely new idea | High, low odds |
| Certified stability **plus measured forward transfer** on structured task families | No | Open research | Very high |

---

## 3. Staged roadmap (AND–OR DAG)

Root goal **P**: a continual learner that, under a declared memory and compute budget,
keeps certified-bounded forgetting while learning and transferring at least as well as
the strongest matched baseline. Every stage is publishable on pass *or* fail.

```
P (pillar, partial progress accepted)
├── AND S0  Verified gate (Lean + exact arithmetic)
├── AND S1  Narrow forgetting slice: Split-MNIST class-IL + Permuted-MNIST
│     ├── OR S1a  Certified backtracking over replay (v0 prototype)
│     ├── OR S1b  Certified interval region (reproduce LID / InterContiNet, add Lean check)
│     └── OR S1c  New learner idea (only after S1a/b give the dev numbers)
├── AND S2  Long streams: plasticity under certified stability
├── AND S3  Forward transfer on procedurally generated task families
├── AND S4  Cross-domain transfer
└── OR  T   Theory branch: one real learning-theory theorem in Lean
S5 (pretrained-model scale) is gated on compute, like F5.
```

### Rules that apply to every gate (lessons from F4 and HRG-1)

- **Oracle feasibility first.** Before a gate is locked, show that some oracle passes it
  (e.g. unbounded replay = joint training). If no oracle can pass, the gate is
  unwinnable and is redesigned *before* any candidate runs. F4's D2 gate failed this.
- **Declared budget binds every arm:** same parameter cap, same memory bytes (replay
  buffer **plus** audit set **plus** any stored statistics like Fisher matrices or
  boxes), same count of forward + backward passes **including gate evaluations**.
- **Superiority only from a declared resource constraint.** With unlimited memory,
  joint replay is optimal, so a win can only come from doing better at a fixed small
  memory or compute. State it as a Pareto claim across budgets.
- **Dev vs held-out separation.** Thresholds are set on dev seeds (0–4), then hashed and
  locked; the claim is evaluated once on held-out seeds (100–119). No benchmark shopping:
  benchmarks are fixed here, now.
- **Kill rules.** An OR branch that misses its gate on held-out after 2 locked attempts is
  DEAD_END (AGENTS.md uses 5 iterations for Lean tactics; empirical attempts are more
  expensive, so cap at 2). A failure is written up, never re-scored.

### S0. Verified gate

- **Claim:** for a quantized (integer fixed-point) MLP, a Lean-checked checker computes
  the exact predictions on an audit set and returns ACCEPT only if, for every protected
  task *i*, a one-sided Clopper–Pearson (or Hoeffding) lower bound on post-update accuracy
  is ≥ (accuracy at acceptance − ε), with confidence 1 − δ/(Q·T) for Q declared gate
  queries and T tasks.
- **Why integer weights:** reuses R0's `Weights Key := Key → Int` model directly, and
  avoids floating-point soundness holes.
- **Lean deliverables:** checker soundness theorem; the concentration bound with no
  `sorry`; union-bound theorem over Q queries; `#print axioms` shows only standard axioms.
- **Gate G0 (pass/fail):** (1) `lake build` exit 0, zero `sorry`, clean axiom trace;
  (2) falsifier suite: 100% of planted harmful updates (e.g. reinitialize the task-1
  head) rejected, 100% of no-op updates accepted; (3) checker predictions equal the
  PyTorch reference predictions on 100% of audit examples after quantization.
- **Feasibility:** trivially clearable by a correct implementation. This stage is about
  trust, not capability.
- **Known weak spot to test (falsifier):** re-using the same audit set across many gate
  calls is adaptive data analysis; the δ/Q union bound is the honest fix and costs
  tightness. Measure how much.

### S1. Narrow forgetting slice

- **Benchmarks (fixed now):** Split-MNIST class-IL (5 tasks × 2 classes); Permuted-MNIST
  (10 tasks). MLP 784-400-400-10 for every arm.
- **Arms:** fine-tune (lower bound), EWC, SI, LwF, ER (reservoir) at memory
  M ∈ {200, 500, 2000} samples, joint training (oracle), Provably-Safe-Updates-style LID
  (closest prior art), candidate.
- **Metrics:** final average accuracy (ACC), BWT, FWT, max certified forgetting, wall-clock
  and pass counts, bytes stored.
- **Gate G1 (locked after the dev pilot):**
  - G1-safety: on held-out seeds, every accepted update satisfies the certificate, and
    measured test-set forgetting on every old task ≤ ε = 2 pp in ≥ 95% of seed×task cells.
  - G1-cost of certification: candidate ACC ≥ ER ACC − Δ at the same total memory
    (audit set counted), with Δ set from the dev pilot (placeholder 2 pp).
  - G1-superiority (stretch, separate claim): candidate ACC > ER ACC at ≥ 2 of the 3
    memory budgets, with a 95% bootstrap CI on the difference excluding 0.
- **Feasibility check before locking:** joint training run through the gate must pass
  G1-safety and G1-cost. If it doesn't, ε or δ are too strict and get fixed on dev data
  only.
- **Expected outcome, candidly:** G1-safety and G1-cost likely pass with S1a. G1-superiority
  probably fails for S1a and S1b; that is fine and reportable as "price of certification."

### S2. Long streams and plasticity

- **Benchmark:** Permuted-MNIST with 100+ tasks, or Dohare et al.'s Continual-ImageNet-style
  binary task stream at laptop scale.
- **Gate G2:** under the S0 certificate, accuracy on newly learned task k (after a fixed
  number of steps) stays within 3 pp of the first task's, at task 100, while parameter
  count stays ≤ 2× the base model. Baselines: ER, continual backprop, shrink-and-perturb.
- **Feasibility:** a fresh-reinit-per-task oracle (with stored per-task heads, counted
  against the budget) shows the plasticity threshold is reachable.

### S3. Forward transfer on structured task families

- **Benchmark:** procedurally generated tasks built from shared latent primitives (e.g.
  compositional rules over small grids or sequences), so task k reuses parts of tasks
  < k. Include a **negative control** family with no shared structure.
- **Gate G3:** samples to reach 90% on a new task are ≤ 0.5× train-from-scratch on the
  structured family, while the negative control shows no gain (detects leakage), with
  certified forgetting held.
- **Feasibility:** a privileged oracle given the true primitives must clear it; if it
  can't, the family has too little shared structure and gets redesigned before locking.

### S4. Cross-domain transfer

- **Benchmark:** a fixed domain sequence (e.g. MNIST → Fashion-MNIST → SVHN digits, or a
  short sequence of small grid-world RL tasks). Gate: positive FWT and BWT ≥ −ε with the
  certificate held, beating ER at matched budget. Feasibility: multitask joint training as
  the oracle.

### S5. Pretrained-model scale

Continual fine-tuning of a small pretrained model with certified retention of protected
evaluation suites. Gated on compute and money, like F5. Do not start without an explicit
budget decision.

---

## 4. First prototype (laptop scale, S0 + S1a)

**Goal:** train something real, measure the dev numbers needed to lock G1, and get the
"price of certification." Not a superiority claim.

- **Stack:** Python 3.11, PyTorch CPU, torchvision MNIST. Runs on a 4-core laptop; my
  estimate is under 1 hour for the full dev grid (5 seeds × ~8 arms), not measured.
- **Model:** MLP 784-400-400-10, Adam lr 1e-3, batch 128, 2 epochs per task (declared
  budget: same total gradient steps for all arms; gate evaluations counted as forward
  passes and charged to the candidate).
- **Candidate S1a, "certified backtracking replay":** propose an ER update every K = 50
  steps; quantize to 16-bit fixed point; run the gate on the audit set; on REJECT, halve
  the step toward the last accepted weights and retry up to 3 times, else keep the last
  accepted weights. Audit set: 200 held-out examples per finished task, **charged to the
  memory budget** (so ER-with-M competes against candidate with buffer M − audit).
- **Gate implementation:** Python reference first; Lean checker (on TorchLean or a minimal
  integer-MLP evaluator reusing R0's types) checks the same certificates offline.
- **Files (proposed, in the repo):**
  - `continual/data.py`: Split/Permuted-MNIST streams with fixed seeds.
  - `continual/arms.py`: fine-tune, EWC, SI, LwF, ER, joint, candidate.
  - `continual/gate.py`: quantization, Clopper–Pearson bound, union-bound bookkeeping.
  - `continual/run_dev.py`: dev grid → `continual/results/dev/*.json`.
  - `src/ContinualGate.lean`: checker + soundness statements (S0).
  - `continual/PREREG_S1.md`: thresholds, hashes, held-out seeds, written *after* dev.
- **Sanity checks the falsifier runs first:** fine-tune class-IL ACC ≈ 20% and joint
  ≈ 98% (matches van de Ven); if not, the harness is broken, stop.
- **Outputs that decide what's next:** ER ACC at each M; joint ACC; candidate ACC and
  rejection rate; how often the certificate is tight vs loose. If the price of
  certification is > 5 pp, S1a is weak and S1b/S1c get priority.

---

## 5. What I'd tell a reviewer this project is (honest framing)

"A machine-checked certificate for continual-learning updates, plus a preregistered
study of what certified stability costs in plasticity and transfer, under a binding
compute and memory budget." That is defensible at any stage. "Solving continual
learning" or "AGI" in the title is not.

---

## Sources

- InterContiNet, Wołczyk et al., ICML 2022: https://proceedings.mlr.press/v162/wolczyk22a.html
- HINT, 2024: https://arxiv.org/pdf/2405.15444
- Certified Continual Learning for Neural Network Regression, Pham & Sun, 2024: https://arxiv.org/html/2407.06697v1
- Provably Safe Model Updates, Elmecker-Plakolm et al.: https://arxiv.org/pdf/2512.01899v2
- Ideal Continual Learner, Peng et al., ICML 2023: https://arxiv.org/pdf/2305.00316
- Towards guarantees for parameter isolation, Lanzillotta et al.: https://arxiv.org/pdf/2310.01165
- Optimal Continual Learning has Perfect Memory and is NP-hard, Knoblauch et al., ICML 2020: https://proceedings.mlr.press/v119/knoblauch20a.html
- Certified proof checker for DNN verification in Imandra, ITP 2025: https://drops.dagstuhl.de/storage/00lipics/lipics-vol352-itp2025/html/LIPIcs.ITP.2025.1/LIPIcs.ITP.2025.1.html
- TorchLean, 2026: https://arxiv.org/html/2602.22631
- Three scenarios for continual learning, van de Ven & Tolias: https://arxiv.org/pdf/1904.07734
- Computationally Budgeted Continual Learning, Prabhu et al., CVPR 2023: https://openaccess.thecvf.com/content/CVPR2023/html/Prabhu_Computationally_Budgeted_Continual_Learning_What_Does_Matter_CVPR_2023_paper.html
- Loss of plasticity in deep continual learning, Dohare et al., Nature 2024: https://www.ncbi.nlm.nih.gov/pmc/articles/PMC11338828/
- Continual World, 2021: https://arxiv.org/pdf/2105.10919
- Provable Repair of DNNs, Sotoudeh & Thakur, PLDI 2021: https://arxiv.org/pdf/2104.04413
- Advancing Mathematics Research with AI-Driven Formal Proof Search, Tsoukalas et al., 2026: https://arxiv.org/abs/2605.22763
- formal-conjectures: https://github.com/google-deepmind/formal-conjectures
- Discovering new solutions to century-old problems in fluid dynamics, DeepMind 2025: https://deepmind.google/blog/discovering-new-solutions-to-century-old-problems-in-fluid-dynamics/
- Science News on the 2026 Navier–Stokes claims: https://www.sciencenews.org/article/ai-math-puzzle-navier-stokes-openai
