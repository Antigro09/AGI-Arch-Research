// K0J: J-law episode bound, controls and tempered reference. See PROTOCOL.md.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
using namespace std;
typedef unsigned long long u64;

struct Rng {
  u64 s;
  explicit Rng(u64 seed) : s(seed) {}
  u64 next() { u64 z = (s += 0x9E3779B97F4A7C15ULL); z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL; return z ^ (z >> 31); }
  double uni() { return ((next() >> 11) + 0.5) * (1.0 / 9007199254740992.0); }
  double normal() { double u = uni(), v = uni(); return sqrt(-2 * log(u)) * cos(6.283185307179586 * v); }
};
static u64 mix(u64 a, u64 b) { Rng r(a * 0x9E3779B97F4A7C15ULL + b); r.next(); return r.next(); }

const int NMAX = 48, T = 16;
struct Inst {
  int d; double sigma;
  vector<signed char> w;
  vector<double> Ac;  // column-major NMAX x d
  vector<double> y, X;  // X row-major T x d
  int truth[T];
};

static Inst gen(u64 base, int d, int sig_milli, int index) {
  Inst in; in.d = d; in.sigma = sig_milli / 1000.0;
  Rng r(mix(mix(mix(base, d), sig_milli), index));
  in.w.resize(d);
  for (int j = 0; j < d; j++) { double u = r.uni(); in.w[j] = u < 1.0 / 32 ? 1 : (u < 2.0 / 32 ? -1 : 0); }
  in.Ac.assign((size_t)NMAX * d, 0);
  double sa = 1 / sqrt(48.0);
  for (int i = 0; i < NMAX; i++) for (int j = 0; j < d; j++) in.Ac[(size_t)j * NMAX + i] = sa * r.normal();
  in.y.assign(NMAX, 0);
  for (int j = 0; j < d; j++) if (in.w[j]) for (int i = 0; i < NMAX; i++) in.y[i] += in.w[j] * in.Ac[(size_t)j * NMAX + i];
  for (int i = 0; i < NMAX; i++) in.y[i] += in.sigma * r.normal();
  in.X.resize((size_t)T * d);
  double sx = 1 / sqrt((double)d);
  for (int t = 0; t < T; t++) { double z = 0;
    for (int j = 0; j < d; j++) { double v = sx * r.normal(); in.X[(size_t)t * d + j] = v; z += v * in.w[j]; }
    in.truth[t] = z >= 0; }
  return in;
}

static double loss_of(const Inst& in, const double* p) {
  double L = 0;
  for (int t = 0; t < T; t++) { if (!std::isfinite(p[t])) { L += 5; continue; } int a = p[t] >= .5; L += a == in.truth[t] ? 0 : 10; }
  return L;
}

// ---------- support-genie exact posterior (lower bound) ----------
static void genie(const Inst& in, int k, double* risk) {
  vector<int> S; for (int j = 0; j < in.d; j++) if (in.w[j]) S.push_back(j);
  int m = S.size(), n = 12 * k;
  if (m == 0 || m > 24) { for (int t = 0; t < T; t++) risk[t] = 0; return; }
  if (k == 0) { for (int t = 0; t < T; t++) risk[t] = 5; return; }
  vector<int> s(m, -1); vector<double> r(in.y.begin(), in.y.begin() + n), z(T, 0), nrm(m);
  for (int a = 0; a < m; a++) { const double* col = &in.Ac[(size_t)S[a] * NMAX]; double q = 0;
    for (int i = 0; i < n; i++) { r[i] += col[i]; q += col[i] * col[i]; } nrm[a] = q;
    for (int t = 0; t < T; t++) z[t] -= in.X[(size_t)t * in.d + S[a]]; }
  double E = 0; for (int i = 0; i < n; i++) E += r[i] * r[i];
  double inv = 1 / (2 * in.sigma * in.sigma), ref = E, tot = 0, pos[T]; memset(pos, 0, sizeof pos);
  u64 total = 1ULL << m;
  for (u64 g = 0;; g++) {
    if (E < ref - 30 / inv) { double f = exp(-(ref - E) * inv); tot *= f; for (int t = 0; t < T; t++) pos[t] *= f; ref = E; }
    double wgt = exp(-(E - ref) * inv); tot += wgt;
    for (int t = 0; t < T; t++) if (z[t] >= 0) pos[t] += wgt;
    if (g + 1 == total) break;
    int a = __builtin_ctzll(g + 1); const double* col = &in.Ac[(size_t)S[a] * NMAX];
    double dot = 0; for (int i = 0; i < n; i++) dot += col[i] * r[i];
    int old = s[a]; E += 4 * old * dot + 4 * nrm[a];
    for (int i = 0; i < n; i++) r[i] += 2 * old * col[i];
    for (int t = 0; t < T; t++) z[t] -= 2 * old * in.X[(size_t)t * in.d + S[a]];
    s[a] = -old;
  }
  for (int t = 0; t < T; t++) { double p = pos[t] / tot; risk[t] = 10 * min(p, 1 - p); }
}

// ---------- single-site Gibbs with optional tempering ----------
struct Chain {
  const Inst* in; int n; double beta; vector<signed char> w; vector<double> r; double E; long long ops;
  void init(const Inst* inst, int rows, double b) { in = inst; n = rows; beta = b; w.assign(in->d, 0);
    r.assign(in->y.begin(), in->y.begin() + n); E = 0; for (int i = 0; i < n; i++) E += r[i] * r[i]; ops = 0; }
  void sweep(Rng& g, const vector<double>& nrm) {
    const double inv = beta / (2 * in->sigma * in->sigma), lp1 = log(1.0 / 32), lp0 = log(15.0 / 16);
    for (int j = 0; j < in->d; j++) {
      const double* col = &in->Ac[(size_t)j * NMAX]; double c = 0;
      for (int i = 0; i < n; i++) c += col[i] * r[i];
      ops += n; int old = w[j]; c += old * nrm[j];  // a_j . (r + a_j w_j)
      double lplus = lp1 - (nrm[j] - 2 * c) * inv, lminus = lp1 - (nrm[j] + 2 * c) * inv, lzero = lp0;
      double mx = max(lzero, max(lplus, lminus));
      double ep = exp(lplus - mx), em = exp(lminus - mx), ez = exp(lzero - mx), u = g.uni() * (ep + em + ez);
      int nw = u < ep ? 1 : (u < ep + em ? -1 : 0);
      if (nw != old) { double dlt = old - nw; for (int i = 0; i < n; i++) r[i] += dlt * col[i]; ops += n; w[j] = nw;
        E = 0; for (int i = 0; i < n; i++) E += r[i] * r[i]; }
    }
  }
};

static vector<double> col_norms(const Inst& in, int n) { vector<double> q(in.d);
  for (int j = 0; j < in.d; j++) { double v = 0; const double* col = &in.Ac[(size_t)j * NMAX]; for (int i = 0; i < n; i++) v += col[i] * col[i]; q[j] = v; }
  return q; }

static long long tally(const Inst& in, const vector<signed char>& w, double* cnt) {
  long long ops = 0;
  for (int t = 0; t < T; t++) { double z = 0; for (int j = 0; j < in.d; j++) if (w[j]) { z += w[j] * in.X[(size_t)t * in.d + j]; ops++; }
    if (z >= 0) cnt[t] += 1; }
  return ops;
}

static void gibbs(const Inst& in, long long budget, int chains, u64 seed, double* p) {
  int n = NMAX; vector<double> nrm = col_norms(in, n); long long used = (long long)n * in.d;
  long long reserve = 128LL * T * 48, per = (budget - used - reserve) / chains; double cnt[T]; memset(cnt, 0, sizeof cnt); int kept = 0;
  int keep_each = 128 / chains;
  for (int c = 0; c < chains; c++) {
    Rng g(mix(seed, 1000 + c)); Chain ch; ch.init(&in, n, 1.0);
    // dry estimate of sweeps: each sweep costs about d*n plus changes; run until budget share is spent
    vector<vector<signed char> > states; long long half = per / 2;
    while (ch.ops < half) ch.sweep(g, nrm);
    long long start = ch.ops; long long span = per - start; int taken = 0;
    while (ch.ops < per) { ch.sweep(g, nrm);
      if (taken < keep_each && (ch.ops - start) * keep_each >= (long long)(taken + 1) * span - span / (2 * keep_each)) { states.push_back(ch.w); taken++; } }
    if (states.empty()) states.push_back(ch.w);
    for (size_t i = 0; i < states.size(); i++) { tally(in, states[i], cnt); kept++; }
  }
  for (int t = 0; t < T; t++) p[t] = cnt[t] / kept;
}

// ---------- parallel-tempering reference (not a matched arm) ----------
static void tempered(const Inst& in, long long budget, u64 seed, double* p) {
  const int R = 8; int n = NMAX; vector<double> nrm = col_norms(in, n); Chain ch[R]; Rng g(mix(seed, 77));
  for (int a = 0; a < R; a++) ch[a].init(&in, n, pow(0.08, a / (double)(R - 1)));
  double cnt[T]; memset(cnt, 0, sizeof cnt); long long kept = 0, ops = 0; long long sweeps = budget / ((long long)R * in.d * n);
  double inv = 1 / (2 * in.sigma * in.sigma);
  for (long long s = 0; s < sweeps; s++) {
    for (int a = 0; a < R; a++) ch[a].sweep(g, nrm);
    for (int a = (int)(s & 1); a + 1 < R; a += 2) { double la = (ch[a].beta - ch[a + 1].beta) * (ch[a].E - ch[a + 1].E) * inv;
      if (la >= 0 || g.uni() < exp(la)) { swap(ch[a].w, ch[a + 1].w); swap(ch[a].r, ch[a + 1].r); swap(ch[a].E, ch[a + 1].E); } }
    if (s >= sweeps / 4) { tally(in, ch[0].w, cnt); kept++; }
  }
  (void)ops; for (int t = 0; t < T; t++) p[t] = cnt[t] / kept;
}

// ---------- Bayesian AMP ----------
static void amp(const Inst& in, long long budget, double damp, u64 seed, double* p) {
  int n = NMAX, d = in.d; vector<double> x(d, 0), v(d), r(in.y.begin(), in.y.begin() + n), pp(d, 1.0 / 32), pm(d, 1.0 / 32), rn(n);
  double tau2 = 0; for (int i = 0; i < n; i++) tau2 += r[i] * r[i]; tau2 /= n;
  long long reserve = 128LL * T * 48, per = 2LL * n * d + 12LL * d; int iters = (int)max(1LL, (budget - reserve) / per);
  for (int it = 0; it < iters; it++) {
    double avgvar = 0; tau2 = max(tau2, 1e-9);
    for (int j = 0; j < d; j++) { const double* col = &in.Ac[(size_t)j * NMAX]; double c = 0; for (int i = 0; i < n; i++) c += col[i] * r[i];
      v[j] = x[j] + c;
      double a = (2 * v[j] - 1) / (2 * tau2), b = (-2 * v[j] - 1) / (2 * tau2), mx = max(0.0, max(a, b));
      double ep = exp(a - mx) / 32, em = exp(b - mx) / 32, ez = exp(-mx) * 15 / 16, z = ep + em + ez;
      double qp = ep / z, qm = em / z, mean = qp - qm, var = qp + qm - mean * mean;
      pp[j] = damp * qp + (1 - damp) * pp[j]; pm[j] = damp * qm + (1 - damp) * pm[j];
      x[j] = damp * mean + (1 - damp) * x[j]; avgvar += var; }
    double ons = avgvar / (n * tau2);
    for (int i = 0; i < n; i++) rn[i] = in.y[i];
    for (int j = 0; j < d; j++) if (x[j] != 0) { const double* col = &in.Ac[(size_t)j * NMAX]; for (int i = 0; i < n; i++) rn[i] -= col[i] * x[j]; }
    double t2 = 0; for (int i = 0; i < n; i++) { double nv = rn[i] + ons * r[i]; r[i] = damp * nv + (1 - damp) * r[i]; t2 += r[i] * r[i]; }
    tau2 = t2 / n;
    if (!std::isfinite(tau2)) { for (int t = 0; t < T; t++) p[t] = NAN; return; }
  }
  Rng g(mix(seed, 5)); double cnt[T]; memset(cnt, 0, sizeof cnt); vector<signed char> w(d);
  for (int s = 0; s < 128; s++) { for (int j = 0; j < d; j++) { double u = g.uni(); w[j] = u < pp[j] ? 1 : (u < pp[j] + pm[j] ? -1 : 0); } tally(in, w, cnt); }
  for (int t = 0; t < T; t++) p[t] = cnt[t] / 128;
}

// ---------- LASSO by coordinate descent ----------
static void lasso(const Inst& in, long long budget, double mult, double* p) {
  int n = NMAX, d = in.d; vector<double> nrm = col_norms(in, n), x(d, 0), r(in.y.begin(), in.y.begin() + n);
  double lam = mult * in.sigma * sqrt(2 * log((double)d)); long long ops = (long long)n * d;
  while (ops + (long long)2 * n * d < budget) { double change = 0;
    for (int j = 0; j < d; j++) { const double* col = &in.Ac[(size_t)j * NMAX]; double c = 0; for (int i = 0; i < n; i++) c += col[i] * r[i];
      ops += n; c += x[j] * nrm[j]; double nx = (c > lam ? c - lam : (c < -lam ? c + lam : 0)) / nrm[j];
      if (nx != x[j]) { double dl = x[j] - nx; for (int i = 0; i < n; i++) r[i] += dl * col[i]; ops += n; change = max(change, fabs(dl)); x[j] = nx; } }
    if (change < 1e-10) break; }
  for (int t = 0; t < T; t++) { double z = 0; for (int j = 0; j < d; j++) z += x[j] * in.X[(size_t)t * d + j]; p[t] = z >= 0 ? 1 : 0; }
}

int main(int argc, char** argv) {
  if (argc < 7) { fprintf(stderr, "usage: jlaw base d sigma_milli start count ref_mult\n"); return 2; }
  u64 base = strtoull(argv[1], 0, 10); int d = atoi(argv[2]), sm = atoi(argv[3]), start = atoi(argv[4]), count = atoi(argv[5]);
  long long refmult = atoll(argv[6]); const long long B = 2000000;
  for (int idx = start; idx < start + count; idx++) {
    Inst in = gen(base, d, sm, idx); int m = 0; for (int j = 0; j < d; j++) m += in.w[j] != 0;
    printf("{\"base\":%llu,\"d\":%d,\"sigma_milli\":%d,\"index\":%d,\"support\":%d", base, d, sm, idx, m);
    double risk[T], best = 1e9; printf(",\"genie_risk\":[");
    for (int k = 0; k <= 4; k++) { genie(in, k, risk); double s = 0; for (int t = 0; t < T; t++) s += risk[t]; printf("%s%.10g", k ? "," : "", s); best = min(best, 2 * k + s); }
    printf("],\"prophet\":%.10g", best / 160);
    double p[T]; u64 seed = mix(mix(mix(base ^ 0xABCDEF, d), sm), idx);
    for (int mult = 1; mult <= 4; mult *= 2) {
      int chains[3] = {1, 2, 4}; double damps[3] = {0.3, 0.5, 1.0}, lams[4] = {0.2, 0.4, 0.8, 1.6};
      for (int c = 0; c < 3; c++) { gibbs(in, B * mult, chains[c], seed, p); printf(",\"gibbs%d_%dx\":%.6g", chains[c], mult, (8 + loss_of(in, p)) / 160); }
      for (int c = 0; c < 3; c++) { amp(in, B * mult, damps[c], seed, p); printf(",\"amp%d_%dx\":%.6g", (int)(damps[c] * 10), mult, (8 + loss_of(in, p)) / 160); }
      for (int c = 0; c < 4; c++) { lasso(in, B * mult, lams[c], p); printf(",\"lasso%d_%dx\":%.6g", (int)(lams[c] * 10), mult, (8 + loss_of(in, p)) / 160); }
    }
    if (refmult > 0) { tempered(in, B * refmult, seed, p); printf(",\"tempered_ref\":%.6g", (8 + loss_of(in, p)) / 160);
      tempered(in, B * refmult, seed ^ 0x5555, p); printf(",\"tempered_ref_b\":%.6g", (8 + loss_of(in, p)) / 160); }
    printf("}\n"); fflush(stdout);
  }
  return 0;
}
