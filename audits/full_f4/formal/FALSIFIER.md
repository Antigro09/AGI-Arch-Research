# Independent F4 proof falsification

The reviewer inspected all twelve proposed terms in DAG order against the original propositions in `src/F4Target.lean`. The executable checks import only the target definitions. The compiler/axiom verdict is a separate coordinator responsibility.

| Leaf | Adversarial test or proof obligation | Verdict |
|---|---|---|
| A1 candidateExact | Filter retains exactly catalog members within the group cap. A zero cap, contradictory group, absent slots, co-consistent false duplicate, two distinct failures, and epoch flip produce the expected lists. | Pass |
| A2 duplicateInvariant | Duplicate mismatching reports in the same slot group leave the single-group charge at one. Two distinct groups still consume two. | Pass |
| B1 minimaxAction | Empty candidates, minimax ties, default action, and opposite preferences in one reply cell. General fold proof starts at the actual default and ranges over all listed actions. | Pass |
| B2 offerOptimal | Empty/invalid/duplicate menu entries, prices of zero, positive price tied with abstention, tied separating checks, reserve matched exactly or missed by one. | Pass |
| B3 replyCellSound | A nuisance-only check leaves conflicting decisions in one reply cell, another reply cell is empty, and the separating bit leaves two nuisance possibilities unresolved. Membership is asserted only for the true modeled reply. | Pass |
| B4 retryDelivery | Zero fuel, empty tape, all erasures, success at exactly E+1, success beyond fuel. | Pass |
| B5 stepResources | Short, empty, overlong, corrupt, or all-erased tapes use actual attempts, bounded reserve and listed actions. This proof has no InContract premise. | Pass |
| B6 stepCertified | Replacing a delivered current bit with a stale one changes the selected action and can exceed the per-step certificate. The proof explicitly consumes both the availability and correct-payload assumptions. | Pass |
| C1 episodeCertified | Different initial and realized remaining budgets tested. Consecutive purchases and subsequent falls below reserve are covered. Actual spend advances the certificate recursion. | Pass |
| C2 passiveLower | Each Boolean action incurs nine on one of the two indistinguishable worlds. Proof applies to deterministic policies producing legal actions at that packet. | Pass |
| C3 strictWitness | A two-attempt local check changes action across two worlds with one common public packet and leaves nuisance ambiguous. On a lucky passive world the check still costs four. | Pass |
| C4 violationBound | 2,160 three-round episodes cross six round kinds and ten initial budgets. Each verifies independent loss decomposition, charges, total cap, certificate, and flag-specific envelope. One kind is a false positive flag. On the mixed missing-world/cap-violating case the certificate is zero and actual regret is nine. | Pass |
| Root f4FullModel | Target contains exactly the twelve reviewed named propositions and the root assembles those terms. | Pass |

Run from the AGI root with `lake -f lakefile.f4.toml env lean -DwarningAsError=true audits/full_f4/formal/Falsifier.lean`. The command exited zero and printed `(15, 15, 14, 7, 2160, 0)`. The first four numbers count directed assertions. The last two count episodes and failed episode checks. Four further guards pin exact mixed-violation examples. During fixture authoring two numeral elaborations required exposing `Fin` bounds. No proposition, proposal, or test expectation was weakened.

The theorem concerns a finite supplied world catalog, registered source groups, a delivered check conforming to a declared reply partition, and realized decision contexts. Its evaluation assumes the supplied regret function. Randomized minimax rates and closed-loop control value exceed the proved targets.
