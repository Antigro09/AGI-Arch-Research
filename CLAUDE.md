@AGENTS.md

# Claude Code entry point

This repository shares one roadmap, proof DAG, and evidence standard between Claude Code and Codex. Leave `.codex/` intact. Use Claude Code's Agent tool to invoke the project agents by name, not to role-play their output.

- Use `blueprint-architect` (the `blueprint_architect` role in AGENTS.md) when a new mathematical target or decomposition is needed.
- For each ready leaf, run `proposer` → `falsifier` → `verifier` sequentially. Give each only the leaf, assumptions, relevant files/diff, and the latest reproduction or compiler output. Parallelize only genuinely independent leaves with separate file ownership.
- The orchestrator updates ROADMAP.md after the verifier supplies receipts. Apply the branch-switch and pruning rules in AGENTS.md. Never weaken a target, rewrite a failed result, or mark a theorem solved merely because a build with placeholders exits zero.
- Verify with the applicable Lake configuration and exact theorem's axiom trace; keep proof, public development, native audit, and held-out gates separate. For F4, keep the locked superiority/quality/coverage thresholds, matched resources, and immutable evidence. F5 remains gated.
- Before ending a research cycle, save a repo-relative restart note with revision, exact commands, output paths, verified outcome, unresolved gates, and the next command. Save receipts separately from temporary output. No publishing or paid runs unless requested.

For F4 research use the `research/f4-cg-public-qualification` branch and `/resume-f4`. Launch with `claude --model claude-fable-5-2` (Claude Code 2.1.321+); agents inherit the session model. Check `/model` before a run and stop at any request for usage credits. No Claude credentials or machine-local settings belong in Git.
