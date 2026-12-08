# Verifier N2, gate G7: every file pointer in a markdown note, resolved and tested for existence.
import os, re, sys
root, note = sys.argv[1], sys.argv[2]
base = os.path.dirname(note)
cp = os.path.dirname(base)   # audits/f4_history/causal_public
txt = open(os.path.join(root, note)).read()
cands = []
for m in re.finditer(r"\]\(([^)#]+)\)", txt):
    cands.append(("link", m.group(1)))
for m in re.finditer(r"`([^`\n]+)`", txt):
    t = m.group(1).strip()
    if " " in t or t.startswith("-") or "$" in t or "*" in t or t.startswith("/tmp"):
        continue
    if "/" in t or re.search(r"\.(md|py|cpp|tsv|json|txt|sha256|sh|gz|jsonl)$", t):
        cands.append(("code", t))
for l in txt.split("\n"):
    for m in re.finditer(r"(audits/[A-Za-z0-9_./-]+)", l):
        cands.append(("path", m.group(1)))
seen = set(); missing = []; ok = 0
for kind, t in cands:
    if (kind, t) in seen:
        continue
    seen.add((kind, t))
    tries = [os.path.join(root, base, t), os.path.join(root, t), os.path.join(root, cp, t)]
    hit = [p for p in tries if os.path.exists(p)]
    if hit:
        ok += 1
        print("  exists  %-5s %s  ->  %s" % (kind, t, os.path.relpath(os.path.realpath(hit[0]), os.path.realpath(root))))
    else:
        missing.append((kind, t))
        print("  MISSING %-5s %s" % (kind, t))
print("pointers found %d ; existing %d ; missing %d : %s" % (len(seen), ok, len(missing), missing))
print("literal VERIFIER_SECTION_PENDING present:", "VERIFIER_SECTION_PENDING" in txt)
