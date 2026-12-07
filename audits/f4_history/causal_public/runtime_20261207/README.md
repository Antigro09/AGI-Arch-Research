# Native historical F4 verification · 2026-12-07

**Historical strict proof checks PASS; frozen executable identity remains blocked.** Source commit: `573ffc490daea879681fecf6fb47026cf4d48fd4` (`573ffc4`). This runtime check does not verify a new contender, pass CG3, run D1/D2, change F4's OPEN status, or authorize F5.

The official native Lean 4.34.0 release reports commit `293d5d0c0c3f3dded4688b3ccd6a33939ac5102b`; Lake reports `5.0.0-src+293d5d0`. Original F4, amended F4Tree and historical F4History built with warnings treated as errors. The 13 original, 15 amended-tree and 31 history declarations passed named type/axiom checks, confined to `Classical.choice`, `propext` and `Quot.sound`. The source scan found no `sorry`/`admit`; the existing formal falsifier returned `(15, 15, 14, 7, 2160, 0)`.

All six native adapters compile as Linux x86-64 ELF files. Their bytes differ from the frozen native artifacts; the archived F3 execution records macOS arm64. The unmodified original and amended full verifiers correctly reject the rebuilt F2 executable hash. Every nonbinary entry in the immutable original F2/F3/F4 locks matches, as do all 105 nonbinary entries in amended `LOCK.json`. No historical lock was changed.

The earlier history D1 `results.json` separately records an older F4History source digest. Its `RESULTS.md` documents later proof additions, but its referenced `final_replay.json` is absent. Current-source compilation does not repair that earlier replay provenance.

## Reproduce

Use Python 3.9+, Git and the exact native compiler. If needed, obtain the platform archive from the [official v4.34.0 release](https://github.com/leanprover/lean4/releases/tag/v4.34.0), verify its published digest, and expose its `bin` directory on PATH. The script performs no installation or network access.

From the repository root, choose a **new, nonexistent** output directory:

```sh
python3 -B audits/f4_history/causal_public/runtime_20261207/reproduce.py \
  --output /tmp/f4-runtime-reproduction-new \
  --lean-bin /absolute/path/to/lean-4.34.0-platform/bin
```

Omit `--lean-bin` when the exact binaries are already on PATH. The script pins both compiler versions and the source commit, inventories locked files, and extracts a fresh Git snapshot under the output directory. Builds and reports stay there; existing repository sources, native artifacts and archived receipts remain untouched. The source copy is about 71 MB before build products. Existing output directories are refused.

It runs these exact build commands in that isolated copy:

```sh
lake -f lakefile.f4.toml --wfail build
lake -f lakefile.f4tree.toml --wfail build
lake -f lakefile.f4history.toml --wfail build
lake --wfail build f2online
lake -f lakefile.proofs.toml --wfail build f3audit
lake -f lakefile.f4.toml --wfail build f4D1 f4policy
```

It also runs the original formal falsifier, all 59 named declarations with `-DwarningAsError=true`, the source placeholder scan, the unmodified original/amended verifiers, and before/after file inventories. Exact Lean check programs are in the neighboring axiom traces and embedded in the script.

Exit **2** means strict historical checks passed but rebuilt native identities differ from frozen artifacts; this is the expected Linux outcome. Exit **1** indicates an environment, source, compiler, axiom or preservation failure. Exit **0** additionally requires matching rebuilt frozen identities. All outcomes leave research gates unchanged. Inspect `summary.json` and `rebuilt-inventory.json` in the chosen output directory.

## Archived receipts

`environment-build-receipt.json` records the initial original-F4 check with missing historical binaries. `extended-environment-build-receipt.json` records the later native builds, successful proof checks and binary mismatches. Small build, axiom, scan and failure traces accompany them. `official-release.json` records release-asset provenance; `ARCHIVE_MANIFEST.json` pins the copied receipt bytes. Downloaded archives, compiler installations and executable artifacts are excluded.

The complete reproducer was tested once from a fresh isolated copy. `REPRODUCE_TEST.json` records the expected exit 2, all 59 successful declaration checks, and unchanged original sources and archived artifacts; it also pins the tested script and generated reports by SHA-256.
