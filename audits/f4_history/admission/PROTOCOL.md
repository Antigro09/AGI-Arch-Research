# Admission checks for the F4 generator

The public baseline study estimates compound-room cost for a random generator key before the official duplicate and split checks. This supplementary geometry-only study tests whether conditioning on the original frozen admission rules could materially raise the ceiling. It scores no learner, selects no contender and opens no confirmatory set.

Before generating any rooms, record exactly 80 independent, uniformly sampled public 256-bit keys and hash the protocol, program, input manifests and original source lock. For each key generate all 300 rooms in the amended frozen roster, indices 100–199 for each family. Apply the original admission conditions including the public rehearsal. Archive a verdict and digest of the complete ordered manifest for each key. Keep all keys and failures. No early stopping.

Let A denote acceptance of a full roster and Y the equally weighted mean joint-planner cost over compound rooms in that roster. Marginalizing over an independently sampled even and odd index gives the same expectation as averaging all 100 indices, by linearity. Since Y is nonnegative, E[Y | A] ≤ E[Y]/P(A). The same upper bound covers the expected benefit of any contender from identical fixed opportunities.

For E[Y], invert the original public study’s fixed betting statistic at 40, giving a one-sided 97.5% upper limit. For P(A), invert the exact binomial right-tail probability at 0.025 for a 97.5% lower limit over the 80 independent keys. Bonferroni gives simultaneous coverage of at least 95%; independence between the two studies is unnecessary. Report the ratio regardless of the result. This extension was specified after seeing the unconditional study and before drawing the admission keys. It applies to the original amended generator and admission rules.

