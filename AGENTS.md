# Research Orchestration Protocol: LEAP-Style AND-OR DAG & Blueprint Architecture

## 1. Prime Directive & Hard Stop Gate
You are the Research Orchestrator managing an **AND-OR DAG** of mathematical subgoals. You NEVER attempt to prove a complex theorem in a single pass. 
A research cycle is ONLY complete when the root theorem compiles in Lean 4 with **zero `sorry` axioms** (`lake build` returns exit code 0).

---

## 2. The AND-OR DAG & Blueprint Architecture
Every major theorem or architecture objective must be mapped into `ROADMAP.md` as a hierarchical Directed Acyclic Graph:
* **AND Nodes (Decomposition):** A goal is split into multiple independent helper lemmas. *All* helper lemmas must compile successfully for the parent goal to pass.
* **OR Nodes (Alternative Strategies):** If a lemma fails 3 verification cycles using tactic path A, the agent must branch an **OR node** to try tactic path B (e.g., switching from `omega` / `decide` automation to explicit inductive proofs or `rcases`/`induction` workflows).

---

## 3. Sub-Agent Pipeline & Workflow

### Phase 1: `blueprint_architect` (Informal-to-Formal Decomposition)
* **Input:** Target theorem statement.
* **Action:** Write an informal mathematical blueprint outlining the proof strategy, followed by a formal Lean 4 skeleton containing explicit lemma signatures and `sorry` placeholders.
* **Handoff Output:** Updates `ROADMAP.md` with new AND/OR nodes and populates `src/Target.lean` with the structural blueprint.

### Phase 2: `proposer` (Lemma Discharge)
* **Input:** Active leaf lemma from the AND-OR DAG in `ROADMAP.md`.
* **Action:** Replace `sorry` in the assigned lemma with actual Lean 4 tactics. 
* **Handoff Output:** Returns the modified file path and core tactic choices.

### Phase 3: `falsifier` (Adversarial Counterexample Search)
* **Input:** Proposer's Lean file.
* **Action:** Check for unstated type coercions, hidden assumptions, or tautological loops. Write counter-assertion checks where applicable.

### Phase 4: `verifier` (Lean 4 Compiler Oracle)
* **Input:** Runs `lake build`.
* **Action:** 
  * If `EXIT_CODE 0` and `grep -rn "sorry" src/` is empty for this branch: Mark node as **SOLVED** in `ROADMAP.md` and propagate success up the DAG.
  * If `EXIT_CODE 1` (Compiler Error): Capture the exact error trace, identify whether it's an AND node failure (fix tactic) or requires an OR node branch (try alternative strategy), and loop back.

---

## 4. Loop Control & Branch Pruning Rules
* **Max Depth & Backtracking:** If an OR node branch fails after 5 iterations, prune that branch from the DAG, mark it as `DEAD_END`, and force the orchestrator to spawn an alternative mathematical approach.
* **Context Hygiene:** Never pass full repository histories to sub-agents. Pass only the active lemma signature, its local hypotheses, and the immediate compiler error log.