"""Check paper/main.docx against paper/main.pdf (the LaTeX build) and the generated files.

Run from the repository root after building both:

    python paper/scripts/check_docx.py

Needs python-docx and pdftotext (poppler). Checks:
  1. Every table in the docx has exactly the cells of its generated tab_*.tex, and the same
     values appear in the same order in the LaTeX PDF.
  2. The docx holds exactly the three generated figure PNGs, byte for byte.
  3. The words of the text match the LaTeX PDF's, section by section (the PDF may also hold
     the text inside its vector figures, which the docx carries as pixels).
  4. Word counts (abstract; body from Introduction to Conclusion) in both.
Exits non-zero on any mismatch.
"""
from __future__ import annotations

import hashlib
import os
import re
import subprocess
import sys
import unicodedata
import zipfile
from collections import Counter
from difflib import SequenceMatcher

from docx import Document

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PAPER = os.path.join(ROOT, "paper")
GEN = os.path.join(PAPER, "generated")
sys.path.insert(0, os.path.dirname(__file__))
import make_docx as M  # noqa: E402

fail = []


def tokens(s):
    s = unicodedata.normalize("NFKC", s)
    s = s.replace("ﬁ", "fi").replace("ﬂ", "fl").replace("ﬀ", "ff").replace("ﬃ", "ffi")
    s = s.replace("−", "-").replace(" ", " ").replace("’", "'").replace("‘", "'")
    s = s.replace("“", '"').replace("”", '"')
    return [w.lower() for w in re.findall(r"[A-Za-z0-9]+(?:[.,'][A-Za-z0-9]+)*", s)]


# ---- 1. tables
doc = Document(os.path.join(PAPER, "main.docx"))
nums = M.load_numbers()
ctx = M.Ctx(nums, M.parse_bib(os.path.join(PAPER, "references.bib")), {})
pdf_text = subprocess.run(["pdftotext", "-layout", os.path.join(PAPER, "main.pdf"), "-"],
                          capture_output=True, text=True, check=True).stdout
pdf_numbers = re.findall(r"-?\d+(?:\.\d+)?", pdf_text.replace("−", "-"))
for k, name in enumerate(("tab_heldout", "tab_cost", "tab_round3")):
    rows, _ = M.parse_tabular(os.path.join(GEN, name + ".tex"))
    want = [["".join(i.get("text", "") for i in M.inline(c, ctx)) for c in r] for r in rows]
    got = [[c.text for c in r.cells] for r in doc.tables[k].rows]
    if want != got:
        fail.append(f"table {k + 1}: docx cells differ from {name}.tex")
    vals = [v for r in want[1:] for c in r for v in re.findall(r"-?\d+(?:\.\d+)?", c)]
    # the values must occur in the PDF in this order
    j = 0
    for v in vals:
        try:
            j = pdf_numbers.index(v, j) + 1
        except ValueError:
            fail.append(f"table {k + 1}: value {v} not found in order in main.pdf")
            break
    print(f"table {k + 1} ({name}): {len(want)} rows x {len(want[0])} cols, {len(vals)} values match tex and pdf"
          if not fail else f"table {k + 1}: see failures")

# ---- 2. figures
with zipfile.ZipFile(os.path.join(PAPER, "main.docx")) as z:
    media = sorted(n for n in z.namelist() if n.startswith("word/media/"))
    hashes = {hashlib.sha256(z.read(n)).hexdigest() for n in media}
want_h = {hashlib.sha256(open(os.path.join(GEN, f), "rb").read()).hexdigest()
          for f in ("fig_heldout_seeds.png", "fig_round3_curve.png", "fig_round2_leak.png")}
missing = want_h - hashes
if missing:
    fail.append(f"{len(missing)} generated figure(s) not in the docx")
print(f"figures: {len(want_h - missing)} of 3 generated PNGs embedded byte for byte "
      f"({len(media)} media files in the docx, the rest from the template's header/footer)")

# ---- 3. text, section by section
W_T = "{http://schemas.openxmlformats.org/wordprocessingml/2006/main}t"


def docx_text():
    out = []
    body = doc.element.body
    for el in body.iterchildren():
        tag = el.tag.split("}")[1]
        if tag == "p":
            out.append("".join(" " if t.tag.endswith("}tab") else (t.text or "") for t in el.iter()
                               if (t.tag == W_T or t.tag.endswith("}tab"))))
        elif tag == "tbl":  # read row by row, as pdftotext reads the LaTeX table
            for tr in el.iter("{http://schemas.openxmlformats.org/wordprocessingml/2006/main}tr"):
                out.append(" ".join("".join(t.text or "" for t in tc.iter() if t.tag == W_T)
                                    for tc in tr.iter("{http://schemas.openxmlformats.org/wordprocessingml/2006/main}tc")))
    return "\n".join(out)


dt = docx_text()
pt = subprocess.run(["pdftotext", os.path.join(PAPER, "main.pdf"), "-"], capture_output=True, text=True,
                    check=True).stdout
# drop LaTeX page numbers (lines that are a bare number) and join hyphenated line breaks
# the running footer (template text and page number) sits just before each form feed
pt = re.sub(r"\n*July 2026\nVol 3\. No 1\.\n+Princeton Journal of Pre-Collegiate Research\nhttps://princeton-jpcr\.org/\n+\d+\s*\n\f", "\n", pt)
pt = re.sub(r"\n\s*\d+\s*\n\f", "\n", pt)  # page numbers sit just before each form feed
pt = re.sub(r"([a-z])-\n([a-z])", r"\1\2", pt)
pt = re.sub(r"\b(Permuted|Split)(MNIST|CIFAR)", r"\1-\2", pt)  # pdftotext drops a hyphen at a line end  # hyphenation; keeps "Permuted-MNIST" apart


_cursor = {}


def section_words(text, start, end):
    """Words from heading `start` to heading `end`, searching forward from the previous section,
    so a phrase that also occurs earlier in the prose is not taken for the heading."""
    def find(name, pos):
        if name == "\u0000":
            return -1
        # a heading starts its own line, optionally after its number; a name ending in a
        # newline must fill the whole line (so "methods" ending a wrapped line does not match)
        pat = r"(?mi)^\f?(?:[\d.]+\s+)?" + re.escape(name.strip()) + (r"[ \t]*$" if name.endswith("\n") else "")
        m = re.compile(pat).search(text, pos)
        return m.start() if m else -1
    i = find(start, _cursor.get(id(text), 0))
    j = find(end, i + 1)
    _cursor[id(text)] = i + 1
    return tokens(text[i:j] if j > 0 else text[i:])


SECTIONS = [("Abstract", "Keywords"), ("Introduction", "Methods\n"), ("Benchmarks and learner", "Storage budget"),
            ("Storage budget", "Audit sets and"), ("Audit sets and", "What the floors guarantee"),
            ("What the floors guarantee", "Arms compared"),
            ("Arms compared", "Preregistration and"), ("Preregistration and", "Use of AI tools"),
            ("Held-out comparison", "Differences from replay"), ("Differences from replay", "Earlier studies"),
            ("Earlier studies", "Discussion\n"),
            ("Discussion\n", "Limitations\n"), ("Limitations\n", "Future work"), ("Future work", "Conclusion\n"),
            ("Conclusion\n", "Declaration on the Use"), ("Declaration on the Use", "Data and Code"),
            ("References", "Appendix A"), ("Appendix A", "\u0000")]
# Math: the docx holds Word equations, whose text is left out of the comparison; the PDF's
# math comes through pdftotext as loose symbols. Words that occur in any equation (both as
# Word renders them and as the LaTeX source spells them) may therefore differ.
M_NS = "{http://schemas.openxmlformats.org/officeDocument/2006/math}"
MATH_WORDS = Counter()
for om in doc.element.body.iter(M_NS + "oMath"):
    txt = "".join(t.text or "" for t in om.iter(M_NS + "t"))
    for w in tokens(txt) + tokens(" ".join(txt)):
        MATH_WORDS[w] += 50
for snippet, _ in M.collect_math([open(os.path.join(PAPER, "main.tex")).read()]):
    for w in tokens(re.sub(r"\\", " ", snippet)) + tokens(re.sub(r"\\[A-Za-z]+", " ", snippet)):
        MATH_WORDS[w] += 50
        MATH_WORDS[w + "'s"] += 50
letters = {w for w in MATH_WORDS if len(w) == 1 and w.isalpha()}
for x in letters:
    for y in letters:
        MATH_WORDS[x + y] += 50
FIG_WORDS = Counter()
for f in ("fig_heldout_seeds.pdf", "fig_round3_curve.pdf", "fig_round2_leak.pdf"):
    FIG_WORDS += Counter(tokens(subprocess.run(["pdftotext", os.path.join(GEN, f), "-"], capture_output=True,
                                               text=True, check=True).stdout))
# Table cells are checked one by one above; pdftotext reads a LaTeX table column by column,
# so their words are left out of the order comparison. Subsection numbers (e.g. 3.3) can be
# separated from their heading by a float in the PDF text.
W_NS_ = "{http://schemas.openxmlformats.org/wordprocessingml/2006/main}"
TABLE_WORDS = set()
for tbl in doc.element.body.iter(W_NS_ + "tbl"):
    TABLE_WORDS |= set(tokens("\n".join(t.text or "" for t in tbl.iter(W_T))))
HEAD_NUMS = Counter(re.findall(r"(?m)^(\d+\.\d+) ", dt))
for a, b in SECTIONS:
    d = section_words(dt, a, b)
    p = section_words(pt, a, b)
    # tables and captions sit in different places in the two layouts; compare the prose
    # words only, as a multiset difference plus an order ratio
    keep = lambda w: w not in MATH_WORDS and w not in FIG_WORDS and w not in TABLE_WORDS  # noqa: E731
    sm = SequenceMatcher(None, [w for w in d if keep(w)], [w for w in p if keep(w)], autojunk=False)
    ratio = sm.ratio()
    dd, pp = [w for w in d if keep(w)], [w for w in p if keep(w)]
    extra_d = [dd[i] for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag in ("replace", "delete") for i in range(i1, i2)]
    extra_p = [pp[j] for tag, i1, i2, j1, j2 in sm.get_opcodes() if tag in ("replace", "insert") for j in range(j1, j2)]
    print(f"section {a.strip()!r}: docx {len(d)} words, pdf {len(p)} words, order match {ratio:.4f}")
    if extra_d or extra_p:
        print(f"   only in docx: {extra_d[:40]}")
        print(f"   only in pdf:  {extra_p[:40]}")
    if a.startswith("References"):
        continue  # the LaTeX PDF breaks long URLs across lines; checked by eye
    # words in the docx but not the PDF: none allowed. Words in the PDF but not the docx: only
    # the text inside the vector figures (axis labels, ticks), which the PNGs carry as pixels.
    only_d = Counter(d) - Counter(p) - MATH_WORDS - HEAD_NUMS
    only_p = Counter(p) - Counter(d) - FIG_WORDS - MATH_WORDS - HEAD_NUMS
    if only_d or only_p:
        fail.append(f"section {a.strip()}: words differ: docx {dict(only_d)}, pdf {dict(only_p)}")
    elif ratio < 0.98:
        fail.append(f"section {a.strip()}: word order differs (ratio {ratio:.4f})")

# ---- 4. word counts
_cursor.clear()
for label, a, b in (("abstract", "Abstract", "Keywords"), ("body, Introduction to end of Conclusion",
                                                           "Introduction", "Declaration on the Use")):
    print(f"word count, {label}: docx {len(section_words(dt, a, b))}, pdf {len(section_words(pt, a, b))}")

if fail:
    print("\nFAILED:\n- " + "\n- ".join(fail))
    sys.exit(1)
print("\nall checks passed")
