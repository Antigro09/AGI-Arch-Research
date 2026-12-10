"""Build paper/main.docx from paper/main.tex on the PJPCR Word template.

Run from the repository root, after scripts/make_figures.py:

    python paper/scripts/make_docx.py

Needs python-docx. Sources, and nothing else:
  paper/main.tex                      text, structure, captions
  paper/generated/numbers.tex         every \\Num... value
  paper/generated/tab_*.tex           tables, rebuilt as real Word tables
  paper/generated/fig_*.png           figures (300 dpi, drawn by make_figures.py)
  paper/references.bib                reference list (APA 7) and in-text citations
  paper/template/PJPCR_Manuscript_Template.docx   page size, margins, header, footer, page
                                      numbers and the type sizes the template uses

The journal's submission guidelines are applied over the template: Times New Roman 12 pt,
double spacing, justified body text, page numbers on every page. The template's footer
metadata (issue date, volume, journal name) is replaced by the page number alone. Math is
converted to native Word equations (OMML) with pandoc, which must be installed. Captions are numbered with Word SEQ fields and every cross-reference is a
Word REF field to a bookmark, so both stay live if the document is edited in Word.

This converter handles the LaTeX that main.tex uses and stops on anything else, so a new
construct cannot be dropped silently.
"""
from __future__ import annotations

import copy
import subprocess
import tempfile
import zipfile
import os
import re
import sys

from docx import Document
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_BREAK
from docx.oxml import OxmlElement, parse_xml
from docx.oxml.ns import qn
from docx.shared import Inches, Pt

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
PAPER = os.path.join(ROOT, "paper")
GEN = os.path.join(PAPER, "generated")
TEMPLATE = os.path.join(PAPER, "template", "PJPCR_Manuscript_Template.docx")
OUT = os.path.join(PAPER, "main.docx")

FONT = "Times New Roman"
BODY_PT, TITLE_PT, HEAD_PT, SMALL_PT = 12, 21, 12, 10  # body 12 pt (guidelines); title as template
LINE = 2.0  # double spacing (guidelines)
INDENT_IN = 0.5
TEXT_WIDTH_IN = 6.5


class Unsupported(Exception):
    pass


# ---------------------------------------------------------------- numbers and bibliography
def load_numbers():
    nums = {}
    for line in open(os.path.join(GEN, "numbers.tex")):
        m = re.match(r"\\newcommand\{\\(Num\w+)\}\{(.*)\}\s*$", line)
        if m:
            nums[m.group(1)] = m.group(2)
    return nums


def parse_bib(path):
    src = open(path).read()
    entries = {}
    for m in re.finditer(r"@(\w+)\{([^,]+),(.*?)\n\}", src, re.S):
        typ, key, body = m.group(1).lower(), m.group(2).strip(), m.group(3)
        fields = {}
        for fm in re.finditer(r"(\w[\w-]*)\s*=\s*\{((?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*)\}", body):
            fields[fm.group(1).lower()] = fm.group(2)
        fields["_type"] = typ
        entries[key] = fields
    return entries


TEXACC = [(r"{\l}", "ł"), (r"\l", "ł"), (r"{\'o}", "ó"), (r"\'o", "ó"), (r"{\'e}", "é"), (r"\'e", "é"),
          (r"{\'E}", "É")]


def detex(s):
    for a, b in TEXACC:
        s = s.replace(a, b)
    s = s.replace("--", "–").replace("~", " ")
    return re.sub(r"[{}]", "", s).strip()


def people(field):
    out = []
    for name in re.split(r"\s+and\s+", field):
        name = detex(name)
        last, _, first = name.partition(",")
        out.append((last.strip(), first.strip()))
    return out


def initials(first):
    parts = re.split(r"[\s]+", first.strip())
    res = []
    for p in parts:
        if not p:
            continue
        if "-" in p:
            res.append("-".join(q[0] + "." for q in p.split("-") if q))
        elif p.endswith(".") and len(p) <= 2:
            res.append(p)
        else:
            res.append(p[0] + ".")
    return " ".join(res)


def apa_authors(ps):
    names = [f"{last}, {initials(first)}" for last, first in ps]
    if len(names) == 1:
        return names[0]
    return ", ".join(names[:-1]) + ", & " + names[-1]


def apa_editors(ps):
    names = [f"{initials(first)} {last}" for last, first in ps]
    if len(names) == 1:
        return names[0] + " (Ed.)"
    if len(names) == 2:
        return f"{names[0]} & {names[1]} (Eds.)"
    return ", ".join(names[:-1]) + ", & " + names[-1] + " (Eds.)"


SMALLWORDS = {"a", "an", "the", "and", "or", "of", "in", "on", "for", "to", "with", "via", "from", "is", "at", "by"}


def sentence_case(title):
    """APA sentence case: keep words protected by braces and proper nouns written in caps;
    lower-case the rest except the first word and the first word after a colon."""
    protected = set(re.findall(r"\{([^{}]+)\}", title))
    t = detex(title)
    words = t.split(" ")
    out, cap_next = [], True
    for w in words:
        core = w.strip(":,.")
        if core in protected or (len(core) > 1 and core.isupper()) or any(c.isupper() for c in core[1:]):
            out.append(w)
        elif cap_next:
            out.append(w[:1].upper() + w[1:].lower() if "-" not in w else
                       "-".join([w.split("-")[0][:1].upper() + w.split("-")[0][1:].lower()] +
                                [x.lower() for x in w.split("-")[1:]]))
        else:
            out.append(w.lower())
        cap_next = w.endswith(":")
    return " ".join(out)


MONTHS = ["January", "February", "March", "April", "May", "June", "July", "August", "September",
          "October", "November", "December"]


def apa_reference(e):
    """List of (text, italic) runs for one entry, in the form biblatex-apa prints."""
    typ = e["_type"]
    au = apa_authors(people(e["author"]))
    date = e["date"]
    if len(date) == 10:
        y, mo, d = date.split("-")
        when = f"({y}, {MONTHS[int(mo) - 1]} {int(d)})"
    else:
        when = f"({date})"
    title = sentence_case(e["title"])
    runs = [(f"{au} {when}. ", False)]
    link = f"https://doi.org/{e['doi']}" if "doi" in e else e.get("url", "")
    if typ == "online":
        runs += [(f"{title}. ", False), (f"arXiv: {e['eprint']}. {link}", False)]
    elif typ == "article":
        runs += [(f"{title}. ", False), (detex(e["journal"]), True), (", ", False),
                 (e["volume"], True), (f"({e['number']}), {detex(e['pages'])}. {link}", False)]
    elif typ in ("inproceedings", "incollection"):
        if "pages" not in e:  # proceedings volume without pages (NeurIPS)
            runs += [(f"{title}. ", False), (detex(e["booktitle"]), True), (", ", False),
                     (e["volume"], True), (f". {link}", False)]
        else:
            book = sentence_case(e["booktitle"])
            runs += [(f"{title}. In {apa_editors(people(e['editor']))}, ", False), (book, True),
                     (f" (pp. {detex(e['pages'])}, Vol. {e['volume']}). {detex(e['publisher'])}. {link}", False)]
    elif typ == "report":
        runs += [(sentence_case(e["title"]), True), (f" ({e['type']}). {detex(e['institution'])}. {link}", False)]
    else:
        raise Unsupported(f"bib type {typ}")
    return runs


def cite_name(e):
    ps = people(e["author"])
    year = e["date"][:4]
    if len(ps) == 1:
        return ps[0][0], year
    if len(ps) == 2:
        return f"{ps[0][0]} & {ps[1][0]}", year
    return f"{ps[0][0]} et al.", year


def sort_key(e):
    last = people(e["author"])[0][0]
    return re.sub(r"^(van de|van|de)\s+", "", last).lower()


# ---------------------------------------------------------------- docx helpers
def set_run_font(run, size=BODY_PT, bold=None, italic=None, sup=False, mono=False):
    run.font.name = "Courier New" if mono else FONT
    rpr = run._element.get_or_add_rPr()
    rfonts = rpr.find(qn("w:rFonts"))
    if rfonts is None:
        rfonts = OxmlElement("w:rFonts")
        rpr.insert(0, rfonts)
    for a in ("w:ascii", "w:hAnsi", "w:cs", "w:eastAsia"):
        rfonts.set(qn(a), "Courier New" if mono else FONT)
    run.font.size = Pt(size)
    if bold is not None:
        run.bold = bold
    if italic is not None:
        run.italic = italic
    if sup:
        run.font.superscript = True


def para(doc, align=WD_ALIGN_PARAGRAPH.JUSTIFY, after=0, before=0, keep_next=False, indent=None,
         hanging=None, first=None):
    p = doc.add_paragraph()
    pf = p.paragraph_format
    pf.alignment = align
    pf.line_spacing = LINE
    pf.space_after = Pt(after)
    pf.space_before = Pt(before)
    if keep_next:
        pf.keep_with_next = True
    if indent is not None:
        pf.left_indent = Inches(indent)
    if hanging is not None:
        pf.left_indent = Inches(hanging)
        pf.first_line_indent = Inches(-hanging)
    if first is not None:
        pf.first_line_indent = Inches(first)
    return p


_bm_id = [100]


def bookmark(p, name, inner):
    """Wrap the runs that `inner(p)` appends in a bookmark called `name`."""
    start = OxmlElement("w:bookmarkStart")
    start.set(qn("w:id"), str(_bm_id[0]))
    start.set(qn("w:name"), name)
    p._p.append(start)
    inner(p)
    end = OxmlElement("w:bookmarkEnd")
    end.set(qn("w:id"), str(_bm_id[0]))
    p._p.append(end)
    _bm_id[0] += 1


def field(p, instr, cached, size=BODY_PT, bold=None):
    """A complex field with its current result filled in, so it shows without an update."""
    def r(kind=None, text=None, instr_text=None):
        run = p.add_run()
        set_run_font(run, size=size, bold=bold)
        if kind:
            fc = OxmlElement("w:fldChar")
            fc.set(qn("w:fldCharType"), kind)
            run._r.append(fc)
        if instr_text:
            it = OxmlElement("w:instrText")
            it.set(qn("xml:space"), "preserve")
            it.text = instr_text
            run._r.append(it)
        if text is not None:
            t = OxmlElement("w:t")
            t.set(qn("xml:space"), "preserve")
            t.text = text
            run._r.append(t)
    r("begin")
    r(instr_text=f" {instr} ")
    r("separate")
    r(text=cached)
    r("end")


def cell_borders(cell, top=None, bottom=None):
    tcpr = cell._tc.get_or_add_tcPr()
    b = OxmlElement("w:tcBorders")
    for side, val in (("top", top), ("bottom", bottom)):
        if val:
            e = OxmlElement(f"w:{side}")
            e.set(qn("w:val"), "single")
            e.set(qn("w:sz"), str(val))
            e.set(qn("w:space"), "0")
            e.set(qn("w:color"), "000000")
            b.append(e)
    tcpr.append(b)


# ---------------------------------------------------------------- LaTeX inline -> runs
class Ctx:
    def __init__(self, nums, bib, labels):
        self.nums, self.bib, self.labels = nums, bib, labels
        self.cited = set()


MATH = [(r"\delta", "δ"), (r"\pm", "±"), (r"\times", "×"), (r"\dagger", "†"), (r"\ldots", "…")]


def math_runs(src):
    """$...$ to runs: single letters italic, symbols as Unicode, ^{...} as superscript."""
    out = []
    i = 0
    while i < len(src):
        if src.startswith("^{", i):
            j = src.index("}", i)
            out += [(r[0], r[1], True) for r in math_runs(src[i + 2:j])]
            i = j + 1
            continue
        hit = next(((a, b) for a, b in MATH if src.startswith(a, i)), None)
        if hit:
            out.append((hit[1], False, False))
            i += len(hit[0])
            continue
        if src[i] == "\\":
            raise Unsupported(f"math command in ${src}$")
        c = src[i]
        if c == " ":
            i += 1
            continue
        out.append((f" {c} " if c in "=>" else c, c.isalpha(), False))
        i += 1
    return [(t, it, sup) for t, it, sup in out]


def inline(src, ctx):
    """LaTeX paragraph text -> list of items. An item is a dict: text run or a REF field."""
    items = []

    def text(t, **kw):
        if t:
            items.append(dict(kind="text", text=t, **kw))

    def arg(s, i):
        assert s[i] == "{", s[i:i + 30]
        depth, j = 0, i
        while True:
            if s[j] == "{":
                depth += 1
            elif s[j] == "}":
                depth -= 1
                if depth == 0:
                    return s[i + 1:j], j + 1
            j += 1

    s = src
    s = s.replace("``", "“").replace("''", "”").replace("---", "—").replace("--", "–")
    s = re.sub(r"\s+", " ", s)
    buf, i, style = "", 0, {}
    while i < len(s):
        c = s[i]
        if c == "\\":
            m = re.match(r"\\([A-Za-z]+)\*?", s[i:])
            if not m:  # escaped character or \\ line break
                nxt = s[i + 1]
                if nxt == "\\":
                    text(buf, **style)
                    buf = ""
                    items.append(dict(kind="break"))
                    i += 2
                    continue
                if nxt == ",":
                    i += 2
                    continue
                buf += nxt
                i += 2
                continue
            name = m.group(1)
            i += len(m.group(0))
            if name.startswith("Num"):
                if name not in ctx.nums:
                    raise Unsupported(f"unknown number macro \\{name}")
                buf += ctx.nums[name]
                if s.startswith("{}", i):
                    i += 2
                continue
            if name in ("emph", "textit", "texttt", "textbf"):
                inner, i = arg(s, i)
                text(buf, **style)
                buf = ""
                key = {"emph": "italic", "textit": "italic", "texttt": "mono", "textbf": "bold"}[name]
                for it in inline(inner, ctx):
                    if it["kind"] == "text":
                        it[key] = True
                    items.append(it)
                continue
            if name in ("parencite", "textcite"):
                keys, i = arg(s, i)
                keys = [k.strip() for k in keys.split(",")]
                for k in keys:
                    if k not in ctx.bib:
                        raise Unsupported(f"citation {k} not in references.bib")
                    ctx.cited.add(k)
                if name == "parencite":
                    keys.sort(key=lambda k: sort_key(ctx.bib[k]))
                    buf += "(" + "; ".join(f"{n}, {y}" for n, y in map(lambda k: cite_name(ctx.bib[k]), keys)) + ")"
                else:
                    buf += "; ".join(f"{n} ({y})" for n, y in map(lambda k: cite_name(ctx.bib[k]), keys))
                continue
            if name == "ref":
                lab, i = arg(s, i)
                if lab not in ctx.labels:
                    raise Unsupported(f"\\ref to unknown label {lab}")
                text(buf, **style)
                buf = ""
                items.append(dict(kind="ref", label=lab, text=ctx.labels[lab]["num"]))
                continue
            if name == "ldots":
                buf += "…"
                continue
            if name in ("noindent", "small", "centering"):
                continue
            if name == "label":
                _, i = arg(s, i)
                continue
            raise Unsupported(f"\\{name} in: {s[max(0, i - 40):i + 40]}")
        if c == "$":
            j = s.index("$", i + 1)
            text(buf, **style)
            buf = ""
            if s[i + 1:j].strip() == "^{\\dagger}":  # a footnote mark, not math
                items.append(dict(kind="text", text="†", sup=True))
            else:
                items.append(dict(kind="math", tex=s[i + 1:j]))
            i = j + 1
            continue
        if c == "~":
            buf += "\u00a0"
        elif c in "{}":
            pass
        elif c == "%":
            raise Unsupported("comment inside paragraph")
        else:
            buf += c
        i += 1
    text(buf, **style)
    return items


def emit(p, items, size=BODY_PT, bold=None, italic=None):
    for it in items:
        if it["kind"] == "break":
            p.add_run().add_break()
        elif it["kind"] == "math":
            p._p.append(copy.deepcopy(omml(it["tex"], size)))
        elif it["kind"] == "ref":
            field(p, f"REF {it['label_bm']} \\h" if "label_bm" in it else f"REF {bm_name(it['label'])} \\h",
                  it["text"], size=size, bold=bold)
        else:
            r = p.add_run(it["text"])
            set_run_font(r, size=size, bold=it.get("bold", bold), italic=it.get("italic", italic),
                         sup=it.get("sup", False), mono=it.get("mono", False))


def bm_name(label):
    return "_Ref_" + re.sub(r"[^A-Za-z0-9]", "_", label)


# ---------------------------------------------------------------- math (pandoc -> OMML)
_OMML: dict = {}
M_NS = "http://schemas.openxmlformats.org/officeDocument/2006/math"
W_NS = "http://schemas.openxmlformats.org/wordprocessingml/2006/main"


def math_source(tex, nums):
    tex = re.sub(r"\\label\{[^}]*\}", "", tex)
    return re.sub(r"\\(Num\w+)(\{\})?", lambda m: nums[m.group(1)], tex).strip()


def convert_math(snippets, nums):
    """Convert every math snippet with one pandoc call. Keys are (tex, display)."""
    todo = [k for k in dict.fromkeys(snippets) if k not in _OMML]
    if not todo:
        return
    md = []
    for n, (tex, display) in enumerate(todo):
        src = math_source(tex, nums)
        md.append(f"MATHMARK{n}\n\n" + (f"$${src}$$" if display else f"${src}$") + "\n")
    with tempfile.TemporaryDirectory() as tmp:
        src_md, out = os.path.join(tmp, "m.md"), os.path.join(tmp, "m.docx")
        open(src_md, "w").write("\n".join(md))
        try:
            subprocess.run(["pandoc", "-f", "markdown", src_md, "-o", out], check=True, capture_output=True)
        except FileNotFoundError:
            raise Unsupported("pandoc is needed to convert math to Word equations")
        xml = zipfile.ZipFile(out).read("word/document.xml")
    root = parse_xml(xml)
    current = None
    for p in root.iter(f"{{{W_NS}}}p"):
        txt = "".join(t.text or "" for t in p.iter(f"{{{W_NS}}}t"))
        m = re.fullmatch(r"MATHMARK(\d+)", txt.strip())
        if m:
            current = int(m.group(1))
            continue
        om = next(p.iter(f"{{{M_NS}}}oMath"), None)
        if om is not None and current is not None:
            _OMML[todo[current]] = om
            current = None
    missing = [t for t in todo if t not in _OMML]
    if missing:
        raise Unsupported(f"pandoc did not convert: {missing[0][0][:60]}")


def omml(tex, size=BODY_PT, display=False):
    el = copy.deepcopy(_OMML[(tex, display)])
    # set the font size of every math run
    for r in el.iter(f"{{{M_NS}}}r"):
        rpr = r.find(f"{{{W_NS}}}rPr")
        if rpr is None:
            rpr = OxmlElement("w:rPr")
            t = r.find(f"{{{M_NS}}}t")
            r.insert(list(r).index(t) if t is not None else len(r), rpr)
        for tag in ("w:sz", "w:szCs"):
            old = rpr.find(qn(tag))
            if old is not None:
                rpr.remove(old)
        for tag in ("w:sz", "w:szCs"):
            e = OxmlElement(tag)
            e.set(qn("w:val"), str(int(size * 2)))
            rpr.append(e)
    return el


def collect_math(tex_texts):
    found = []
    for t in tex_texts:
        for m in re.finditer(r"\\begin\{equation\}(.*?)\\end\{equation\}", t, re.S):
            found.append((m.group(1).strip(), True))
        t2 = re.sub(r"\\begin\{equation\}.*?\\end\{equation\}", "", t, flags=re.S)
        for m in re.finditer(r"(?<!\\)\$(.+?)(?<!\\)\$", t2, re.S):
            found.append((m.group(1), False))
    return found


# ---------------------------------------------------------------- tables
def parse_tabular(path):
    rows, rules = [], []
    body = open(path).read()
    body = body[body.index("\\begin{tabular}"):body.index("\\end{tabular}")]
    body = re.sub(r"^\\begin\{tabular\}\{[^}]*\}", "", body)
    pending = None
    for chunk in re.split(r"\\\\", body):
        chunk = chunk.strip()
        for rule in ("toprule", "midrule", "bottomrule"):
            while chunk.startswith("\\" + rule):
                if rule == "bottomrule" and rows:
                    rules[-1] = (rules[-1][0], "bottom")
                else:
                    pending = rule
                chunk = chunk[len(rule) + 1:].strip()
        if not chunk:
            continue
        rows.append([c.strip() for c in chunk.split("&")])
        rules.append((pending, None))
        pending = None
    return rows, rules


def add_table(doc, ctx, path):
    rows, rules = parse_tabular(path)
    ncol = len(rows[0])
    t = doc.add_table(rows=len(rows), cols=ncol)
    t.alignment = WD_TABLE_ALIGNMENT.CENTER
    for r, (cells, (above, below)) in enumerate(zip(rows, rules)):
        if len(cells) != ncol:
            raise Unsupported(f"ragged row in {path}: {cells}")
        for c, raw in enumerate(cells):
            cell = t.cell(r, c)
            p = cell.paragraphs[0]
            p.paragraph_format.line_spacing = 1.0
            p.paragraph_format.space_after = Pt(0)
            p.alignment = WD_ALIGN_PARAGRAPH.LEFT if c < (2 if ncol >= 6 and "Arm" in rows[0] else 1) \
                else WD_ALIGN_PARAGRAPH.RIGHT
            emit(p, inline(raw, ctx), size=SMALL_PT, bold=True if r == 0 else None)
            top = 12 if above == "toprule" else (6 if above == "midrule" else None)
            bottom = 12 if below == "bottom" else (6 if r == 0 else None)
            cell_borders(cell, top=top, bottom=bottom)
    # column widths from content length; rows kept together like the LaTeX [H] float
    plain = [[re.sub(r"\\[a-z]+|[${}^]", "", x) for x in row] for row in rows]
    need = [max([min(len(plain[0][c]), 14), 8] + [len(row[c]) for row in plain[1:]]) + 2 for c in range(ncol)]
    total = sum(need)
    t.autofit = False
    for c in range(ncol):
        w = Inches(TEXT_WIDTH_IN * need[c] / total)
        t.columns[c].width = w
        for r in range(len(rows)):
            t.cell(r, c).width = w
    for r, row in enumerate(t.rows):
        trpr = row._tr.get_or_add_trPr()
        cs = OxmlElement("w:cantSplit")
        trpr.append(cs)
        if r < len(rows) - 1:
            for cell in row.cells:
                for q in cell.paragraphs:
                    q.paragraph_format.keep_with_next = True
    return t


# ---------------------------------------------------------------- document structure
def strip_comments(tex):
    return "\n".join(re.sub(r"(?<!\\)%.*$", "", line) for line in tex.splitlines())


def number_labels(body):
    """Section, table and figure numbers in document order, as LaTeX assigns them."""
    labels, sec, sub = {}, 0, 0
    tab = fig = 0
    last = None
    eq = prop = 0
    for m in re.finditer(r"\\(section|subsection)(\*?)\{|\\begin\{(table|figure|equation|proposition)\}|\\label\{([^}]+)\}", body):
        if m.group(1) and not m.group(2):
            if m.group(1) == "section":
                sec, sub = sec + 1, 0
                last = ("sec", f"{sec}")
            else:
                sub += 1
                last = ("sec", f"{sec}.{sub}")
        elif m.group(1):
            last = None
        elif m.group(3) == "table":
            tab += 1
            last = ("tab", str(tab))
        elif m.group(3) == "figure":
            fig += 1
            last = ("fig", str(fig))
        elif m.group(3) == "equation":
            eq += 1
            last = ("eq", str(eq))
        elif m.group(3) == "proposition":
            prop += 1
            last = ("prop", str(prop))
        elif m.group(4):
            if last is None:
                raise Unsupported(f"label {m.group(4)} has nothing to number")
            labels[m.group(4)] = {"kind": last[0], "num": last[1]}
    return labels


def build():
    nums = load_numbers()
    bib = parse_bib(os.path.join(PAPER, "references.bib"))
    tex = strip_comments(open(os.path.join(PAPER, "main.tex")).read())
    body = tex[tex.index("\\begin{document}") + len("\\begin{document}"):tex.index("\\end{document}")]
    labels = number_labels(body)
    ctx = Ctx(nums, bib, labels)

    tab_texts = [open(os.path.join(GEN, f)).read() for f in sorted(os.listdir(GEN)) if f.startswith("tab_")]
    convert_math(collect_math([body] + tab_texts), nums)

    doc = Document(TEMPLATE)
    page_number_footer(doc)
    # keep the template's section properties (page, margins, header, footer, page numbers)
    b = doc.element.body
    sect = copy.deepcopy(next(p for p in b.iter(qn("w:sectPr"))))
    for child in list(b):
        b.remove(child)
    b.append(sect)

    # title block, in the template's layout
    tp = body[body.index("\\begin{titlepage}"):body.index("\\end{titlepage}")]
    title = re.search(r"\\bfseries (.*?)\\par", tp, re.S).group(1)
    p = para(doc, align=WD_ALIGN_PARAGRAPH.LEFT, after=TITLE_PT)
    emit(p, inline(re.sub(r"\s*\\\\\s*", " ", title), ctx), size=TITLE_PT)
    lines = re.findall(r"^(.*?)\\par", tp.split("\\vspace{2em}", 1)[1], re.M)
    for k, line in enumerate(l.strip() for l in lines if l.strip() and "\\vspace" not in l):
        p = para(doc, align=WD_ALIGN_PARAGRAPH.LEFT, after=0 if k < len(lines) - 1 else HEAD_PT)
        emit(p, inline(line, ctx), size=HEAD_PT)
    body = body[body.index("\\end{titlepage}") + len("\\end{titlepage}"):]

    blocks = re.split(r"\n\s*\n", body)
    i = 0
    while i < len(blocks):
        blk = blocks[i].strip()
        i += 1
        if not blk:
            continue
        # text followed by an environment in one block: handle the text first
        m = re.search(r"\\begin\{(table|figure|enumerate|itemize|equation|proposition)\}", blk)
        if m and m.start() > 0:
            blocks.insert(i, blk[m.start():])
            blk = blk[:m.start()].strip()
        # environments may span blank lines: join until closed
        for env in ("table", "figure", "enumerate", "itemize", "equation", "proposition"):
            if blk.startswith(f"\\begin{{{env}}}"):
                while f"\\end{{{env}}}" not in blk:
                    blk += "\n\n" + blocks[i]
                    i += 1
                tail = blk[blk.index(f"\\end{{{env}}}") + len(f"\\end{{{env}}}"):].strip()
                if tail:
                    blocks.insert(i, tail)
                    blk = blk[:len(blk) - len(blk[blk.index(f"\\end{{{env}}}") + len(f"\\end{{{env}}}"):])]
        handle_block(doc, ctx, blk)

    return doc, ctx


def page_number_footer(doc):
    """Replace the template's footer (issue date, volume, journal name) with the page number."""
    sec = doc.sections[0]
    for footer in (sec.footer, sec.first_page_footer, sec.even_page_footer):
        if footer.is_linked_to_previous and footer is not sec.footer:
            continue
        el = footer._element
        for child in list(el):
            el.remove(child)
        p = footer.add_paragraph()
        p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        field(p, "PAGE", "1", size=BODY_PT)


def heading(doc, ctx, kind, title, star, label=None):
    num = "" if star else labels_num(ctx, kind, title)
    text = (num + " " if num else "") + (title.upper() if kind == "section" else title)
    before = HEAD_PT if kind == "section" else BODY_PT / 2
    p = para(doc, align=WD_ALIGN_PARAGRAPH.LEFT, after=BODY_PT if kind == "section" else 2, before=before,
             keep_next=True)
    items = inline(text, ctx)
    if label:
        bookmark(p, bm_name(label), lambda q: emit(q, inline(num, ctx), size=HEAD_PT, bold=True))
        emit(p, inline(" " + (title.upper() if kind == "section" else title), ctx), size=HEAD_PT, bold=True)
    else:
        emit(p, items, size=HEAD_PT, bold=True)


_counter = {"sec": 0, "sub": 0}


def labels_num(ctx, kind, title):
    if kind == "section":
        _counter["sec"] += 1
        _counter["sub"] = 0
        return str(_counter["sec"])
    _counter["sub"] += 1
    return f"{_counter['sec']}.{_counter['sub']}"


def caption(doc, ctx, kind, cap, label, before):
    word = "Table" if kind == "table" else "Figure"
    p = para(doc, align=WD_ALIGN_PARAGRAPH.JUSTIFY, after=6 if kind == "table" else BODY_PT,
             before=before, keep_next=(kind == "table"))
    p.paragraph_format.line_spacing = 1.0
    lead = p.add_run(word + " ")
    set_run_font(lead, size=SMALL_PT, bold=True)
    bookmark(p, bm_name(label), lambda q: field(q, f"SEQ {word} \\* ARABIC", ctx.labels[label]["num"],
                                                size=SMALL_PT, bold=True))
    colon = p.add_run(": ")
    set_run_font(colon, size=SMALL_PT, bold=True)
    emit(p, inline(cap, ctx), size=SMALL_PT)


def get_arg(s, start):
    depth = 0
    for j in range(start, len(s)):
        if s[j] == "{":
            depth += 1
        elif s[j] == "}":
            depth -= 1
            if depth == 0:
                return s[start + 1:j], j + 1
    raise Unsupported("unbalanced braces")


def handle_block(doc, ctx, blk):
    if blk.startswith("\\begin{equation}"):
        tex = blk[len("\\begin{equation}"):blk.index("\\end{equation}")].strip()
        label = re.search(r"\\label\{([^}]+)\}", tex).group(1)
        p = para(doc, align=WD_ALIGN_PARAGRAPH.LEFT, before=4, after=4)
        p.paragraph_format.tab_stops.add_tab_stop(Inches(TEXT_WIDTH_IN / 2), 1)  # center
        p.paragraph_format.tab_stops.add_tab_stop(Inches(TEXT_WIDTH_IN), 2)  # right
        p.add_run("\t")
        p._p.append(omml(tex, display=True))
        r = p.add_run("\t(")
        set_run_font(r)
        bookmark(p, bm_name(label), lambda q: field(q, "SEQ Equation \\* ARABIC", ctx.labels[label]["num"]))
        r = p.add_run(")")
        set_run_font(r)
        return
    if blk.startswith("\\begin{proposition}"):
        inner = blk[len("\\begin{proposition}"):blk.index("\\end{proposition}")].strip()
        label = re.search(r"\\label\{([^}]+)\}", inner).group(1)
        inner = re.sub(r"\\label\{[^}]+\}", "", inner).strip()
        p = para(doc, before=6, after=6)
        r = p.add_run("Proposition ")
        set_run_font(r, bold=True)
        bookmark(p, bm_name(label), lambda q: field(q, "SEQ Proposition \\* ARABIC", ctx.labels[label]["num"],
                                                    bold=True))
        r = p.add_run(". ")
        set_run_font(r, bold=True)
        emit(p, inline(inner, ctx), italic=True)
        return
    if blk.startswith("\\begin{table}") or blk.startswith("\\begin{figure}"):
        kind = "table" if blk.startswith("\\begin{table}") else "figure"
        cap, _ = get_arg(blk, blk.index("\\caption") + len("\\caption"))
        label = re.search(r"\\label\{([^}]+)\}", blk).group(1)
        if kind == "table":
            src = re.search(r"\\input\{([^}]+)\}", blk).group(1)
            caption(doc, ctx, kind, cap, label, before=6)
            add_table(doc, ctx, os.path.join(PAPER, src))
            para(doc, after=0).paragraph_format.space_after = Pt(6)
        else:
            m = re.search(r"\\includegraphics\[width=([0-9.]*)\\linewidth\]\{([^}]+)\}", blk)
            frac = float(m.group(1) or 1)
            png = os.path.join(GEN, os.path.splitext(m.group(2))[0] + ".png")
            p = para(doc, align=WD_ALIGN_PARAGRAPH.CENTER, after=4, before=6, keep_next=True)
            p.paragraph_format.line_spacing = 1.0
            p.add_run().add_picture(png, width=Inches(TEXT_WIDTH_IN * frac))
            caption(doc, ctx, kind, cap, label, before=0)
        return
    for env, numbered in (("enumerate", True), ("itemize", False)):
        if blk.startswith(f"\\begin{{{env}}}"):
            inner = blk[len(f"\\begin{{{env}}}"):blk.rindex(f"\\end{{{env}}}")]
            items = [x for x in re.split(r"\\item\b", inner) if x.strip()]
            for k, it in enumerate(items, 1):
                it = it.strip()
                label = None
                if it.startswith("["):  # \item[(A1)]: an explicit label
                    label, it = it[1:it.index("]")], it[it.index("]") + 1:].strip()
                p = para(doc, hanging=0.45)
                lead = p.add_run((label if label else (f"{k}." if numbered else "•")) + "\t")
                set_run_font(lead)
                emit(p, inline(it, ctx))
            return
    m = re.match(r"\\(section|subsection)(\*?)\{(.*?)\}(\\label\{([^}]+)\})?\s*(.*)$", blk, re.S)
    if m:
        heading(doc, ctx, m.group(1), m.group(3), bool(m.group(2)), m.group(5))
        rest = m.group(6).strip()
        if rest:
            handle_block(doc, ctx, rest)
        return
    if blk.startswith("\\printbibliography"):
        heading(doc, ctx, "section", "References", True)
        keys = sorted(ctx.cited, key=lambda k: sort_key(ctx.bib[k]))
        for k in keys:
            p = para(doc, align=WD_ALIGN_PARAGRAPH.LEFT, after=4, hanging=0.5)
            for text, it in apa_reference(ctx.bib[k]):
                r = p.add_run(text)
                set_run_font(r, italic=it or None)
        return
    m = re.match(r"\\paragraph\{(.*?)\}\s*(.*)$", blk, re.S)
    p = para(doc, first=0 if (blk.startswith("\\noindent") or m) else INDENT_IN)
    if m:
        emit(p, inline(m.group(1), ctx), bold=True)
        r = p.add_run(" ")
        set_run_font(r)
        blk = m.group(2)
    emit(p, inline(blk, ctx))


def main():
    doc, ctx = build()
    unused = set(ctx.bib) - ctx.cited
    if unused:
        print("note: in references.bib but not cited:", ", ".join(sorted(unused)))
    doc.core_properties.title = "Manuscript"
    doc.core_properties.author = ""
    doc.save(OUT)
    print("wrote", os.path.relpath(OUT, ROOT))


if __name__ == "__main__":
    try:
        main()
    except Unsupported as e:
        sys.exit(f"make_docx: unsupported LaTeX, nothing written: {e}")
