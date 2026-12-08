#!/usr/bin/env python3
"""Falsifier N1: add the N1 control as a policy to the independent enumerator bf_enum.cpp.

usage: python3 -B -I build_bf_ctrl.py IN_bf_enum.cpp OUT_bf_ctrl.cpp

The control is re-implemented here from the text of cycle_n1/PROTOCOL.md (and Amendment 3
for the tie-break variant), on bf_enum's own machinery: explicit posteriors, explicit
world sums for every risk, no net-count tables, no memo inside a plan. Nothing is copied
from n1_capped.cpp. The work accounting is NOT re-implemented: the deepest depth that
fits at each tick is an input (dfit=...), so this checks the evaluated cost of the
depth-limited policy, not its metering.

New keys: policy=ctrl | ctrltie, dfit=d0,d1,...  (one depth per tick). Horizon limit raised to 16.
"""
import sys

src = open(sys.argv[1]).read()
n_edits = 0


def rep(old, new):
    global src, n_edits
    assert src.count(old) == 1, (src.count(old), old[:70])
    src = src.replace(old, new)
    n_edits += 1


CONTROL = r'''
// ---- N1 control, from the protocol text: depth-limited plan, first two purchases in the
// current tick, the next two in the following tick, no passive arrivals inside the plan.
static int DFIT[16]; static bool CTRL_TIE = false;
struct PV { double v, now; int q; };
static double riskFut(int t, const St& s) { double r = 0; for (int d = t + 1; d < R; d++) r += riskAt(d, s); return r; }
static PV planNode(int t, int j, int D, const St& s);
static PV planChild(int t, int j, int D, const St& x) { // state reached by purchase number j+1 (j is 0 or 1)
  if (j + 1 < 2) return planNode(t, j + 1, D, x);
  PV r; r.q = -1; r.now = riskAt(t, x);
  r.v = (D <= 2) ? r.now + riskFut(t, x) : r.now + planNode(t, 2, D, x).v;
  return r;
}
static PV planNode(int t, int j, int D, const St& s) {
  PV out; out.q = -1;
  if (j >= 2) { // slots of the following tick; the current decision is already taken
    out.now = 0; out.v = riskFut(t, s);
    if (j < D) for (int q : tracked) { Out a, c; paidOutcomes(s, q, a, c);
      double v = PRICE + ERASE * planNode(t, j + 1, D, s).v + a.p * planNode(t, j + 1, D, a.s).v + c.p * planNode(t, j + 1, D, c.s).v;
      if (v < out.v - 1e-12) { out.v = v; out.q = q; } }
    return out;
  }
  out.now = riskAt(t, s); out.v = out.now + riskFut(t, s);
  if (j < D) {
    double bv = 1e300, bn = 1e300; int bq = -1;
    for (int q : tracked) { Out a, c; paidOutcomes(s, q, a, c);
      PV e0 = planChild(t, j, D, s), ea = planChild(t, j, D, a.s), ec = planChild(t, j, D, c.s);
      double v = PRICE + ERASE * e0.v + a.p * ea.v + c.p * ec.v, nq = ERASE * e0.now + a.p * ea.now + c.p * ec.now;
      if (!CTRL_TIE) { if (v < out.v - 1e-12) { out.v = v; out.q = q; } }
      else if (v < bv - 1e-12 || (v <= bv + 1e-12 && nq < bn - 1e-12)) { bv = v; bn = nq; bq = q; }
    }
    if (CTRL_TIE && bq >= 0 && bv < out.v - 1e-12) { out.v = bv; out.q = bq; out.now = bn; }
  }
  return out;
}
static int ctrlDecide(int t, int kleft, int b, const St& s) {
  int j = PERTICK - kleft, n0 = b + j;                 // attempts held when the tick's plan was made
  int D = min(min(n0, (t == R - 1) ? 2 : 4), DFIT[t]);
  if (j >= D) return -1;
  return planNode(t, j, D, s).q;
}
static bool isCtrl() { return POLICY == "ctrl" || POLICY == "ctrltie"; }
'''

rep("static int decide(int t, int kleft, int b, const St& s) {", CONTROL + "static int decide(int t, int kleft, int b, const St& s) {")
rep("int kk = (POLICY == \"myopic\") ? ((kleft >= 2 && b >= 2) ? 2 : 1) : 0;",
    "int kk = (POLICY == \"myopic\") ? ((kleft >= 2 && b >= 2) ? 2 : 1) : (isCtrl() ? kleft : 0);")
rep("int j = (POLICY == \"myopic\") ? ruleMyopic(t, kleft, b, s) : ruleSet(t, b, s);",
    "int j = isCtrl() ? ctrlDecide(t, kleft, b, s) : (POLICY == \"myopic\") ? ruleMyopic(t, kleft, b, s) : ruleSet(t, b, s);")
rep("else if (k == \"budget\") BUDGET = atoi(v.c_str());",
    "else if (k == \"dfit\") { int n = 0; size_t p = 0; while (p < v.size() && n < 16) { size_t c = v.find(',', p); if (c == string::npos) c = v.size(); DFIT[n++] = atoi(v.substr(p, c - p).c_str()); p = c + 1; } }\n"
    "    else if (k == \"budget\") BUDGET = atoi(v.c_str());")
rep("if (R < 1 || R > TT || TT > 8 ||", "if (R < 1 || R > TT || TT > 16 ||")
rep("if (!(POLICY == \"opt\" || POLICY == \"never\" || POLICY == \"myopic\" || POLICY == \"set\")) die(\"policy\");",
    "if (!(POLICY == \"opt\" || POLICY == \"never\" || POLICY == \"myopic\" || POLICY == \"set\" || isCtrl())) die(\"policy\");\n"
    "  CTRL_TIE = POLICY == \"ctrltie\";")
src = "// DERIVED by falsifier_n1/build_bf_ctrl.py from falsifier_m1/bf_enum.cpp (policy ctrl added).\n" + src
open(sys.argv[2], "x").write(src)
print("edits applied:", n_edits)
