# Notes on the `lid` baseline

`lid` reimplements "Provably Safe Model Updates" (Elmecker-Plakolm, Fasterling, Sosnin, Tsay,
Wicker; arXiv 2512.01899) from the paper's text. The authors' code is not public ("will be
publicly released upon publication"), so this is not their implementation and its numbers are
not theirs. Code: `lid.py` and the `ProvablySafeLID` class in `arms.py`. Tests:
`tests/test_lid.py`.

**How the paper was read.** The arXiv HTML page (version 2, dated 18 March 2026) was read on
2026-12-08 through a web-fetch tool that reports what a page says. The main text, the
algorithm listings and the hyperparameter tables were reported from the page. The figures
with the MNIST results were not read. Anything below marked "paper" comes from that reading.

## Taken from the paper as stated

| Item | Paper | Here |
|---|---|---|
| Domain | A box: one lower and one upper bound per parameter | Same |
| Property | Worst-case value of a specification over the box stays within a bound | Same, with soft accuracy |
| Bound over the box | Interval bound propagation; products by the centre/radius rule | `ibp_logits` |
| Worst-case logits | Lower bound for the true class, upper bound for the others (Eq. 8) | `worst_case_logits` |
| Constraint | Soft accuracy: softmax probability of the true class | `soft_accuracy` |
| Search | Primal-dual on the Lagrangian, dual step first (Eqs. 5 and 6) | `compute_lid` |
| Rates | Primal 0.33, dual 0.01 | Same |
| Batch for the search | 400 | Same |
| Saving period | 20 iterations | Same |
| Projection | Clamp every parameter into its interval after an update | `_project` |
| Several tasks | One box per task, intersected (Algorithm 1) | `_intersect` |
| Buffer variant | Recompute the box from stored samples of earlier tasks when the new task's accuracy is below a target, then train again (Algorithm 2) | `end_task` |
| Buffer variant settings | 200 samples per earlier task, target accuracy 0.65, at most 7 calls (class-incremental), 3 (domain-incremental) | Same; the runner sets 7 for Split-MNIST and 3 for Permuted-MNIST |
| Certificate | Worst case over the box of the true specification, computed after the search | `certified`: counts examples every model in the box gets right |
| Finite samples | Hoeffding or Chebyshev on held-out data | Hoeffding and Clopper-Pearson, in the round-4 scoring code |

## Kept from the harness instead of the paper

Every arm in this harness shares these, so `lid` does too.

| Item | Paper | Here |
|---|---|---|
| Network | 2 convolutional layers (8 channels, 5x5) and a dense layer | MLP 784-400-400-10 |
| Training | Learning rate 0.001, batch 64, 5 epochs, weight decay 0.01, optimiser not named | Adam, 0.001, batch 128, 2 epochs, no weight decay |
| Benchmarks | Split-MNIST with random odd/even pairs; no Permuted-MNIST | The harness's Split-MNIST (class-incremental, one 10-way head) and Permuted-MNIST |

## Not used

- **Look-ahead** (the paper's section III-B4): it weights parameters using data of future
  tasks. A stream does not have that data.
- **De-biasing regulariser** and **InterContiNet-specific settings**: belong to parts of the
  paper that are not this baseline.

## Not stated in the paper; chosen here

Each was fixed in the commit that added `lid.py`, before any `lid` result on the dev grid.

1. **Size objective**: the mean width of the box over all parameters. The paper says "a
   metric representing the size (e.g., volume)". With plain gradient steps at the stated
   rates, the mean width gives a search in which growth and the constraint's push-back are
   of the same order. Log-volume does not: its gradient is unbounded at zero width.
2. **Variables and steps**: the bounds themselves, plain gradient ascent. The paper's "extra
   projection that keeps the nominal weights inside the box" only makes sense for raw bounds.
3. **Initial box**: zero width at the current weights. Multipliers start at 0.
4. **Which saved box is used**: the largest box, among those checked every 20 iterations,
   that satisfies every constraint on a fixed evaluation batch of 400 examples. The paper's
   table names a rule ("sample_largest_closest") that the text does not define.
5. **Minimum accuracy in the constraint**: not given for MNIST. Run at 0.65, 0.80 and 0.90
   (round-4 declaration, section 6). 0.65 is the only accuracy level the paper gives for
   MNIST (the buffer variant's target).
6. **A task the model has not learned**: if the current weights themselves miss the minimum
   accuracy on a task, no box can protect it. That task adds no box, training goes on inside
   the existing box, and the task's certificate is whatever the existing box certifies.
   The paper does not say what happens in this case.
7. **Data for the box**: the task's training data at the end of the task, as in the listing
   of Algorithm 1. In the buffer variant, stored samples of earlier tasks.
8. **Signs**: the listing's update signs are ambiguous in the text read. Here the bounds do
   gradient ascent on the Lagrangian and the multipliers grow when the constraint is
   violated, which is the only reading under which the search makes sense.
9. **Buffer variant, details the listing leaves open**: the call counter starts at 0 for
   each task; "train again" continues from the current weights for one more task budget;
   the current task's accuracy is measured on 400 of its training examples.

## Departures, and why

1. **Number of iterations.** The paper's table says 200. With the mean-width objective a
   bound moves by at most 0.33 / (number of parameters) per iteration. This network has
   478,410 parameters, so after 200 iterations every radius is 1.38e-4 and the constraint
   has not been reached: on Split-MNIST seed 0 the worst-case soft accuracy was still 0.9992
   against a minimum of 0.65. The search here runs until a constraint first becomes active,
   then for the paper's 200 iterations, capped at 5,000 in total. On the same seed the
   constraint became active after 1,212 iterations and the worst-case soft accuracy then
   stayed between 0.67 and 0.68. The literal setting is still available (`lid_max_iters`
   = 200) and is run as an extra, labelled configuration.
2. **Held-out data for the certificate.** The paper computes the box on the data the model
   was trained on and reports the worst case on data it does not specify. A floor that is
   meant to hold with 95% probability needs examples that were neither trained on nor used
   to fit the box. Here the certificate is counted on held-out pool rows. In the buffer
   variant the buffer holds only held-out pool rows, half to fit boxes and half for
   certificates. This changes how the certificate is measured, not the method.
3. **Compute.** One box search costs far more units than a task's training budget (about
   100 times, measured on Split-MNIST seed 0). `lid` trains with the full budget and the
   search is charged on top, at 4 units per example for a bound-propagation forward pass
   (the paper's "at most about 4x a forward pass") and 12 with gradients. Reruns in the
   buffer variant are charged too. Result files show units used against the budget.
4. **Memory.** The box is two numbers per parameter, 3,827,280 bytes, more than the whole
   round-4 budget of 1,570,000. `memory_bytes` reports it. It is not counted against `lid`.

## What was run while writing this

Smoke runs on dev seed 0 only, before the commit: Split-MNIST without a buffer at the literal
200 iterations and at minimum accuracy 0.65 and 0.90; Split-MNIST with a buffer of 2000 at
0.65; Permuted-MNIST without a buffer at 0.65. One thing was changed because of them: the
iteration rule above. Nothing was tuned to raise or lower `lid`'s accuracy.

What those runs showed, so that nobody is surprised by the dev grid: `lid` kept the first
task (99.7% on Split-MNIST, 97% on Permuted-MNIST) and learned nothing afterwards (0% on
later Split-MNIST tasks, chance on later Permuted-MNIST tasks), with and without the buffer.
The box that protects the first task leaves too little room in this network to add classes
or a new pixel order. The paper reports the same kind of result for the method without
look-ahead (its Table I: 0.20 accuracy on the second task).

## Limitations of this reimplementation

- Interval arithmetic runs in float32 without outward rounding, as in the paper. A bound
  can be off by rounding error. The tests compare against sampled models with a tolerance.
- The paper's figures with MNIST numbers were not read, so nothing here is checked against
  the authors' reported accuracy beyond the Table I value above.
- Choices 1 to 9 could differ from the authors' code.

## Added 2026-12-08: the reimplementation was checked against the paper's numbers and does not reproduce them

This section is an addition. Nothing above was changed.

- **The check.** Round 4, addendum 1, section D
  (`results/round4/DECLARATION_ADDENDUM_1.md`). The paper's Split-MNIST numbers were read
  from its Fig. 3. The paper's own setting was built in `lid_paper.py` around the same box
  search as `lid.py`. 23 configurations of the choices the paper leaves open were run. The
  closest one was then run again on new seeds. Without a buffer 9 of its 10 means are within
  0.05 of the paper and the largest difference is 0.075. With the small buffer 5 of 10 are
  and the largest difference is 0.110. **This reimplementation is marked "not reproduced",
  and no claim of beating the paper's method is made from it.** Full record:
  `results/round4/lid_reproduction/NOTES.md` and `summary.json`.
- **Two statements above are now out of date.**
  - "Limitations" says the paper's figures with MNIST numbers were not read. They were read
    for this check.
  - The notes say the de-biasing regulariser belongs to parts of the paper that are not this
    baseline. The paper's table of settings lists a de-bias term of 0.01 and L2
    regularisation of 0.01 for Split-MNIST, with a small convolutional network, batch 64 and
    5 epochs. The harness's `lid` arm uses neither term and the harness's own network and
    training settings. The check used the paper's.
- **`lid.py` and the `lid` arm were not changed.** No arithmetic error was found. One weak
  spot was found: a box search can end with no saved box, and the model is then unprotected
  for the next task. It occurred in no committed run. Five readings of the paper in `lid.py`
  differ from what the paper's figures and tables point to. All are listed in
  `results/round4/lid_reproduction/NOTES.md` under "Findings about `lid.py`".
- This does not show that the paper's results are wrong. It shows that this
  reimplementation, with the choices tried, does not match them.
