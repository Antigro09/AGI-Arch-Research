# HRG-1 · what is trained, and what is already known

Written 2026-12-07 at the owner's request (items 3 and 4 of the HRG-F
instruction).

## 1. What is trained

**Nothing is trained.** The HRG-1 policy `ground` (`src/F4HRPolicy.lean`) is
a hand-built rule. It has no parameters fitted to data, no training set and
no training step. Within an episode it does inference: it keeps the set of
rules in the disclosed class that agree with the evidence so far, and acts
when they agree. Across episodes it carries nothing.

So the trained-versus-hand-built ablation the owner asked for has nothing to
ablate. The policy already is the hand-built rule. It should not be called
learned. Where the Lean docstrings and checkpoint 1 say "learns", read
"infers from evidence within one episode". The guarantees are guarantees about
that inference procedure.

To earn the word "learned", a component would have to be fitted on training
episodes and then improve held-out cost. Two candidates fit this design:
- a probe-selection policy trained on episodes from the class;
- a source-reliability model trained on report histories.

Either would be measured against the same procedure with `ground`'s
hand-built rule in its place. None exists.

## 2. Prior art and the bounds already known

The citations below are from memory and were not re-checked against the
sources in this session. Exact constants and conditions should be confirmed
before anything is published.

| Field | Known result | How the HRG-1 construction relates |
|---|---|---|
| Version spaces (Mitchell 1977, 1982) | Keep every hypothesis consistent with the data; act or classify only where all agree | `cands` is a version space; acting on `consensus` is the unanimous-vote rule |
| Mistake-bound learning, halving (Littlestone 1988) | Majority vote over the version space makes at most log2 N mistakes | `ground` abstains instead of voting, trading mistakes for waits |
| KWIK learning (Li, Littman and Walsh 2008; Li, Littman, Walsh and Strehl 2011) | The enumeration learner for a finite class answers "I don't know" at most \|H\| − 1 times and is never wrong | L2 (no mistake within contract) and L3 (at most `rules.length − 1` checks) are this bound, with "I don't know" paid as a check; L4 bounds the waits that remain when no legal probe separates |
| Query learning (Angluin 1988) | Exact identification with membership and equivalence queries; lower bounds by adversary arguments | Paid probes are membership-style queries; L5 and L6 are adversary arguments of the usual kind |
| Active learning surveys (Settles 2009; Hanneke 2014) | Label-complexity bounds; disagreement-based methods query only where the version space disagrees | `useful` buys a probe only where candidates disagree on something action-relevant |
| Generalized binary search (Dasgupta 2005; Nowak 2011) | Greedy query selection identifies the hypothesis in O(log N) queries under neighbourliness or coherence conditions, with versions for noisy responses | `pickProbe` is a greedy worst-case split. HRG-1 proves only the trivial N − 1 bound, not the O(log N) bound |
| Optimal decision trees (Hyafil and Rivest 1976; Kosaraju, Przytycka and Borgstrom 1999; Chakaravarthy et al. 2007; Adler and Heeringa 2008) | Finding the optimal identification tree is NP-hard; greedy splitting is an O(log N) approximation | HRG-1 makes no optimality claim beyond the two-rule case (L6b) |
| Equivalence-class determination (Golovin, Krause and Ray 2010; Golovin and Krause 2011) | Only distinguish hypotheses that call for different decisions; adaptive submodularity gives near-optimal greedy policies, also with noise | `useful` requires a split between candidates that act differently somewhere (`actSplit`): the same idea without the approximation guarantee |
| Searching with lies (Rivest et al. 1980; Pelc 2002 survey) | Search with a bounded number of false answers | The fault cap `f` (at most `f` lying sources) is this model applied to free reports |
| Source dependence in truth discovery (Dong, Berti-Equille and Srivastava 2009) | Copied sources should not count as independent votes | Counting distinct sources instead of reports (L9) is the simplest form of this |
| Change detection and tracking (Page 1954 CUSUM; Herbster and Warmuth 1998) | Detection-delay and false-alarm trade-offs; regret against a shifting comparator | The declared re-check amendment (RC2 to RC5) is a deterministic, noise-free special case |
| Indistinguishability lower bounds (Le Cam's two-point method) | Two hypotheses that give the same observations force error or abstention on one of them | L5 and L6 are exact, deterministic two-point bounds |

## 3. What HRG-1 adds

**No new learning-theoretic bound.** The no-mistake guarantee and the
`|class| − 1` check bound are the KWIK enumeration bound. The wait bound is a
direct consequence of version-space abstention. The lower bounds are standard
two-point and adversary arguments. Distinct-source counting and the
wiped-memory comparator are modelling choices, not results.

What it would add, once proved: one machine-checked Lean development putting
these known pieces in one model (hard check budget, per-round caps, layouts
with different probe menus, duplicated and faulty reports, a matched
lower bound for indistinguishable rules). That is a verification contribution,
not a new capability or a new bound.

HRG-F showed that this construction cannot run under the declared compute
cap, and that no policy under that cap can beat the strongest capped control
by more than 6.25% on the declared class. So the construction does not
deliver an empirical advantage on HRG-1 either.
