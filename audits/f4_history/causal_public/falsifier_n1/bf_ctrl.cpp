// DERIVED by falsifier_n1/build_bf_ctrl.py from falsifier_m1/bf_enum.cpp (policy ctrl added).
// Falsifier M1/N0: independent brute-force expectimax and rule evaluator.
//
// Written from the semantics of generate() and run() in planner_scaled.hpp and,
// for the acquisition rules, from the text of cycle_n0/PROTOCOL.md. No code is
// taken from m1_bound.cpp or n0_map.cpp, and the structure is different on
// purpose: a top-down recursion over explicit observation histories instead of a
// backward sweep over an indexed lattice.
//
//  * A state is identified by the multiset of world-informative observations it
//    contains (how many "+" and how many "-" passive views and paid outcomes per
//    bit). Nothing about net counts is assumed unless cancel=1 is given.
//  * The posterior is carried explicitly (one 4-vector per two-bit block) and every
//    decision loss is an explicit sum over worlds (all 256 with bits=all).
//  * Packet contents are enumerated coin flip by coin flip (root error, two child
//    errors, copy entry, contradiction entry) and parsed by a reimplementation of
//    the validity rule; the usable probability and the likelihoods are outputs of
//    that enumeration, not constants.
//  * Arrival hazards are computed by Bayes from the timing prior
//    {not generated, delay 0, delay 1, delay 2}, not typed in.
//  * bits=all lets the policy check any of the eight bits and tracks passive views
//    of all eight; bits=relevant restricts both to blocks touched by a target.
//
// usage: bf_enum key=value ...   (see parse() for keys)
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
using namespace std;

struct Target { int mask = 0; bool conj = false; };
static int sgn_of(int w, int q) { return ((w >> q) & 1) ? 1 : -1; }
static int truth(const Target& f, int w) {
  if (f.conj) return ((w & f.mask) == f.mask) ? 1 : -1;
  int v = 1;
  for (int j = 0; j < 8; j++) if (f.mask & (1 << j)) v *= sgn_of(w, j);
  return v;
}
static void die(const char* m) { fprintf(stderr, "FAILED: %s\n", m); exit(3); }

// ---------------------------------------------------------------- configuration
static int TT = 8, R = 8, BUDGET = 4, PERTICK = 2;
static Target fs[16];
static double PRIOR[4] = {.56, .04, .04, .36};
static double PRICE = 2, REL = .85, ERASE = .15, TAU = 0;
static bool PASSIVE = true, ALLBITS = true, RAW = false, CANCEL = false;
static double P_GEN = .75, P_DELAY = .30, ROOT_ERR = .25, CHILD_ERR = .15, P_COPY = .25, P_CONTRA = .12;
static string POLICY = "opt";
static const double EPS = 1e-9;

// derived
static double LA = 0, LB = 0;       // P(informative view agreeing / disagreeing with the bit)
static double HAZ[3];               // P(arrive now | not seen before), by age 0,1,2
static vector<int> tracked;         // bits the policy may check / passive bits tracked
static vector<int> sumBlocks;       // blocks in the explicit world sum
static int nJoint = 0;
static vector<vector<signed char>> tt; // truth table per tick over the joint index

struct St { uint64_t pk = 0, qk = 0; double w[4][4]; };
static inline int getp(const St& s, int i) { return (int)((s.pk >> (4 * i)) & 15); }
static inline int getq(const St& s, int i) { return (int)((s.qk >> (3 * i)) & 7); }
static inline void addp(St& s, int i) {
  if (CANCEL && getp(s, i ^ 1) > 0) { s.pk -= (1ULL << (4 * (i ^ 1))); return; }
  if (getp(s, i) >= 15) die("passive counter overflow");
  s.pk += (1ULL << (4 * i));
}
static inline void addq(St& s, int i) {
  if (CANCEL && getq(s, i ^ 1) > 0) { s.qk -= (1ULL << (3 * (i ^ 1))); return; }
  if (getq(s, i) >= 7) die("paid counter overflow");
  s.qk += (1ULL << (3 * i));
}
// multiply the block of `bit` by the likelihood of an observation; returns its probability
static inline double applyLik(St& s, int bit, double lset, double lclr) {
  double* w = s.w[bit >> 1]; int loc = bit & 1; double tot = 0;
  for (int k = 0; k < 4; k++) { w[k] *= ((k >> loc) & 1) ? lset : lclr; tot += w[k]; }
  double inv = 1 / tot; for (int k = 0; k < 4; k++) w[k] *= inv;
  return tot;
}
static inline double riskAt(int t, const St& s) {
  double pp = 0, pm = 0; const int nsb = (int)sumBlocks.size();
  for (int x = 0; x < nJoint; x++) {
    double m = 1; for (int i = 0; i < nsb; i++) m *= s.w[sumBlocks[i]][(x >> (2 * i)) & 3];
    if (tt[t][x] > 0) pp += m; else pm += m;
  }
  return 10 * min(pp, pm) / (pp + pm);
}
static inline double riskSum(int t, const St& s) { double r = 0; for (int d = t; d < R; d++) r += riskAt(d, s); return r; }

// ---------------------------------------------------------------- memo
struct Slot { uint64_t a, b; double v; };
struct Memo {
  vector<Slot> t; size_t n = 0, mask = 0;
  void init(size_t cap) { t.assign(cap, Slot{~0ULL, ~0ULL, 0}); mask = cap - 1; n = 0; }
  static inline uint64_t mix(uint64_t x) { x += 0x9e3779b97f4a7c15ULL; x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL; x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL; return x ^ (x >> 31); }
  inline size_t h(uint64_t a, uint64_t b) const { return (size_t)(mix(a) ^ mix(b * 0x9ddfea08eb382d69ULL + 1)) & mask; }
  bool find(uint64_t a, uint64_t b, double& v) const {
    size_t i = h(a, b);
    for (;;) { const Slot& s = t[i]; if (s.a == a && s.b == b) { v = s.v; return true; } if (s.a == ~0ULL && s.b == ~0ULL) return false; i = (i + 1) & mask; }
  }
  void put(uint64_t a, uint64_t b, double v) {
    if ((n + 1) * 10 > t.size() * 6) grow();
    size_t i = h(a, b);
    for (;;) { Slot& s = t[i]; if (s.a == ~0ULL && s.b == ~0ULL) { s = Slot{a, b, v}; n++; return; } if (s.a == a && s.b == b) { s.v = v; return; } i = (i + 1) & mask; }
  }
  void grow() { vector<Slot> old; old.swap(t); init(old.size() * 2); for (auto& s : old) if (!(s.a == ~0ULL && s.b == ~0ULL)) put(s.a, s.b, s.v); }
};
static Memo memo;
static uint64_t cnt_level[8];
// level: 0 pre-arrival, 1 buy (one attempt left this tick), 2 buy (two left), 3 act, 4/5 rule decision
static inline uint64_t metaKey(const St& s, int level, int t, int flags, int b, int kleft) {
  uint64_t m = (uint64_t)level | ((uint64_t)t << 3) | ((uint64_t)flags << 7) | ((uint64_t)b << 9) | ((uint64_t)kleft << 13);
  return s.qk | (m << 48);
}

static double Vpre(int t, int flags, int b, const St& s);
static double Vbuy(int t, int kleft, int fnext, int b, const St& s);

static double Vact(int t, int fnext, int b, const St& s) {
  uint64_t kb = metaKey(s, 3, t, fnext, b, 0); double v;
  if (memo.find(s.pk, kb, v)) return v;
  v = riskAt(t, s) + Vpre(t + 1, fnext, b, s);
  memo.put(s.pk, kb, v); cnt_level[3]++;
  return v;
}

// ---- acquisition rules (from the N0 protocol text) ----
struct Out { St s; double p; };
static inline void paidOutcomes(const St& s, int j, Out& plus, Out& minus) {
  plus.s = s; plus.p = (1 - ERASE) * applyLik(plus.s, j, REL, 1 - REL); addq(plus.s, 2 * j);
  minus.s = s; minus.p = (1 - ERASE) * applyLik(minus.s, j, 1 - REL, REL); addq(minus.s, 2 * j + 1);
}
// net value of one check of bit j: reduction of the summed remaining Bayes risk minus the price
static double net1(int t, const St& s, int j, double r0) {
  Out a, c; paidOutcomes(s, j, a, c);
  return r0 - (ERASE * r0 + a.p * riskSum(t, a.s) + c.p * riskSum(t, c.s)) - PRICE;
}
static int arg1(int t, const St& s, double& best) {
  double r0 = riskSum(t, s), lb = TAU; int bq = -1;
  for (int j : tracked) { double net = net1(t, s, j, r0); if (net > lb + EPS) { lb = net; bq = j; } }
  best = bq >= 0 ? lb : 0; return bq;
}
static int ruleMyopic(int t, int kleft, int b, const St& s) {
  double tmp;
  if (!(kleft >= 2 && b >= 2)) return arg1(t, s, tmp);
  double r0 = riskSum(t, s), lb = TAU; int bq = -1; double same; arg1(t, s, same);
  for (int j : tracked) {
    Out a, c; paidOutcomes(s, j, a, c);
    double net = r0 - (ERASE * r0 + a.p * riskSum(t, a.s) + c.p * riskSum(t, c.s)) - PRICE;
    double va, vc; arg1(t, a.s, va); arg1(t, c.s, vc);
    double low = net + ERASE * same + a.p * va + c.p * vc;
    if (low > lb + EPS) { lb = low; bq = j; }
  }
  return bq;
}
// expected summed remaining risk after buying the whole multiset now (erasures included)
static double setF(int t, const St& s, array<int, 8>& c) {
  int j = -1; for (int i : tracked) if (c[i] > 0) { j = i; break; }
  if (j < 0) return riskSum(t, s);
  c[j]--; Out a, d; paidOutcomes(s, j, a, d);
  double v = ERASE * setF(t, s, c) + a.p * setF(t, a.s, c) + d.p * setF(t, d.s, c);
  c[j]++; return v;
}
static vector<array<int, 8>> setList; // multisets ordered by size, then lexicographic in tracked order
static void buildSets() {
  setList.clear(); const int n = (int)tracked.size(); vector<int> cur(n, 0);
  vector<pair<int, array<int, 8>>> all;
  // odometer with the first tracked bit as the most significant digit
  for (;;) {
    int tot = 0; for (int x : cur) tot += x;
    if (tot > 0 && tot <= BUDGET) { array<int, 8> a{}; for (int i = 0; i < n; i++) a[tracked[i]] = cur[i]; all.push_back({tot, a}); }
    int i = n - 1; while (i >= 0) { if (cur[i] < BUDGET) { cur[i]++; break; } cur[i] = 0; i--; }
    if (i < 0) break;
  }
  stable_sort(all.begin(), all.end(), [](const auto& x, const auto& y) { return x.first < y.first; });
  for (auto& p : all) setList.push_back(p.second);
}
static int ruleSet(int t, int b, const St& s) {
  double r0 = riskSum(t, s), lb = 0; int bq = -1;
  for (auto c : setList) {
    int sz = 0; for (int i : tracked) sz += c[i];
    if (sz > b) break;
    double v = r0 - setF(t, s, c) - PRICE * sz;
    if (v > lb + EPS) { lb = v; for (int i : tracked) if (c[i] > 0) { bq = i; break; } }
  }
  return bq;
}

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
static int decide(int t, int kleft, int b, const St& s) {
  if (POLICY == "never") return -1;
  int kk = (POLICY == "myopic") ? ((kleft >= 2 && b >= 2) ? 2 : 1) : (isCtrl() ? kleft : 0);
  int bb = (POLICY == "myopic") ? 0 : b;
  uint64_t kb = metaKey(s, 4, t, 0, bb, kk); double v;
  if (memo.find(s.pk, kb, v)) return (int)v;
  int j = isCtrl() ? ctrlDecide(t, kleft, b, s) : (POLICY == "myopic") ? ruleMyopic(t, kleft, b, s) : ruleSet(t, b, s);
  memo.put(s.pk, kb, (double)j); cnt_level[4]++;
  return j;
}

static double Vbuy(int t, int kleft, int fnext, int b, const St& s) {
  if (t == R - 1) fnext = 0; // pending status is irrelevant after the last played tick
  if (kleft == 0 || b == 0) return Vact(t, fnext, b, s);
  uint64_t kb = metaKey(s, kleft, t, fnext, b, 0); double v;
  if (memo.find(s.pk, kb, v)) return v;
  auto buy = [&](int j) {
    Out a, c; paidOutcomes(s, j, a, c);
    return PRICE + ERASE * Vbuy(t, kleft - 1, fnext, b - 1, s) + a.p * Vbuy(t, kleft - 1, fnext, b - 1, a.s) + c.p * Vbuy(t, kleft - 1, fnext, b - 1, c.s);
  };
  if (POLICY == "opt") {
    v = Vact(t, fnext, b, s);
    for (int j : tracked) { double x = buy(j); if (x < v) v = x; }
  } else {
    int j = decide(t, kleft, b, s);
    v = j < 0 ? Vact(t, fnext, b, s) : buy(j);
  }
  memo.put(s.pk, kb, v); cnt_level[kleft]++;
  return v;
}

// arrivals at tick t, oldest pending group first. flags: bit1 = group t-1 seen, bit0 = group t-2 seen.
static double arr(int t, int k, int flags, int seenBits, int b, const St& s) {
  if (k < 0) return Vbuy(t, PERTICK, seenBits, b, s);
  bool pending = k == 2 ? (t - 2 >= 0 && !(flags & 1)) : k == 1 ? (t - 1 >= 0 && !(flags & 2)) : true;
  int sb = seenBits;
  if (k == 1 && ((flags & 2) || t - 1 < 0)) sb |= 1;
  if (!pending) return arr(t, k - 1, flags, sb, b, s);
  const double h = HAZ[k];
  double val = (1 - h) * arr(t, k - 1, flags, sb, b, s);
  int sbA = sb | (k == 1 ? 1 : k == 0 ? 2 : 0);
  double pinfo = 0;
  for (int j : tracked) for (int sg = 0; sg < 2; sg++) {
    St c = s; double pr = applyLik(c, j, sg == 0 ? LA : LB, sg == 0 ? LB : LA); addp(c, 2 * j + sg);
    val += h * (pr / 8) * arr(t, k - 1, flags, sbA, b, c); pinfo += pr / 8;
  }
  val += h * (1 - pinfo) * arr(t, k - 1, flags, sbA, b, s);
  return val;
}
static double Vpre(int t, int flags, int b, const St& s) {
  if (t >= R) return 0;
  uint64_t kb = metaKey(s, 0, t, flags, b, 0); double v;
  if (memo.find(s.pk, kb, v)) return v;
  v = PASSIVE ? arr(t, 2, flags, 0, b, s) : Vbuy(t, PERTICK, 3, b, s);
  memo.put(s.pk, kb, v); cnt_level[0]++;
  return v;
}

// ---------------------------------------------------------------- setup
static void packetEnumeration() {
  // every coin flip of one generated group, for both values of the queried bit
  double lik[2][5] = {{0}}; // [truth index][view]; views 0..3 = (z0,z1) sign codes, 4 = invalid
  for (int gi = 0; gi < 2; gi++) { int g = gi == 0 ? 1 : -1;
    for (int rf = 0; rf < 2; rf++) for (int f0 = 0; f0 < 2; f0++) for (int f1 = 0; f1 < 2; f1++) for (int cp = 0; cp < 2; cp++) for (int ct = 0; ct < 2; ct++) {
      double pr = (rf ? ROOT_ERR : 1 - ROOT_ERR) * (f0 ? CHILD_ERR : 1 - CHILD_ERR) * (f1 ? CHILD_ERR : 1 - CHILD_ERR) * (cp ? P_COPY : 1 - P_COPY) * (ct ? P_CONTRA : 1 - P_CONTRA);
      int root = g * (rf ? -1 : 1), z0 = root * (f0 ? -1 : 1), z1 = root * (f1 ? -1 : 1);
      int id[4], z[4], n = 0; id[n] = 0; z[n++] = z0; id[n] = 1; z[n++] = z1;
      if (cp) { id[n] = 0; z[n++] = z0; }
      if (ct) { id[n] = 0; z[n++] = -z0; }
      int view;
      if (RAW) view = (z[0] > 0 ? 0 : 1) * 2 + (z[1] > 0 ? 0 : 1); // children read by position
      else { int zz[2] = {0, 0}; bool ok = true; for (int e = 0; e < n && ok; e++) { if (zz[id[e]] && zz[id[e]] != z[e]) ok = false; else zz[id[e]] = z[e]; }
        view = ok ? (zz[0] > 0 ? 0 : 1) * 2 + (zz[1] > 0 ? 0 : 1) : 4; }
      lik[gi][view] += pr; } }
  int ninfo = 0, vplus = -1, vminus = -1;
  for (int v = 0; v < 5; v++) { if (fabs(lik[0][v] - lik[1][v]) < 1e-15) continue; ninfo++; if (lik[0][v] > lik[1][v]) vplus = v; else vminus = v; }
  if (ninfo != 2 || vplus < 0 || vminus < 0) die("expected exactly two informative views");
  if (fabs(lik[0][vplus] - lik[1][vminus]) > 1e-15 || fabs(lik[1][vplus] - lik[0][vminus]) > 1e-15) die("informative views are not mirror images");
  LA = lik[0][vplus]; LB = lik[1][vplus];
  double tp[4] = {1 - P_GEN, P_GEN * (1 - P_DELAY), P_GEN * P_DELAY / 2, P_GEN * P_DELAY / 2}; // not generated, delay 0,1,2
  for (int k = 0; k < 3; k++) { double den = tp[0]; for (int j = k; j < 3; j++) den += tp[1 + j]; HAZ[k] = tp[1 + k] / den; }
  printf("{\"packet_views\": {\"plus_given_plus\": %.17g, \"plus_given_minus\": %.17g, \"likelihood_ratio\": %.17g, \"uninformative_or_invalid\": %.17g}, \"hazards\": [%.17g, %.17g, %.17g],\n",
         LA, LB, LA / LB, 1 - LA - LB, HAZ[0], HAZ[1], HAZ[2]);
}
static void parse(int argc, char** argv) {
  for (int i = 1; i < argc; i++) {
    string a = argv[i]; size_t e = a.find('='); if (e == string::npos) die("argument without =");
    string k = a.substr(0, e), v = a.substr(e + 1);
    if (k == "sched") { int n = 0; size_t p = 0; while (p < v.size()) { size_t c = v.find(',', p); if (c == string::npos) c = v.size(); string it = v.substr(p, c - p); size_t q = it.find(':'); if (q == string::npos || n >= 16) die("sched item"); fs[n].mask = atoi(it.substr(0, q).c_str()); fs[n].conj = atoi(it.substr(q + 1).c_str()) != 0; n++; p = c + 1; } TT = n; }
    else if (k == "R") R = atoi(v.c_str());
    else if (k == "bits") ALLBITS = v == "all";
    else if (k == "view") RAW = v == "raw";
    else if (k == "cancel") CANCEL = atoi(v.c_str()) != 0;
    else if (k == "policy") POLICY = v;
    else if (k == "tau") TAU = atof(v.c_str());
    else if (k == "price") PRICE = atof(v.c_str());
    else if (k == "rel") REL = atof(v.c_str());
    else if (k == "erase") ERASE = atof(v.c_str());
    else if (k == "passive") PASSIVE = atoi(v.c_str()) != 0;
    else if (k == "dfit") { int n = 0; size_t p = 0; while (p < v.size() && n < 16) { size_t c = v.find(',', p); if (c == string::npos) c = v.size(); DFIT[n++] = atoi(v.substr(p, c - p).c_str()); p = c + 1; } }
    else if (k == "budget") BUDGET = atoi(v.c_str());
    else if (k == "pertick") PERTICK = atoi(v.c_str());
    else if (k == "prior") { if (sscanf(v.c_str(), "%lf,%lf,%lf,%lf", &PRIOR[0], &PRIOR[1], &PRIOR[2], &PRIOR[3]) != 4) die("prior"); }
    else die("unknown key");
  }
  if (R < 1 || R > TT || TT > 16 || BUDGET < 0 || BUDGET > 7 || PERTICK < 0 || PERTICK > 2) die("ranges");
  if (!(POLICY == "opt" || POLICY == "never" || POLICY == "myopic" || POLICY == "set" || isCtrl())) die("policy");
  CTRL_TIE = POLICY == "ctrltie";
}
int main(int argc, char** argv) {
  parse(argc, argv);
  auto t0 = chrono::steady_clock::now();
  packetEnumeration();
  int used = 0; for (int t = 0; t < TT; t++) for (int b = 0; b < 4; b++) if ((fs[t].mask >> (2 * b)) & 3) used |= 1 << b;
  for (int b = 0; b < 4; b++) if (ALLBITS || (used & (1 << b))) { sumBlocks.push_back(b); tracked.push_back(2 * b); tracked.push_back(2 * b + 1); }
  nJoint = 1 << (2 * (int)sumBlocks.size());
  tt.assign(TT, vector<signed char>(nJoint, 0));
  for (int t = 0; t < TT; t++) for (int x = 0; x < nJoint; x++) { int w = 0; for (size_t i = 0; i < sumBlocks.size(); i++) w |= ((x >> (2 * i)) & 3) << (2 * sumBlocks[i]); tt[t][x] = (signed char)truth(fs[t], w); }
  buildSets();
  memo.init(1 << 16);
  St s0; for (int b = 0; b < 4; b++) for (int k = 0; k < 4; k++) s0.w[b][k] = PRIOR[k];
  double raw = Vpre(0, 3, BUDGET, s0);
  double secs = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
  printf(" \"policy\": \"%s\", \"R\": %d, \"bits\": \"%s\", \"view\": \"%s\", \"cancel\": %d, \"passive\": %d, \"price\": %.17g, \"rel\": %.17g, \"erase\": %.17g, \"budget\": %d, \"tau\": %.17g,\n",
         POLICY.c_str(), R, ALLBITS ? "all" : "relevant", RAW ? "raw" : "legal", (int)CANCEL, (int)PASSIVE, PRICE, REL, ERASE, BUDGET, TAU);
  printf(" \"tracked_bits\": %d, \"worlds_in_loss_sum\": %d, \"memo_entries\": %zu, \"states_pre\": %llu, \"states_buy1\": %llu, \"states_buy2\": %llu, \"states_act\": %llu, \"rule_decisions\": %llu, \"seconds\": %.3f,\n",
         (int)tracked.size(), nJoint, memo.n, (unsigned long long)cnt_level[0], (unsigned long long)cnt_level[1], (unsigned long long)cnt_level[2], (unsigned long long)cnt_level[3], (unsigned long long)cnt_level[4], secs);
  printf(" \"raw_expected_cost\": %.17g, \"normalized\": %.17g}\n", raw, raw / (10.0 * TT));
  return 0;
}
