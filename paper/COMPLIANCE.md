# PJPCR submission checklist

Check each box yourself before submitting. Source for format rules:
https://princeton-jpcr.org/submission-guidelines (re-read it; rules change).

## Authorship and AI policy
- [ ] The research was conducted primarily by you, and you can explain and defend every part
      of it (the bound, the union split, the memory accounting, the preregistration).
- [ ] The submitted text is your own writing. `main.tex` in this folder is an AI-generated draft;
      PJPCR prohibits submitting a manuscript that consists substantially of AI-generated text.
      Paraphrasing it sentence by sentence does not make it yours. Write from `FACTS.md` and the
      result files with the draft closed.
- [ ] "Declaration on the Use of AI-Assisted Technologies" filled in honestly: coding agents that
      built and ran the harness, any writing or editing help, what you verified yourself.
- [ ] "Use of AI tools in the research" subsection in Methods written by you (AI as a research
      method/aid must be described there).
- [ ] No AI tool listed as an author.
- [ ] Every citation checked by you against its source (see the comment above each entry in
      `references.bib`; two entries note details still to confirm).

## Format
- [ ] Submit the .docx built on the journal's template (`main.docx`). The guidelines page
      (checked 2026-12-10) asks for Times New Roman or Arial, 12 pt, double spaced, but the
      template itself says line spacing 1.15. On 2026-12-10 Anthony chose to follow the template
      exactly: `main.docx` uses Times New Roman 11 pt body, 1.15 spacing, justified text and the
      template's own footer (July 2026, Vol 3. No 1., journal name, web address, page number).
      Ask the editors which rule wins if in doubt.
- [ ] Page numbers on every page (the template's footer has them).
- [ ] Title page: title, author, school, city, state, country, corresponding email.
- [ ] Abstract 150-300 words (count it in the PDF).
- [ ] Body 2,000-8,000 words excluding references (count it; tables and captions are usually
      excluded too, so check the journal's rule).
- [ ] Sections: Introduction, Methods, Results, Discussion, Conclusion, References.
- [ ] APA 7 citations and reference list, consistent throughout (biblatex-apa).

## Figures, tables and numbers
- [ ] Every table and figure is numbered, captioned and referred to in the text.
- [ ] Every number comes from `generated/numbers.tex`, regenerated after the last change to any
      result file (`python paper/scripts/make_figures.py`).
- [ ] Every limitation L0-L12 in `FACTS.md` appears in the paper.
- [ ] Data and code availability: the repository is public or archived, and the link works.
- [ ] Dev-only results (rounds 2 and 3) are labelled as such.
- [ ] Data and code availability statement with repository link and commits `8a41e3a`, `be03496`.

## Before you press submit
- [ ] A teacher or mentor has read it.
- [ ] The repository the paper cites is public, or the statement says how to get access.
