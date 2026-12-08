# H1 · `distinct_spec` — falsifier report

- Verdict: **SURVIVED — NO COUNTEREXAMPLE FOUND.** This is an adversarial search,
  not verification. The node is not marked solved here; the verifier's
  `lake build` and axiom trace are still outstanding.
- Leaf: `src/F4HRDistinct.lean`, claimed theorem
  `F4HiddenRule.distinct_spec : F4HiddenRule.DistinctTarget`.
- One operational hazard found, not a defect of the proof: the compiled object
  of the leaf in `.lake/f4hidden` is the placeholder skeleton (`sorryAx`). See
  section 6.
- Date: 2026-12-07. Toolchain: `Lean (version 4.34.0, arm64-apple-darwin24.6.0,
  commit 293d5d0c0c3f3dded4688b3ccd6a33939ac5102b, Release)`; `lean-toolchain`
  is `leanprover/lean4:v4.34.0`. Core library only.
- Nothing under `src/`, `ROADMAP.md`, `.lake/` or git state was written.
  `lake build` was not run. The only file written in the repository is this one.

Conventions. All commands run from the repository root. `$S` is the falsifier's
scratch directory, outside the repository (`hr/H1/falsify` under the session
scratchpad named in the task). In outputs the scratch prefix is shown as `$S/`.
The full text of every scratch file is in the appendix, so nothing here depends
on the scratch directory surviving.

## 0. What was checked

```
shasum -a 256 src/F4HRDistinct.lean
3f7dbcdfed6f3c910fed2122848d91efe42fcb1d7b42d7c7dc9406ff7e77e2f7  src/F4HRDistinct.lean
```

80 lines. Same value before the first check and after the last one. It equals
the checksum in `audits/f4_history/hidden_rule/leaves/H1/proposer.md`.

```
shasum -a 256 audits/f4_history/hidden_rule/leaves/H1/proposer.md audits/f4_history/hidden_rule/frozen.sha256
760ca9aeda69494f6b26cccd7535a68b5577fad15fb884213c3fc74d220f0bd9  audits/f4_history/hidden_rule/leaves/H1/proposer.md
826b745494460bf4b4d337df69bfd2371e78941a5fbf7e53d50b2238dcbd3f17  audits/f4_history/hidden_rule/frozen.sha256
```

## 1. Frozen files unchanged

Run before the first check and again after the last one; same output both times.

```
shasum -a 256 -c audits/f4_history/hidden_rule/frozen.sha256
lakefile.f4hidden.toml: OK
src/F4HRModel.lean: OK
src/F4HRPolicy.lean: OK
src/F4HRSpec.lean: OK
src/F4HRInstance.lean: OK
src/F4HRStatements.lean: OK
src/F4HiddenRule.lean: OK
```

Exit code 0.

## 2. The theorem has exactly the frozen type

### 2a. Commands that could change what a name or a tactic means

```
grep -nE "^\s*(open|export|notation|infix|infixl|infixr|prefix|postfix|macro|macro_rules|syntax|elab|elab_rules|instance|attribute|local|scoped|declare_syntax_cat|initialize|builtin_initialize|run_cmd|run_elab|run_meta|#eval|universe|variable|include|omit|deriving|abbrev|def|structure|inductive|class|alias|unseal|seal|@\[)" src/F4HRDistinct.lean
```

Output: (empty). Exit code 1 (no match).

```
grep -n "@\[" src/F4HRDistinct.lean
```

Output: (empty). Exit code 1.

Every line that starts in column 0 with a letter, `@` or `#` (docstring prose
included):

```
grep -nE "^[a-zA-Z@#]" src/F4HRDistinct.lean
1:import F4HRStatements
4:# H1 · `distinct_spec` — LEAF, PROPOSED (Strategy A; awaiting falsifier and verifier)
6:Statement: `F4HiddenRule.DistinctTarget` (frozen in `F4HRStatements`).
7:Assumptions: decidable equality only.
8:Depends on: nothing.
10:Strategy A. Induction on the list for `mem` and `nodup` (unfold `distinct`,
13:transport the subset premise.
14:Strategy B. Avoid `Nodup`: prove `(distinct l).length = (distinct (l.erase a)).length + 1`
15:for `a ∈ l` and do `mono` by induction on `l₁` generalising `l₂`, erasing the
16:head from both sides.
18:Strategy used: A. Strategy B was not needed.
20:Refuted by: a list on which `distinct` keeps a repeated value or drops a value.
23:namespace F4HiddenRule
25:namespace H1
28:theorem mem_insertNew {α : Type} [DecidableEq α] (a b : α) (l : List α) :
43:theorem mem_distinct {α : Type} [DecidableEq α] (l : List α) (a : α) :
52:theorem nodup_insertNew {α : Type} [DecidableEq α] (a : α) (l : List α)
61:theorem nodup_distinct {α : Type} [DecidableEq α] (l : List α) :
68:theorem length_distinct_mono {α : Type} [DecidableEq α] (l₁ l₂ : List α)
74:end H1
76:theorem distinct_spec : DistinctTarget := by
80:end F4HiddenRule
```

So the file consists of one `import`, two `namespace`/`end` pairs and six
`theorem` commands. Lines 4–20 are inside the module docstring (lines 3–21).

### 2b. Hidden characters

```
perl -CSD -ne 'for (split //) { $c{$_}++ if ord($_)>127 } END { printf("U+%04X %s x%d\n", ord($_), $_, $c{$_}) for sort keys %c }' src/F4HRDistinct.lean
U+00B7 · x7
U+03B1 α x19
U+2014 — x1
U+2081 ₁ x6
U+2082 ₂ x5
U+2194 ↔ x3
U+2200 ∀ x1
U+2208 ∈ x9
U+2228 ∨ x1
U+2264 ≤ x1
U+25B8 ▸ x1
U+27E8 ⟨ x2
U+27E9 ⟩ x2
```

No look-alike letters. Zero-width, bidirectional and control characters:

```
perl -CSD -ne 'print "$.: $_" if /[\x{200B}-\x{200F}\x{202A}-\x{202E}\x{2060}-\x{2064}\x{FEFF}\x{00AD}]|[\x00-\x08\x0B\x0C\x0E-\x1F\x7F]/' src/F4HRDistinct.lean
```

Output: (empty). Carriage returns: 0 lines. Tabs: 0 lines
(`LC_ALL=C grep -c $'\r'`, `LC_ALL=C grep -c $'\t'`).

### 2c. Other declarations that could shadow a frozen or core name

```
grep -nE "(def|theorem|abbrev|structure|inductive|class|instance|notation|macro|syntax|alias|lemma)\s+[A-Za-z0-9_.]*(distinct|insertNew|DistinctFacts|DistinctTarget|Nodup|length_le_of_subset|mem_cons|nodup_cons|nodup_nil)\b" src/F4HR*.lean src/F4HiddenRule.lean
src/F4HRDistinct.lean:28:theorem mem_insertNew {α : Type} [DecidableEq α] (a b : α) (l : List α) :
src/F4HRDistinct.lean:43:theorem mem_distinct {α : Type} [DecidableEq α] (l : List α) (a : α) :
src/F4HRDistinct.lean:52:theorem nodup_insertNew {α : Type} [DecidableEq α] (a : α) (l : List α)
src/F4HRDistinct.lean:61:theorem nodup_distinct {α : Type} [DecidableEq α] (l : List α) :
src/F4HRPolicy.lean:30:def insertNew {α : Type} [DecidableEq α] (a : α) (l : List α) : List α :=
src/F4HRPolicy.lean:34:def distinct {α : Type} [DecidableEq α] : List α → List α
src/F4HRStatements.lean:29:structure DistinctFacts (α : Type) [DecidableEq α] : Prop where
src/F4HRStatements.lean:36:def DistinctTarget : Prop :=
```

The four helper theorems live in `F4HiddenRule.H1` and have different last
components (`mem_insertNew` and so on), so `distinct`, `insertNew`,
`DistinctFacts`, `DistinctTarget` resolve to the frozen declarations.

In the five frozen dependency modules:

```
grep -nE "@\[|attribute\s*\[|deriving instance|local instance|scoped instance|instance\s*\(priority" src/F4HRModel.lean src/F4HRPolicy.lean src/F4HRSpec.lean src/F4HRInstance.lean src/F4HRStatements.lean
```

Output: (empty). Exit code 1. A line-start search for `open`, `export`,
`notation`, `infix…`, `prefix`, `postfix`, `macro`, `syntax`, `elab`,
`instance`, `attribute`, `declare_syntax_cat`, `initialize` in the same files
finds three commands: two instances in `src/F4HRSpec.lean` (lines 54 and 67,
`Decidable (Covered fam rounds)` and `Decidable (Contract fam f W r)`), and
`open Inst` in `src/F4HRStatements.lean` (line 500), inside `section Instance`,
after `DistinctFacts`/`DistinctTarget` and closed before the end of that file.
The other instances are the `deriving DecidableEq, Repr` clauses of the
project's own structures. None of them concerns lists, membership, `Nodup`,
`≤` or `Nat`, and none is in the dependency cone of the theorem (2e, block
`[5]`). The same question is answered from the compiled environment in 2e,
block `[4]`.

### 2d. The ascription elaborates after the leaf source

`$S/t1_type_identity.lean` is `src/F4HRDistinct.lean` verbatim followed by three
lines (appendix A1).

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true $S/t1_type_identity.lean
F4HiddenRule.distinct_spec : F4HiddenRule.DistinctTarget
'F4HiddenRule.distinct_spec' depends on axioms: [propext, Classical.choice, Quot.sound]
```

Exit code 0. `example : F4HiddenRule.DistinctTarget := F4HiddenRule.distinct_spec`
was accepted.

### 2e. The same from the compiled environment

`$S/t2b_leaf_audit.lean` (appendix A3) imports the leaf from objects rebuilt in
scratch from the current sources (section 4b) and inspects the environment.

```
lake -f lakefile.f4hidden.toml env env LEAN_PATH="$S/olean2" lean $S/t2b_leaf_audit.lean
[1] distinct_spec: kind=theorem levelParams=[] module=F4HRDistinct
[1] raw type: F4HiddenRule.DistinctTarget
[1] type == Expr.const `F4HiddenRule.DistinctTarget []: true
[2] F4HiddenRule.DistinctTarget : F4HRStatements
[2] F4HiddenRule.DistinctFacts : F4HRStatements
[2] F4HiddenRule.DistinctFacts.mk : F4HRStatements
[2] F4HiddenRule.distinct : F4HRPolicy
[2] F4HiddenRule.insertNew : F4HRPolicy
[2] List.Nodup : Init.Data.List.Basic
[2] List.Pairwise : Init.Data.List.Basic
[2] List.Mem : Init.Data.List.Basic
[2] List.length : Init.Prelude
[2] List.instMembership : Init.Data.List.Basic
[2] List.Nodup.length_le_of_subset : Init.Data.List.Perm
[2] List.nodup_cons : Init.Data.List.Pairwise
[2] List.nodup_nil : Init.Data.List.Pairwise
[2] List.mem_cons : Init.Data.List.Lemmas
[2] Iff.rfl : Init.Core
[2] Or.inr : Init.Prelude
[3] theorem F4HiddenRule.H1.length_distinct_mono unsafe=false partial=false
[3] theorem F4HiddenRule.H1.mem_distinct unsafe=false partial=false
[3] theorem F4HiddenRule.H1.mem_insertNew unsafe=false partial=false
[3] theorem F4HiddenRule.H1.nodup_distinct unsafe=false partial=false
[3] theorem F4HiddenRule.H1.nodup_insertNew unsafe=false partial=false
[3] theorem F4HiddenRule.distinct_spec unsafe=false partial=false
[3] total constants declared by module F4HRDistinct: 6
[4] F4HRPolicy def F4HiddenRule.distinct
[4] F4HRPolicy def F4HiddenRule.insertNew
[4] F4HRStatements def F4HiddenRule.DistinctTarget
[4] F4HRStatements inductive F4HiddenRule.DistinctFacts
[4] F4HRStatements theorem F4HiddenRule.RunnerFacts.length
[4] project constants with a shadow-candidate last component: 5
[5] collectAxioms distinct_spec = #[Classical.choice, Quot.sound, propext]
[5] cone: F4HRDistinct theorem F4HiddenRule.H1.length_distinct_mono
[5] cone: F4HRDistinct theorem F4HiddenRule.H1.mem_distinct
[5] cone: F4HRDistinct theorem F4HiddenRule.H1.mem_insertNew
[5] cone: F4HRDistinct theorem F4HiddenRule.H1.nodup_distinct
[5] cone: F4HRDistinct theorem F4HiddenRule.H1.nodup_insertNew
[5] cone: F4HRDistinct theorem F4HiddenRule.distinct_spec
[5] cone: F4HRPolicy def F4HiddenRule.distinct
[5] cone: F4HRPolicy def F4HiddenRule.distinct._f
[5] cone: F4HRPolicy def F4HiddenRule.distinct.match_1
[5] cone: F4HRPolicy def F4HiddenRule.insertNew
[5] cone: F4HRStatements ctor F4HiddenRule.DistinctFacts.mk
[5] cone: F4HRStatements def F4HiddenRule.DistinctTarget
[5] cone: F4HRStatements inductive F4HiddenRule.DistinctFacts
[5] cone size: 13
'F4HiddenRule.distinct_spec' depends on axioms: [propext, Classical.choice, Quot.sound]
def F4HiddenRule.DistinctTarget : Prop :=
∀ (α : Type) [inst : DecidableEq α], F4HiddenRule.DistinctFacts α
structure F4HiddenRule.DistinctFacts (α : Type) [DecidableEq α] : Prop
number of parameters: 2
fields:
  F4HiddenRule.DistinctFacts.mem : ∀ (l : List α) (a : α), a ∈ F4HiddenRule.distinct l ↔ a ∈ l
  F4HiddenRule.DistinctFacts.nodup : ∀ (l : List α), (F4HiddenRule.distinct l).Nodup
  F4HiddenRule.DistinctFacts.mono : ∀ (l₁ l₂ : List α),
      (∀ (a : α), a ∈ l₁ → a ∈ l₂) → (F4HiddenRule.distinct l₁).length ≤ (F4HiddenRule.distinct l₂).length
constructor:
  F4HiddenRule.DistinctFacts.mk {α : Type} [DecidableEq α]
    (mem : ∀ (l : List α) (a : α), a ∈ F4HiddenRule.distinct l ↔ a ∈ l)
    (nodup : ∀ (l : List α), (F4HiddenRule.distinct l).Nodup)
    (mono :
      ∀ (l₁ l₂ : List α),
        (∀ (a : α), a ∈ l₁ → a ∈ l₂) → (F4HiddenRule.distinct l₁).length ≤ (F4HiddenRule.distinct l₂).length) :
    F4HiddenRule.DistinctFacts α
```

Exit code 0.

Reading:

- `[1]` The stored type of the theorem is the bare constant
  `F4HiddenRule.DistinctTarget`, with no universe parameter and no extra
  hypothesis. It is not a restatement.
- `[2]` The statement's names come from the frozen modules; `Nodup`,
  membership, `length` and every lemma the proof cites come from core `Init.*`
  modules.
- `[3]` The leaf adds six theorems and nothing else: no definition, instance,
  axiom, opaque constant, unsafe or partial declaration.
- `[4]` No project constant shadows `distinct`, `insertNew`, `DistinctFacts`,
  `DistinctTarget`, `Nodup`, `Mem` or the cited core lemmas.
  `RunnerFacts.length` is a structure field of the frozen L1 statement and is
  not in scope as `length`.
- `[5]` The project-level dependency cone of the theorem is the six theorems
  of the leaf, the two frozen definitions with their compiler auxiliaries, and
  the frozen statement. No other proof module is involved; there is no loop.

## 3. Forbidden tokens

```
grep -nE "sorry|admit|native_decide|decide \+native|bv_decide|axiom|unsafe|implemented_by|extern|opaque|partial|ofReduceBool|set_option|skipKernelTC|debug\." src/F4HRDistinct.lean
```

Output: (empty). Exit code 1 (no match). The file sets no option at all.

The five frozen dependency modules, for information:

```
grep -nE "sorry|admit|native_decide|decide \+native|bv_decide|^\s*axiom|unsafe|implemented_by|extern|opaque|partial|ofReduceBool|set_option" src/F4HRModel.lean src/F4HRPolicy.lean src/F4HRSpec.lean src/F4HRInstance.lean src/F4HRStatements.lean
```

Output: (empty). Exit code 1.

## 4. Compiled from source; axiom trace

### 4a. The command of the task

```
lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true src/F4HRDistinct.lean
```

Output: (empty). Exit code 0.

```
(cat src/F4HRDistinct.lean; echo '#print axioms F4HiddenRule.distinct_spec') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
'F4HiddenRule.distinct_spec' depends on axioms: [propext, Classical.choice, Quot.sound]
```

Exit code 0. Only the three acceptable axioms.

Helpers and the cited core lemma:

```
(cat src/F4HRDistinct.lean; printf '%s\n' '#print axioms F4HiddenRule.H1.mem_insertNew' '#print axioms F4HiddenRule.H1.mem_distinct' '#print axioms F4HiddenRule.H1.nodup_insertNew' '#print axioms F4HiddenRule.H1.nodup_distinct' '#print axioms F4HiddenRule.H1.length_distinct_mono' '#print axioms List.Nodup.length_le_of_subset') | lake -f lakefile.f4hidden.toml env lean -DwarningAsError=true --stdin
'F4HiddenRule.H1.mem_insertNew' depends on axioms: [propext]
'F4HiddenRule.H1.mem_distinct' depends on axioms: [propext]
'F4HiddenRule.H1.nodup_insertNew' depends on axioms: [propext]
'F4HiddenRule.H1.nodup_distinct' depends on axioms: [propext]
'F4HiddenRule.H1.length_distinct_mono' depends on axioms: [propext, Classical.choice, Quot.sound]
'List.Nodup.length_le_of_subset' depends on axioms: [propext, Classical.choice, Quot.sound]
```

Exit code 0. This matches the proposer's table: `Classical.choice` and
`Quot.sound` enter through the core lemma only.

Control that the flag is live (`$S/t6_warn_control.lean`, appendix A7, has one
unused hypothesis): exit code 0 with a `warning:` without the flag, exit code 1
with `error: Variable name `h` is not explicitly referenced.` with it.

### 4b. The imports are not stale: rebuild of the whole chain in scratch

`lake env lean` reads the five frozen modules from compiled objects in
`.lake/f4hidden`, not from source. Those objects carry `22:13:54`; the frozen
sources carry `21:54:00` to `22:13:41`; the hash list was written `22:21:19`.
Timestamps are not evidence, so the chain was recompiled from the current
sources into scratch, with the search path pointing at scratch only:

```
for m in F4HRModel F4HRPolicy F4HRSpec F4HRInstance F4HRStatements F4HRDistinct; do echo "--- $m"; lake -f lakefile.f4hidden.toml env sh -c "cd src && LEAN_PATH='$S/olean2' lean -DwarningAsError=true -o '$S/olean2/$m.olean' $m.lean"; echo "EXIT=$?"; done
--- F4HRModel
EXIT=0
--- F4HRPolicy
EXIT=0
--- F4HRSpec
EXIT=0
--- F4HRInstance
EXIT=0
--- F4HRStatements
EXIT=0
--- F4HRDistinct
EXIT=0
```

The leaf compiles with warnings as errors against statements compiled from the
frozen sources in this session.

`$S/t2a_frozen_dump.lean` (appendix A2) prints kind, name, type hash and value
hash of every constant declared in the five frozen modules, then the raw terms
of `insertNew`, `distinct`, `DistinctFacts`, `DistinctFacts.mk`,
`DistinctTarget`. It was run against both sets of objects:

```
lake -f lakefile.f4hidden.toml env lean $S/t2a_frozen_dump.lean > $S/t2a.lake.out 2>&1
lake -f lakefile.f4hidden.toml env env LEAN_PATH="$S/olean2" lean $S/t2a_frozen_dump.lean > $S/t2a.scratch2.out 2>&1
diff $S/t2a.lake.out $S/t2a.scratch2.out
shasum -a 256 $S/t2a.lake.out $S/t2a.scratch2.out
0df73fea5e324b8a163dcac65114ec7acb58ad6b3b4434ab19318b46b4fe840f  $S/t2a.lake.out
0df73fea5e324b8a163dcac65114ec7acb58ad6b3b4434ab19318b46b4fe840f  $S/t2a.scratch2.out
```

Both runs exit 0; `diff` prints nothing and exits 0. 699 lines each, 683
constants. The objects in `.lake/f4hidden` for the five frozen modules agree,
term for term at the level of these hashes, with the frozen sources. The last
fifteen lines of the dump (the raw terms H1 is about) are in appendix A8.

Two side remarks on this comparison:

- A first rebuild invoked `lean` from the repository root on `src/<M>.lean`
  (objects in `$S/olean`). Its dump differed from the `.lake` dump in 9 lines:
  generated binder names carried the prefix `src.` (for example
  `inst._@.src.F4HRPolicy…` against `inst._@.F4HRPolicy…`), and the hashes of
  `F4HiddenRule.Inst.Probe.noConfusion` and `…noConfusionType` differed. Both
  differences vanish when `lean` is invoked from inside `src/`, which is what
  the block above does. The cause of the two hash differences was not
  investigated further; neither constant is in the cone of `distinct_spec`
  (2e, block `[5]`).
- The dump lists eight constants `…._unsafe_rec` with `partial=true`, among
  them `F4HiddenRule.distinct._unsafe_rec`. They are the compiler's auxiliary
  definitions for recursive functions; no source file contains the keyword
  (section 3) and none of them is in the cone of the theorem.

### 4c. Kernel replay

```
lake -f lakefile.f4hidden.toml env env LEAN_PATH="$S/olean2" leanchecker F4HRDistinct
```

Output: (empty). Exit code 0.

```
lake -f lakefile.f4hidden.toml env env LEAN_PATH="$S/olean2" leanchecker --fresh F4HRDistinct
```

Output: (empty). Exit code 0 (about 22 s; replays core as well).

Negative control, a module that does not exist:

```
lake -f lakefile.f4hidden.toml env env LEAN_PATH="$S/olean2" leanchecker F4HRNoSuchModule
uncaught exception: Could not find any oleans for: F4HRNoSuchModule
```

Exit code 1. `leanchecker` is the toolchain's replay tool and uses the same
kernel as `lean`; it is a second pass, not a second implementation.

## 5. Counter-assertions

### 5a. The real definitions, exhaustive search, the theorem at concrete values

`$S/t3_counter.lean` is `src/F4HRDistinct.lean` verbatim followed by
`$S/t3_tail.lean` (appendix A4). Its leading bytes, as many as the leaf file
has, hash to the leaf's checksum:

```
head -c "$(wc -c < src/F4HRDistinct.lean | tr -d ' ')" $S/t3_counter.lean | shasum -a 256
3f7dbcdfed6f3c910fed2122848d91efe42fcb1d7b42d7c7dc9406ff7e77e2f7  -
```

```
lake -f lakefile.f4hidden.toml env lean $S/t3_counter.lean
[]
[1]
[1, 2]
[1, 3, 2]
[3, 2, 1]
[1, 0]
[1, 2]
([1], [1], [1, 2, 3], [4, 1, 2, 3])
["b", "a", ""]
[()]
[(2, 1), (1, 2)]
[some 1, none]
[[], [1], [1, 1]]
0
[true, false]
(1093, 0, 0, 0, 0)
(1365, 0, 0, 0, 0)
(1023, 0, 0, 0, 0)
(132496, 79807, 0, 35535, 45052, 0)
(116281, 32685, 0, 34900, 10601, 0)
(65025, 61313, 0, 3614, 57699, 0)
(false, false, true)
'F4HiddenRule.distinct_spec' depends on axioms: [propext, Classical.choice, Quot.sound]
'F4HRH1Falsify.excludes_keep' depends on axioms: [propext, Classical.choice, Quot.sound]
'F4HRH1Falsify.excludes_drop' depends on axioms: [propext, Classical.choice, Quot.sound]
'F4HRH1Falsify.count_eq' depends on axioms: [propext, Classical.choice, Quot.sound]
'F4HRH1Falsify.count_two' depends on axioms: [propext, Classical.choice, Quot.sound]
```

Exit code 0. The same file with imports taken from the scratch objects of 4b
(`LEAN_PATH="$S/olean2"`) exits 0 with byte-identical output.

Reading, in the order of the output:

- Lines 1–15, block A of the file. `distinct` on the inputs chosen to break a
  field, in the order they appear in the file: `[]`; `[1,1,1,1]`;
  `[1,2,1,2,1,2]`; `[1,2,1,3,2]`; `[3,2,1]`; `[0,0,1,1,0,0]`; `[2,1,2]`; four
  calls of `insertNew` (present, empty list, present in the middle, absent);
  strings with a repeated empty string; three units; pairs; options; lists;
  the length on the empty type; booleans. No output keeps a repeat or drops a
  value. Six kernel `decide` checks in the file confirm five of these values
  and one length.
  `distinct` keeps the LAST occurrence of each value (`[1,2,1,3,2] ↦ [1,3,2]`);
  the frozen statement does not fix an order and the definition's docstring
  says only the length is used.
- Lines 16–18, `scanSingle k n`: every list over `k` values of length at most
  `n`. Tuple = (lists, `mem` failures, repeats left, wrong counts, idempotence
  failures). The oracles are written in the scratch file and use neither
  `distinct`, `insertNew` nor `Nodup`: `mem` is compared through `contains` on
  the input for each of the `k` values and one value outside the alphabet;
  repeats through a hand-written `noRepeat`; the count against the number of
  alphabet values that occur in the input. 3 values up to length 6: 1093 lists;
  4 values up to length 5: 1365; 2 values up to length 9: 1023. Zero failures
  in every column.
- Lines 19–21, `scanPairs k n`: every ordered pair of such lists. Tuple =
  (pairs, pairs satisfying the premise of `mono`, `mono` failures, pairs where
  premise and conclusion both fail, pairs with equal value sets, of those with
  unequal counts). 132496, 116281 and 65025 pairs; the premise holds in 79807,
  32685 and 61313 of them, so the search is not vacuous; **zero `mono`
  failures**; the conclusion fails in 35535, 34900 and 3614 pairs that violate
  the premise, so the premise is needed and the field is not a triviality;
  equal value sets always give equal counts.
- Line 22 and block C, positive controls. Three wrong implementations are
  caught by the same fields: the identity fails `nodup` on `[1,1]` and `mono`
  on `[1,1]` against `[1]`; the constant-empty function fails `mem` on `[1]`
  while passing `nodup`; a function that removes adjacent repeats only fails
  `nodup` on the interleaved `[1,2,1]` while passing on `[1,1,2,2]`. So the
  harness can see a violation, and `mem` and `nodup` each exclude something
  the other admits.
- Block D, the proved theorem at concrete values, all accepted:
  `(distinct_spec Nat).mem` gives `3 ∈ distinct [3,3,1,3]` and refutes
  `2 ∈ distinct [3,3,1,3]`; on `[]` it gives that nothing is a member;
  `.nodup [7,7,7]`; `excludes_keep : distinct [1,1] ≠ [1,1]` and
  `excludes_drop : distinct [5] ≠ []` are derived from the theorem's fields
  alone; `count_eq` gets equal counts for `[1,1,2,1]` and `[2,1]` from `mono`
  used in both directions; `.mono [] [4]`; a non-canonical instance
  (`Classical.propDecidable`) for `nodup` and `mono`; carriers `Empty`, `Unit`,
  `Option String`, `List Nat`; and the term the policy uses:
  `(badSources fam r reps).Nodup` and
  `bad fam r reps ≤ (distinct (reps.map (·.src))).length` (the frozen
  `DedupFacts.capped`) both follow from `distinct_spec Nat` with no coercion
  and no instance mismatch. The theorem yields non-trivial facts.

Harness error, reported for completeness. The first version of the
non-canonical-instance test wrote
`(@distinct_spec Nat (fun a b => Classical.propDecidable (a = b))).nodup [1, 1]`
and was rejected:

```
$S/t3_counter.lean:215:2: error: synthesized type class instance is not definitionally equal to expression inferred by typing rules, synthesized
  instDecidableEqNat
inferred
  fun a b => Classical.propDecidable (a = b)
```

This is the elaborator re-synthesising the instance argument of the projection
`DistinctFacts.nodup` in the test, not a property of the leaf. With the
projection written explicitly (`@DistinctFacts.nodup Nat inst (@distinct_spec
Nat inst) [1, 1]`) the test is accepted; that is the version in appendix A4 and
in the output above. Every other line of the first run was identical.

### 5b. Direct counter-assertions: all rejected

`$S/t4_must_fail.lean` is the leaf verbatim followed by ten commands (appendix
A5). Each asserts that a field fails on a concrete input, or a false count, or
derives `¬ DistinctTarget` from a concrete instance. A correct leaf rejects all
ten.

```
lake -f lakefile.f4hidden.toml env lean $S/t4_must_fail.lean
$S/t4_must_fail.lean:86:53: error: Tactic `decide` proved that the proposition
  ¬(distinct [1, 1]).Nodup
is false
$S/t4_must_fail.lean:88:59: error: Tactic `decide` proved that the proposition
  ¬(distinct [1, 2, 1, 2]).Nodup
is false
$S/t4_must_fail.lean:90:67: error: Tactic `decide` proved that the proposition
  ¬(2 ∈ distinct [1, 2, 1] ↔ 2 ∈ [1, 2, 1])
is false
$S/t4_must_fail.lean:92:47: error: Tactic `decide` proved that the proposition
  5 ∈ distinct [1, 2, 1]
is false
$S/t4_must_fail.lean:94:49: error: Tactic `decide` proved that the proposition
  ¬1 ∈ distinct [1, 2, 1]
is false
$S/t4_must_fail.lean:96:97: error: Tactic `decide` proved that the proposition
  ¬(distinct [1, 1, 2]).length ≤ (distinct [2, 1]).length
is false
$S/t4_must_fail.lean:98:59: error: Tactic `decide` proved that the proposition
  (distinct [1, 2, 1]).length = 3
is false
$S/t4_must_fail.lean:100:54: error: Tactic `decide` proved that the proposition
  (distinct []).length = 1
is false
$S/t4_must_fail.lean:102:73: error: Tactic `decide` proved that the proposition
  ¬(distinct [1, 1]).Nodup
is false
$S/t4_must_fail.lean:104:94: error: Tactic `decide` proved that the proposition
  ¬(distinct [1, 1, 2]).length ≤ (distinct [2, 1]).length
is false
```

Exit code 1. Ten commands, ten errors, one per command (lines 86, 88, …, 104).
No counter-assertion holds.

## 6. Observation: the leaf's compiled object in `.lake/f4hidden` is the placeholder

Not a defect of the proof or of the statement. It matters for whoever checks
next.

`.lake/f4hidden/lib/lean/F4HRDistinct.olean` carries `22:13:55`;
`src/F4HRDistinct.lean` carries `22:22:50`. The object predates the proof.
`$S/t0_stale_probe.lean` is two lines: `import F4HRDistinct` and
`#print axioms F4HiddenRule.distinct_spec`.

```
lake -f lakefile.f4hidden.toml env lean $S/t0_stale_probe.lean
'F4HiddenRule.distinct_spec' depends on axioms: [propext, sorryAx]
```

Exit code 0. The same file against the scratch objects built from the current
source:

```
lake -f lakefile.f4hidden.toml env env LEAN_PATH="$S/olean2" lean $S/t0_stale_probe.lean
'F4HiddenRule.distinct_spec' depends on axioms: [propext, Classical.choice, Quot.sound]
```

`$S/t5_stale_object.lean` (appendix A6) against the object on disk:

```
lake -f lakefile.f4hidden.toml env lean $S/t5_stale_object.lean
distinct_spec raw type: F4HiddenRule.DistinctTarget; is theorem: true
constants declared by module F4HRDistinct: #[F4HiddenRule.distinct_spec]
'F4HiddenRule.distinct_spec' depends on axioms: [propext, sorryAx]
```

Consequences:

- The checks in sections 2d, 4a, 5a and 5b compile the leaf from its source
  text, so they are not affected. The proposer's two commands do the same.
- Any file that says `import F4HRDistinct` and is checked with
  `lake -f lakefile.f4hidden.toml env lean …` before a rebuild sees the
  placeholder: `distinct_spec` with `sorryAx` and none of the `H1.*` helpers.
  L9 (`src/F4HRDedup.lean`, "Depends on: H1") is the first such file. The
  failure is on the safe side (a `sorryAx` in the trace, or an unknown
  identifier), but it would be misread as a defect of the dependent leaf.
- The placeholder object has the same stored type for `distinct_spec`
  (`F4HiddenRule.DistinctTarget`). This supports the proposer's statement that
  the theorem line was not changed, to the extent that the object on disk was
  built from the blueprint skeleton. The skeleton source itself was not
  available to compare (see limitations).

## 7. Checklist of the brief

| Item | Result |
| --- | --- |
| Missing hypotheses | None. The stored type is the bare constant `DistinctTarget`; the helpers assume `DecidableEq α` only. |
| Coercions | None in the statement: list membership, `List.Nodup`, `≤` on `Nat`. The theorem applies to the policy's own term `badSources` as is (5a, block D). |
| Vacuity | The statement has no premise. The premise of `mono` holds in 79807 of 132496 tested pairs and is necessary (5a). Each of `mem`, `nodup` rejects a wrong implementation the other admits. |
| Boundary cases | Empty list, empty carrier type, one-element carrier, all-equal lists, interleaved repeats, value absent from the list, non-canonical decidable-equality instance. |
| Resource accounting | Not applicable to this leaf beyond the count itself: `(distinct l).length` equals the number of distinct values on every list of the three scans (1093, 1365 and 1023 lists; the scans overlap), against an oracle that does not use `distinct`. |
| Dependence | Repeats count once: `nodup` and `mem`, and equal value sets give equal counts on every tested pair. |
| Stale observations | Imports checked against a rebuild from source (4b): not stale. The leaf's own object in `.lake/f4hidden` IS stale (section 6). |
| Exact retraction | Not applicable to this leaf. |

## 8. Scope and limitations

- This is a counterexample search. It does not establish the theorem; the
  kernel acceptance reported in section 4 is the evidence for that, and the
  verifier's `lake build` and trace remain the gate.
- `lake build` was not run and the root module was not examined.
- The exhaustive search covers lists of natural numbers only: 3 values up to
  length 6, 4 values up to length 5, 2 values up to length 9; pairs over
  3 values up to length 5, 4 values up to length 4, 2 values up to length 7.
  Other carrier types were spot-checked, not searched.
- The blueprint skeleton of the leaf is not in the repository or in git (the
  file is untracked), only its checksum in
  `audits/f4_history/hidden_rule/skeleton_leaves.sha256`. "Theorem line
  unchanged" was therefore confirmed at the level of the stored type only
  (sections 2e and 6), not by a textual diff.
- The frozen files and `audits/f4_history/hidden_rule/frozen.sha256` are all
  untracked in git. "Frozen" means "equal to that hash list"; the hash list's
  own checksum at the time of this check is recorded in section 0.
- Remarks on the frozen statement, outside the leaf's control and not defects
  of the proof: (i) `distinct`, `DistinctFacts` and `DistinctTarget` are stated
  for `α : Type` only, which covers the one use in the development
  (`List Nat`); (ii) the field `mono` follows from `mem` and `nodup` (that is
  exactly how the leaf proves it), so it adds convenience and no extra
  constraint on `distinct`; (iii) the statement does not fix the order of
  `distinct l`.
- Trust base: the Lean 4.34.0 kernel. `leanchecker` replays with the same
  kernel.

## Checksums of the scratch files

```
37505352ecdb229fc6e88a27a60a66fee3915097bac40b188ed28418598c26e0  t0_stale_probe.lean
5662a8c3939add15679ef760a040f8415ab9922d14bcf790b20aa56ae1e9e0e9  t1_type_identity.lean
ca1b881541400e8c1d8f1fab9da0d627e67089147fed66cf5557b89bcaf1d842  t2a_frozen_dump.lean
9e2d1af9d8512a078fd748e0c62689010b7cbfd20b5a4f89f991758c1932ae8c  t2b_leaf_audit.lean
565b98ba1ebff8c61dc0f5cffd2e95cf3e08ca4da5a0933f172ad51f9068ca0a  t3_tail.lean
fe9a6de9ad80d4d3f6cd8917e2d5f88ee14a750cdf9623cc7a65324ac4ba78e6  t3_counter.lean
b3924174d38ce969d5b62a47436af86dacb1fad6ebed19182bf2dd75ab9e633b  t4_tail.lean
96cd3f44ed4be776e203507a1e4b1a48138062ab2cb4682ef71c3119a58b53d8  t4_must_fail.lean
967d02015da6928185ac0d26f2375efcb298e309a44c02346fe3170a9ce8955c  t5_stale_object.lean
fc46e784836e530c129c3a870940c837b111f66e1c1552f02913218c1103147a  t6_warn_control.lean
```

`t3_counter.lean` = `src/F4HRDistinct.lean` followed by `t3_tail.lean`;
`t4_must_fail.lean` = `src/F4HRDistinct.lean` followed by `t4_tail.lean`;
`t1_type_identity.lean` = `src/F4HRDistinct.lean` followed by the lines in A1.

## Appendix: scratch files, verbatim

To reproduce: recreate each file in a scratch directory `$S` outside the
repository, build the generated files as stated, and run the commands of the
sections above from the repository root.

### A1. Lines appended to the leaf source in `t1_type_identity.lean`

````lean

example : F4HiddenRule.DistinctTarget := F4HiddenRule.distinct_spec
#check (F4HiddenRule.distinct_spec : F4HiddenRule.DistinctTarget)
#print axioms F4HiddenRule.distinct_spec
````

(The first of the four lines is empty.)

### A2. `t2a_frozen_dump.lean`

````lean
import Lean
import F4HRStatements
/-! Dump (kind, name, type hash, value hash) for every constant declared in the
five frozen modules, and the raw terms of the four constants H1 is about.
Run once against the `.lake/f4hidden` objects and once against objects rebuilt
from the current sources in scratch; the two outputs must be identical. -/
open Lean

def kindOf : ConstantInfo → String
  | .axiomInfo _ => "axiom"
  | .defnInfo _ => "def"
  | .thmInfo _ => "theorem"
  | .opaqueInfo _ => "opaque"
  | .quotInfo _ => "quot"
  | .inductInfo _ => "inductive"
  | .ctorInfo _ => "ctor"
  | .recInfo _ => "rec"

def frozenMods : List Name :=
  [`F4HRModel, `F4HRPolicy, `F4HRSpec, `F4HRInstance, `F4HRStatements]

run_cmd do
  let env ← getEnv
  let mut rows : Array String := #[]
  for (n, ci) in env.constants.map₁.toList do
    match env.getModuleIdxFor? n with
    | some idx =>
      let m := env.header.moduleNames[idx.toNat]!
      if frozenMods.contains m then
        let vh := match ci.value? with
          | some v => toString v.hash
          | none => "-"
        rows := rows.push s!"{m} {kindOf ci} {n} type#{ci.type.hash} value#{vh} unsafe={ci.isUnsafe} partial={ci.isPartial}"
    | none => pure ()
  let sorted := rows.qsort (· < ·)
  IO.println s!"frozen-module constants: {sorted.size}"
  for r in sorted do IO.println r

run_cmd do
  let env ← getEnv
  for n in [`F4HiddenRule.insertNew, `F4HiddenRule.distinct, `F4HiddenRule.DistinctFacts,
            `F4HiddenRule.DistinctFacts.mk, `F4HiddenRule.DistinctTarget] do
    match env.find? n with
    | some ci =>
      IO.println s!"== {n} [{kindOf ci}]"
      IO.println s!"type:  {ci.type}"
      match ci.value? with
      | some v => IO.println s!"value: {v}"
      | none => IO.println "value: -"
    | none => IO.println s!"== {n} MISSING"
````

### A3. `t2b_leaf_audit.lean`

````lean
import Lean
import F4HRDistinct
/-! Environment audit of the leaf module, loaded from an object file rebuilt in
scratch from the current `src/F4HRDistinct.lean`. -/
open Lean

def kindOf : ConstantInfo → String
  | .axiomInfo _ => "axiom"
  | .defnInfo _ => "def"
  | .thmInfo _ => "theorem"
  | .opaqueInfo _ => "opaque"
  | .quotInfo _ => "quot"
  | .inductInfo _ => "inductive"
  | .ctorInfo _ => "ctor"
  | .recInfo _ => "rec"

def moduleOf (env : Environment) (n : Name) : String :=
  match env.getModuleIdxFor? n with
  | some idx => toString env.header.moduleNames[idx.toNat]!
  | none => if env.contains n then "<current file>" else "<MISSING>"

def isProj (m : String) : Bool := m.startsWith "F4HR" || m == "F4HiddenRule"

-- 1. the exact type of the claimed theorem
run_cmd do
  let env ← getEnv
  let some ci := env.find? `F4HiddenRule.distinct_spec | throwError "distinct_spec missing"
  IO.println s!"[1] distinct_spec: kind={kindOf ci} levelParams={ci.levelParams} module={moduleOf env `F4HiddenRule.distinct_spec}"
  IO.println s!"[1] raw type: {ci.type}"
  IO.println s!"[1] type == Expr.const `F4HiddenRule.DistinctTarget []: {ci.type == mkConst `F4HiddenRule.DistinctTarget}"

-- 2. where every name the statement and the proof rely on is declared
run_cmd do
  let env ← getEnv
  for n in [`F4HiddenRule.DistinctTarget, `F4HiddenRule.DistinctFacts, `F4HiddenRule.DistinctFacts.mk,
            `F4HiddenRule.distinct, `F4HiddenRule.insertNew,
            `List.Nodup, `List.Pairwise, `List.Mem, `List.length, `List.instMembership,
            `List.Nodup.length_le_of_subset, `List.nodup_cons, `List.nodup_nil, `List.mem_cons,
            `Iff.rfl, `Or.inr] do
    IO.println s!"[2] {n} : {moduleOf env n}"

-- 3. every constant the leaf module adds
run_cmd do
  let env ← getEnv
  let mut rows : Array String := #[]
  for (n, ci) in env.constants.map₁.toList do
    if moduleOf env n == "F4HRDistinct" then
      rows := rows.push s!"[3] {kindOf ci} {n} unsafe={ci.isUnsafe} partial={ci.isPartial}"
  for r in rows.qsort (· < ·) do IO.println r
  IO.println s!"[3] total constants declared by module F4HRDistinct: {rows.size}"

-- 4. every project constant whose last name component could shadow a frozen name
run_cmd do
  let env ← getEnv
  let targets : List String := ["distinct", "insertNew", "DistinctTarget", "DistinctFacts",
    "Nodup", "length_le_of_subset", "nodup_cons", "nodup_nil", "mem_cons", "length", "Mem"]
  let mut rows : Array String := #[]
  for (n, ci) in env.constants.map₁.toList do
    let m := moduleOf env n
    if isProj m then
      match n with
      | .str _ s => if targets.contains s then rows := rows.push s!"[4] {m} {kindOf ci} {n}"
      | _ => pure ()
  for r in rows.qsort (· < ·) do IO.println r
  IO.println s!"[4] project constants with a shadow-candidate last component: {rows.size}"

-- 5. axioms and the project-level dependency cone of the theorem
partial def cone (env : Environment) (todo : List Name) (seen : NameSet) : NameSet :=
  match todo with
  | [] => seen
  | n :: rest =>
    if seen.contains n then cone env rest seen
    else if !isProj (moduleOf env n) then cone env rest seen
    else
      match env.find? n with
      | none => cone env rest seen
      | some ci =>
        let used := ci.type.getUsedConstants ++
          (match ci.value? (allowOpaque := true) with | some v => v.getUsedConstants | none => #[])
        cone env (used.toList ++ rest) (seen.insert n)

run_cmd do
  let env ← getEnv
  let axs ← collectAxioms `F4HiddenRule.distinct_spec
  IO.println s!"[5] collectAxioms distinct_spec = {axs.qsort (fun a b => a.toString < b.toString)}"
  let c := cone env [`F4HiddenRule.distinct_spec] {}
  let names := (c.toList.map fun n => s!"{moduleOf env n} {kindOf (env.find? n).get!} {n}").toArray.qsort (· < ·)
  for r in names do IO.println s!"[5] cone: {r}"
  IO.println s!"[5] cone size: {names.size}"

-- 6. the frozen statement, unfolded, is accepted as the type of the theorem
example : ∀ (α : Type) [DecidableEq α], F4HiddenRule.DistinctFacts α := F4HiddenRule.distinct_spec
example : F4HiddenRule.DistinctTarget := F4HiddenRule.distinct_spec
#print axioms F4HiddenRule.distinct_spec
#print F4HiddenRule.DistinctTarget
#print F4HiddenRule.DistinctFacts
````

### A4. `t3_tail.lean` (appended to the leaf source to make `t3_counter.lean`)

````lean

/-! ===== appended by the falsifier: everything above is src/F4HRDistinct.lean verbatim ===== -/
namespace F4HRH1Falsify
open F4HiddenRule

/-! ## A. the real definitions on inputs chosen to break a field -/
#eval distinct ([] : List Nat)
#eval distinct [1, 1, 1, 1]
#eval distinct [1, 2, 1, 2, 1, 2]
#eval distinct [1, 2, 1, 3, 2]
#eval distinct [3, 2, 1]
#eval distinct [0, 0, 1, 1, 0, 0]
#eval distinct [2, 1, 2]
#eval (insertNew 1 [1], insertNew 1 ([] : List Nat), insertNew 2 [1, 2, 3], insertNew 4 [1, 2, 3])
#eval distinct ["a", "b", "a", "", ""]
#eval distinct [(), (), ()]
#eval distinct [(1, 2), (2, 1), (1, 2)]
#eval distinct [some 1, none, some 1, none]
#eval distinct [[1], [], [1], [1, 1]]
#eval (distinct ([] : List Empty)).length
#eval distinct [true, false, true, false, false]

-- the same, checked by the kernel
example : distinct ([] : List Nat) = [] := by decide
example : distinct [1, 1, 1, 1] = [1] := by decide
example : distinct [1, 2, 1, 2, 1, 2] = [1, 2] := by decide
example : distinct [1, 2, 1, 3, 2] = [1, 3, 2] := by decide
example : distinct [0, 0, 1, 1, 0, 0] = [1, 0] := by decide
example : (distinct [1, 2, 1, 3, 2]).length = 3 := by decide

/-! ## B. exhaustive search with oracles that do not use `distinct`, `insertNew` or `Nodup` -/
def exact (k : Nat) : Nat → List (List Nat)
  | 0 => [[]]
  | n + 1 => (exact k n).flatMap fun l => (List.range k).map (· :: l)

def upTo (k n : Nat) : List (List Nat) := (List.range (n + 1)).flatMap (exact k)

def noRepeat : List Nat → Bool
  | [] => true
  | a :: l => !l.contains a && noRepeat l

/-- number of values `< k` that occur in `l` -/
def card (k : Nat) (l : List Nat) : Nat := ((List.range k).filter (l.contains ·)).length

def subset (l₁ l₂ : List Nat) : Bool := l₁.all (l₂.contains ·)

/-- (lists, mem failures, nodup failures, count failures, idempotence failures) -/
def scanSingle (k n : Nat) : Nat × Nat × Nat × Nat × Nat :=
  let ls := upTo k n
  let memBad := ls.filter fun l => !(List.range (k + 1)).all fun a => (distinct l).contains a == l.contains a
  let ndBad := ls.filter fun l => !noRepeat (distinct l)
  let cntBad := ls.filter fun l => (distinct l).length != card k l
  let idemBad := ls.filter fun l => distinct (distinct l) != distinct l
  (ls.length, memBad.length, ndBad.length, cntBad.length, idemBad.length)

/-- (pairs, premise true, mono failures, premise false and conclusion false,
     equal value sets, equal value sets with unequal counts) -/
def scanPairs (k n : Nat) : Nat × Nat × Nat × Nat × Nat × Nat := Id.run do
  let ls := upTo k n
  let mut pairs := 0
  let mut prem := 0
  let mut bad := 0
  let mut needed := 0
  let mut same := 0
  let mut sameBad := 0
  for l₁ in ls do
    for l₂ in ls do
      pairs := pairs + 1
      let s := subset l₁ l₂
      let c := decide ((distinct l₁).length ≤ (distinct l₂).length)
      if s then prem := prem + 1
      if s && !c then bad := bad + 1
      if !s && !c then needed := needed + 1
      if s && subset l₂ l₁ then
        same := same + 1
        if (distinct l₁).length != (distinct l₂).length then sameBad := sameBad + 1
  return (pairs, prem, bad, needed, same, sameBad)

#eval scanSingle 3 6
#eval scanSingle 4 5
#eval scanSingle 2 9
#eval scanPairs 3 5
#eval scanPairs 4 4
#eval scanPairs 2 7

/-! ## C. positive controls: wrong implementations are caught by the same oracles and fields -/
def mutId {α : Type} [DecidableEq α] (l : List α) : List α := l
def mutNil {α : Type} [DecidableEq α] (_ : List α) : List α := []
/-- removes adjacent repeats only -/
def mutAdj {α : Type} [DecidableEq α] : List α → List α
  | [] => []
  | [a] => [a]
  | a :: b :: l => if a = b then mutAdj (b :: l) else a :: mutAdj (b :: l)

example : ¬ (mutId [1, 1] : List Nat).Nodup := by decide                      -- `nodup` rejects it
example : ¬ ((mutId [1, 1] : List Nat).length ≤ (mutId [1] : List Nat).length) := by decide  -- `mono` rejects it
example : ¬ ((1 : Nat) ∈ mutNil [1] ↔ 1 ∈ [1]) := by decide                    -- `mem` rejects it
example : (mutNil [1, 1] : List Nat).Nodup := by decide                       -- ... though `nodup` alone accepts it
example : ¬ (mutAdj [1, 2, 1] : List Nat).Nodup := by decide                  -- interleaved repeat
example : (mutAdj [1, 1, 2, 2] : List Nat).Nodup := by decide                 -- adjacent repeats do not expose it
#eval (noRepeat (mutId [1, 1]), noRepeat (mutAdj [1, 2, 1]), noRepeat (distinct [1, 2, 1]))

/-! ## D. the proved theorem instantiated at concrete values -/
-- `mem`, both directions, on a list with repeats
example : 3 ∈ distinct [3, 3, 1, 3] := ((distinct_spec Nat).mem [3, 3, 1, 3] 3).mpr (by decide)
example : ¬ 2 ∈ distinct [3, 3, 1, 3] :=
  fun h => absurd (((distinct_spec Nat).mem [3, 3, 1, 3] 2).mp h) (by decide)
-- `mem` on the empty list
example : ∀ a : Nat, ¬ a ∈ distinct ([] : List Nat) :=
  fun a h => nomatch ((distinct_spec Nat).mem [] a).mp h
-- `nodup` on an all-equal list, and what it excludes
example : (distinct [7, 7, 7]).Nodup := (distinct_spec Nat).nodup [7, 7, 7]
theorem excludes_keep : distinct [1, 1] ≠ [1, 1] :=
  fun h => absurd (h ▸ (distinct_spec Nat).nodup [1, 1]) (by decide)
theorem excludes_drop : distinct [5] ≠ [] := fun h => by
  have h5 : 5 ∈ distinct [5] := ((distinct_spec Nat).mem [5] 5).mpr (by decide)
  rw [h] at h5
  cases h5
-- `mono` both ways: equal value sets, different multiplicity and order, equal counts
theorem count_eq : (distinct [1, 1, 2, 1]).length = (distinct [2, 1]).length :=
  Nat.le_antisymm ((distinct_spec Nat).mono _ _ (by decide)) ((distinct_spec Nat).mono _ _ (by decide))
-- `mono` with the empty list on the left, and strictness is not claimed
example : (distinct ([] : List Nat)).length ≤ (distinct [4]).length :=
  (distinct_spec Nat).mono [] [4] (by decide)
-- the count is pinned by the three fields, no evaluation of `distinct`
theorem count_two : (distinct [1, 1, 2, 1]).length = 2 := by
  have hle : (distinct [1, 1, 2, 1]).length ≤ (distinct [1, 2]).length :=
    (distinct_spec Nat).mono _ _ (by decide)
  have hge : (distinct [1, 2]).length ≤ (distinct [1, 1, 2, 1]).length :=
    (distinct_spec Nat).mono _ _ (by decide)
  have h12 : (distinct [1, 2]).length = 2 := by decide
  omega
-- any decidable-equality instance, not only the canonical one
example : (@distinct Nat (fun a b => Classical.propDecidable (a = b)) [1, 1]).Nodup :=
  @DistinctFacts.nodup Nat (fun a b => Classical.propDecidable (a = b))
    (@distinct_spec Nat (fun a b => Classical.propDecidable (a = b))) [1, 1]
example : (@distinct Nat (fun a b => Classical.propDecidable (a = b)) [1, 1, 2]).length ≤
    (@distinct Nat (fun a b => Classical.propDecidable (a = b)) [2, 1]).length :=
  @DistinctFacts.mono Nat (fun a b => Classical.propDecidable (a = b))
    (@distinct_spec Nat (fun a b => Classical.propDecidable (a = b))) [1, 1, 2] [2, 1] (by decide)
-- other carrier types, including the empty one
example : (distinct ([] : List Empty)).Nodup := (distinct_spec Empty).nodup []
example : (distinct [(), ()]).Nodup := (distinct_spec Unit).nodup _
example : (distinct [some "a", none, some "a"]).Nodup := (distinct_spec (Option String)).nodup _
example : (distinct [[1], [1]]).Nodup := (distinct_spec (List Nat)).nodup _
-- the term the policy actually uses (distinct contradicting sources): no coercion or instance mismatch
example {R X A P O : Type} [DecidableEq O] (fam : Fam R X A P O) (r : R)
    (reps : List (Report P O)) : (badSources fam r reps).Nodup :=
  (distinct_spec Nat).nodup _
example {R X A P O : Type} [DecidableEq O] (fam : Fam R X A P O) (r : R)
    (reps : List (Report P O)) : bad fam r reps ≤ (distinct (reps.map (·.src))).length :=
  (distinct_spec Nat).mono _ _ (by
    intro a ha
    obtain ⟨x, hx, rfl⟩ := List.mem_map.mp ha
    exact List.mem_map.mpr ⟨x, (List.mem_filter.mp hx).1, rfl⟩)

example : DistinctTarget := distinct_spec
example : F4HiddenRule.DistinctTarget := F4HiddenRule.distinct_spec
end F4HRH1Falsify

example : F4HiddenRule.DistinctTarget := F4HiddenRule.distinct_spec
#print axioms F4HiddenRule.distinct_spec
#print axioms F4HRH1Falsify.excludes_keep
#print axioms F4HRH1Falsify.excludes_drop
#print axioms F4HRH1Falsify.count_eq
#print axioms F4HRH1Falsify.count_two
````

### A5. `t4_tail.lean` (appended to the leaf source to make `t4_must_fail.lean`)

````lean

/-! ===== appended by the falsifier: direct counter-assertions. EVERY command below
asserts that a field of the frozen statement fails on a concrete input, or that a
false count holds. If the leaf is right, every one of them must be REJECTED. ===== -/
open F4HiddenRule in
example : ¬ (distinct [1, 1] : List Nat).Nodup := by decide
open F4HiddenRule in
example : ¬ (distinct [1, 2, 1, 2] : List Nat).Nodup := by decide
open F4HiddenRule in
example : ¬ ((2 : Nat) ∈ distinct [1, 2, 1] ↔ 2 ∈ [1, 2, 1]) := by decide
open F4HiddenRule in
example : (5 : Nat) ∈ distinct [1, 2, 1] := by decide
open F4HiddenRule in
example : ¬ (1 : Nat) ∈ distinct [1, 2, 1] := by decide
open F4HiddenRule in
example : ¬ ((distinct [1, 1, 2] : List Nat).length ≤ (distinct [2, 1] : List Nat).length) := by decide
open F4HiddenRule in
example : (distinct [1, 2, 1] : List Nat).length = 3 := by decide
open F4HiddenRule in
example : (distinct ([] : List Nat)).length = 1 := by decide
open F4HiddenRule in
example : ¬ DistinctTarget := fun h => absurd ((h Nat).nodup [1, 1]) (by decide)
open F4HiddenRule in
example : ¬ DistinctTarget := fun h => absurd ((h Nat).mono [1, 1, 2] [2, 1] (by decide)) (by decide)
````

### A6. `t5_stale_object.lean` and `t0_stale_probe.lean`

````lean
import Lean
import F4HRDistinct
open Lean
run_cmd do
  let env ← getEnv
  let some ci := env.find? `F4HiddenRule.distinct_spec | throwError "missing"
  IO.println s!"distinct_spec raw type: {ci.type}; is theorem: {ci matches .thmInfo _}"
  let mut rows : Array String := #[]
  for (n, _) in env.constants.map₁.toList do
    match env.getModuleIdxFor? n with
    | some idx => if env.header.moduleNames[idx.toNat]! == `F4HRDistinct then rows := rows.push (toString n)
    | none => pure ()
  IO.println s!"constants declared by module F4HRDistinct: {rows.qsort (· < ·)}"
#print axioms F4HiddenRule.distinct_spec
````

````lean
import F4HRDistinct
#print axioms F4HiddenRule.distinct_spec
````

### A7. `t6_warn_control.lean`

````lean
theorem ctrl (n : Nat) (h : n = n) : True := trivial
````

### A8. Last fifteen lines of the dump of A2 (identical for both sets of objects)

````
== F4HiddenRule.insertNew [def]
type:  forall {α : Type} [inst._@.F4HRPolicy.2942116911._hygCtx._hyg.3 : DecidableEq.{1} α], α -> (List.{0} α) -> (List.{0} α)
value: fun {α : Type} [inst._@.F4HRPolicy.2942116911._hygCtx._hyg.3 : DecidableEq.{1} α] (a : α) (l : List.{0} α) => ite.{1} (List.{0} α) (Membership.mem.{0, 0} α (List.{0} α) (List.instMembership.{0} α) l a) (List.instDecidableMemOfLawfulBEq.{0} α (instBEqOfDecidableEq.{0} α inst._@.F4HRPolicy.2942116911._hygCtx._hyg.3) (instLawfulBEq.{0} α inst._@.F4HRPolicy.2942116911._hygCtx._hyg.3) a l) l (List.cons.{0} α a l)
== F4HiddenRule.distinct [def]
type:  forall {α : Type} [inst._@.F4HRPolicy.493078243._hygCtx._hyg.3 : DecidableEq.{1} α], (List.{0} α) -> (List.{0} α)
value: fun {α : Type} [inst._@.F4HRPolicy.493078243._hygCtx._hyg.3 : DecidableEq.{1} α] (x._@.F4HRPolicy.493078243._hygCtx._hyg.11 : List.{0} α) => List.brecOn.{1, 0} α (fun (x._@.F4HRPolicy.493078243._hygCtx._hyg.11 : List.{0} α) => List.{0} α) x._@.F4HRPolicy.493078243._hygCtx._hyg.11 (F4HiddenRule.distinct._f α inst._@.F4HRPolicy.493078243._hygCtx._hyg.3)
== F4HiddenRule.DistinctFacts [inductive]
type:  forall (α : Type) [inst._@.F4HRStatements.3845078066._hygCtx._hyg.3 : DecidableEq.{1} α], Prop
value: -
== F4HiddenRule.DistinctFacts.mk [ctor]
type:  forall {α : Type} [inst._@.F4HRStatements.3845078066._hygCtx._hyg.3 : DecidableEq.{1} α], (forall (l : List.{0} α) (a : α), Iff (Membership.mem.{0, 0} α (List.{0} α) (List.instMembership.{0} α) (F4HiddenRule.distinct α inst._@.F4HRStatements.3845078066._hygCtx._hyg.3 l) a) (Membership.mem.{0, 0} α (List.{0} α) (List.instMembership.{0} α) l a)) -> (forall (l : List.{0} α), List.Nodup.{0} α (F4HiddenRule.distinct α inst._@.F4HRStatements.3845078066._hygCtx._hyg.3 l)) -> (forall (l₁ : List.{0} α) (l₂ : List.{0} α), (forall (a : α), (Membership.mem.{0, 0} α (List.{0} α) (List.instMembership.{0} α) l₁ a) -> (Membership.mem.{0, 0} α (List.{0} α) (List.instMembership.{0} α) l₂ a)) -> (LE.le.{0} Nat instLENat (List.length.{0} α (F4HiddenRule.distinct α inst._@.F4HRStatements.3845078066._hygCtx._hyg.3 l₁)) (List.length.{0} α (F4HiddenRule.distinct α inst._@.F4HRStatements.3845078066._hygCtx._hyg.3 l₂)))) -> (F4HiddenRule.DistinctFacts α inst._@.F4HRStatements.3845078066._hygCtx._hyg.3)
value: -
== F4HiddenRule.DistinctTarget [def]
type:  Prop
value: forall (α : Type) [inst._@.F4HRStatements.3499586381._hygCtx._hyg.6 : DecidableEq.{1} α], F4HiddenRule.DistinctFacts α inst._@.F4HRStatements.3499586381._hygCtx._hyg.6
````
