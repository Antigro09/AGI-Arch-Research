// Falsifier harness for K0J. Includes the committed jlaw.cpp unmodified (its main is renamed).
// Modes:
//   fixture                       law moments, genie vs brute force, Gibbs conditional and stationary law vs 3^8 enumeration
//   diag base d sm start count refmult longmult   convergence diagnostics for the tempered reference
//   arms base d sm start count    extra 1x/4x standard methods (see below)
//   fixedk base d sm start count mult   tempered cost when only k = 1..4 packets are bought
#define main jlaw_main
#include "../cycle_k0j/jlaw.cpp"
#undef main
#include <unordered_map>

static double logpost(const Inst& in, const vector<signed char>& w, int n) {
  vector<double> r(in.y.begin(), in.y.begin() + n); int nz = 0;
  for (int j = 0; j < in.d; j++) if (w[j]) { nz++; const double* col = &in.Ac[(size_t)j * NMAX]; for (int i = 0; i < n; i++) r[i] -= w[j] * col[i]; }
  double E = 0; for (int i = 0; i < n; i++) E += r[i] * r[i];
  return nz * log(1.0 / 32) + (in.d - nz) * log(15.0 / 16) - E / (2 * in.sigma * in.sigma);
}
static double lse(double a, double b) { if (a < b) swap(a, b); return a + log1p(exp(b - a)); }
static u64 hashw(const vector<signed char>& w) { u64 h = 1469598103934665603ULL; for (size_t j = 0; j < w.size(); j++) { h ^= (u64)(w[j] + 2); h *= 1099511628211ULL; h ^= h >> 29; } return h; }

static void set_state(Chain& c, const vector<signed char>& w) {
  const Inst& in = *c.in; c.w = w; c.r.assign(in.y.begin(), in.y.begin() + c.n);
  for (int j = 0; j < in.d; j++) if (w[j]) { const double* col = &in.Ac[(size_t)j * NMAX]; for (int i = 0; i < c.n; i++) c.r[i] -= w[j] * col[i]; }
  c.E = 0; for (int i = 0; i < c.n; i++) c.E += c.r[i] * c.r[i];
}

struct PTStat { double max_lp, lse_distinct, frac_truth, mean_ham, swap01; long long distinct, kept; };

// Independent parallel-tempering implementation (reuses only Chain::sweep). init: 0 zeros, 1 truth, 2 given state.
static int G_ROWS = NMAX;  // rows used by pt(); the fixedk mode lowers it to 12*k
static void pt(const Inst& in, long long sweeps, int R, double bmin, u64 seed, int init, const vector<signed char>* start, double* p, PTStat& st) {
  int n = G_ROWS; vector<double> nrm = col_norms(in, n); vector<Chain> ch(R); Rng g(mix(seed, 4242 + 17 * init));
  for (int a = 0; a < R; a++) { ch[a].init(&in, n, R > 1 ? pow(bmin, a / (double)(R - 1)) : 1.0); if (init == 1) set_state(ch[a], in.w); if (init == 2) set_state(ch[a], *start); }
  double cnt[T]; memset(cnt, 0, sizeof cnt); double inv = 1 / (2 * in.sigma * in.sigma);
  st.max_lp = -1e300; st.lse_distinct = -1e300; st.frac_truth = 0; st.mean_ham = 0; st.distinct = 0; st.kept = 0; long long sw_try = 0, sw_ok = 0;
  unordered_map<u64, char> seen;
  for (long long s = 0; s < sweeps; s++) {
    for (int a = 0; a < R; a++) ch[a].sweep(g, nrm);
    for (int a = (int)(s & 1); a + 1 < R; a += 2) { double la = (ch[a].beta - ch[a + 1].beta) * (ch[a].E - ch[a + 1].E) * inv; bool ok = la >= 0 || g.uni() < exp(la);
      if (a == 0) { sw_try++; sw_ok += ok; }
      if (ok) { swap(ch[a].w, ch[a + 1].w); swap(ch[a].r, ch[a + 1].r); swap(ch[a].E, ch[a + 1].E); } }
    if (s >= sweeps / 4) { tally(in, ch[0].w, cnt); st.kept++;
      int nz = 0, ham = 0; for (int j = 0; j < in.d; j++) { nz += ch[0].w[j] != 0; ham += ch[0].w[j] != in.w[j]; }
      double lp = nz * log(1.0 / 32) + (in.d - nz) * log(15.0 / 16) - ch[0].E * inv;
      st.max_lp = max(st.max_lp, lp); st.mean_ham += ham; st.frac_truth += ham == 0;
      u64 h = hashw(ch[0].w); if (!seen.count(h)) { seen[h] = 1; st.distinct++; st.lse_distinct = st.distinct == 1 ? lp : lse(st.lse_distinct, lp); } }
  }
  st.mean_ham /= st.kept; st.frac_truth /= st.kept; st.swap01 = sw_try ? (double)sw_ok / sw_try : 0;
  for (int t = 0; t < T; t++) p[t] = cnt[t] / st.kept;
}

// exact posterior over 3^d states using the first n rows (d <= 12)
struct Exact { vector<double> marg; double pz[T]; double logZ; };
static Exact exact3(const Inst& in, int n) {
  int d = in.d; Exact ex; ex.marg.assign(3 * d, 0); long long total = 1; for (int j = 0; j < d; j++) total *= 3;
  vector<double> lps(total); vector<signed char> w(d); double mx = -1e300;
  for (long long c = 0; c < total; c++) { long long q = c; for (int j = 0; j < d; j++) { w[j] = (int)(q % 3) - 1; q /= 3; } lps[c] = logpost(in, w, n); mx = max(mx, lps[c]); }
  double Z = 0; for (int t = 0; t < T; t++) ex.pz[t] = 0;
  for (long long c = 0; c < total; c++) { long long q = c; for (int j = 0; j < d; j++) { w[j] = (int)(q % 3) - 1; q /= 3; } double wt = exp(lps[c] - mx); Z += wt;
    for (int j = 0; j < d; j++) ex.marg[3 * j + w[j] + 1] += wt;
    for (int t = 0; t < T; t++) { double z = 0; for (int j = 0; j < d; j++) z += w[j] * in.X[(size_t)t * d + j]; if (z >= 0) ex.pz[t] += wt; } }
  for (size_t i = 0; i < ex.marg.size(); i++) ex.marg[i] /= Z; for (int t = 0; t < T; t++) ex.pz[t] /= Z; ex.logZ = mx + log(Z);
  return ex;
}

static int fixture() {
  // 1. law moments
  { long long np = 0, nm = 0, tot = 0; double a2 = 0, x2 = 0, e2 = 0; long long na = 0, nx = 0, ne = 0; int bad_truth = 0;
    for (int idx = 0; idx < 200; idx++) { Inst in = gen(55000000ULL, 256, 400, idx);
      for (int j = 0; j < 256; j++) { np += in.w[j] == 1; nm += in.w[j] == -1; tot++; }
      for (size_t i = 0; i < in.Ac.size(); i++) { a2 += in.Ac[i] * in.Ac[i]; na++; }
      for (size_t i = 0; i < in.X.size(); i++) { x2 += in.X[i] * in.X[i]; nx++; }
      for (int i = 0; i < NMAX; i++) { double e = in.y[i]; for (int j = 0; j < 256; j++) e -= in.w[j] * in.Ac[(size_t)j * NMAX + i]; e2 += e * e; ne++; }
      for (int t = 0; t < T; t++) { double z = 0; for (int j = 0; j < 256; j++) z += in.w[j] * in.X[(size_t)t * 256 + j]; bad_truth += (z >= 0) != in.truth[t]; } }
    printf("{\"check\":\"law_moments\",\"p_plus\":%.5f,\"p_minus\":%.5f,\"expect_each\":%.5f,\"A_var_times_48\":%.4f,\"X_var_times_d\":%.4f,\"noise_sd\":%.4f,\"expect_noise_sd\":0.4,\"truth_mismatch\":%d}\n",
           (double)np / tot, (double)nm / tot, 1.0 / 32, 48 * a2 / na, 256 * x2 / nx, sqrt(e2 / ne), bad_truth); }
  // 2. genie vs direct brute force over signs on the true support
  { double worst = 0; int checked = 0;
    for (int sm = 200; sm <= 400; sm += 200) for (int idx = 0; idx < 60; idx++) { Inst in = gen(97000000ULL, 128, sm, idx);
      vector<int> S; for (int j = 0; j < in.d; j++) if (in.w[j]) S.push_back(j); int m = S.size(); if (m == 0 || m > 13) continue; checked++;
      for (int k = 1; k <= 4; k++) { double risk[T]; genie(in, k, risk); int n = 12 * k; vector<long double> lw(1 << m); vector<double> zz((size_t)(1 << m) * T); long double mx = -1e300L;
        for (int mask = 0; mask < (1 << m); mask++) { long double E = 0; for (int i = 0; i < n; i++) { long double r = in.y[i]; for (int a = 0; a < m; a++) r -= ((mask >> a) & 1 ? 1 : -1) * (long double)in.Ac[(size_t)S[a] * NMAX + i]; E += r * r; }
          lw[mask] = -E / (2 * (long double)in.sigma * in.sigma); mx = max(mx, lw[mask]);
          for (int t = 0; t < T; t++) { double z = 0; for (int a = 0; a < m; a++) z += ((mask >> a) & 1 ? 1 : -1) * in.X[(size_t)t * in.d + S[a]]; zz[(size_t)mask * T + t] = z; } }
        for (int t = 0; t < T; t++) { long double num = 0, den = 0; for (int mask = 0; mask < (1 << m); mask++) { long double wt = expl(lw[mask] - mx); den += wt; if (zz[(size_t)mask * T + t] >= 0) num += wt; }
          double pr = (double)(num / den), rk = 10 * min(pr, 1 - pr); worst = max(worst, fabs(rk - risk[t])); } } }
    printf("{\"check\":\"genie_vs_bruteforce\",\"instances\":%d,\"max_abs_risk_error\":%.3e}\n", checked, worst); }
  // find a small instance with support >= 2
  Inst s8; int found = -1; for (int idx = 0; idx < 100000 && found < 0; idx++) { s8 = gen(123456ULL, 8, 400, idx); int m = 0; for (int j = 0; j < 8; j++) m += s8.w[j] != 0; if (m >= 2) found = idx; }
  // 3. first-coordinate conditional vs independently computed three weights
  { int n = 12; vector<double> nrm = col_norms(s8, n); double worst = 0;
    signed char starts[4][8] = {{0, 0, 0, 0, 0, 0, 0, 0}, {1, 0, -1, 0, 0, 1, 0, 0}, {-1, 1, 1, 0, -1, 0, 0, 1}, {0, -1, 0, 1, 0, 0, -1, 0}};
    for (int c = 0; c < 4; c++) { vector<signed char> w0(starts[c], starts[c] + 8); double lw[3];
      for (int v = -1; v <= 1; v++) { vector<signed char> w = w0; w[0] = v; lw[v + 1] = logpost(s8, w, n); }
      double mx = max(lw[0], max(lw[1], lw[2])), z = 0, pr[3]; for (int v = 0; v < 3; v++) { pr[v] = exp(lw[v] - mx); z += pr[v]; } for (int v = 0; v < 3; v++) pr[v] /= z;
      long long cnt[3] = {0, 0, 0}; const int N = 400000; Rng g(mix(999, c)); Chain ch; ch.init(&s8, n, 1.0);
      for (int it = 0; it < N; it++) { set_state(ch, w0); ch.sweep(g, nrm); cnt[ch.w[0] + 1]++; }
      for (int v = 0; v < 3; v++) worst = max(worst, fabs(pr[v] - (double)cnt[v] / N));
      printf("{\"check\":\"gibbs_coord0_conditional\",\"start\":%d,\"exact\":[%.5f,%.5f,%.5f],\"empirical\":[%.5f,%.5f,%.5f]}\n", c, pr[0], pr[1], pr[2], (double)cnt[0] / N, (double)cnt[1] / N, (double)cnt[2] / N); }
    printf("{\"check\":\"gibbs_coord0_conditional_summary\",\"instance_index\":%d,\"max_abs_error\":%.4f,\"mc_sd_about\":0.0008}\n", found, worst); }
  // 4. stationary law of Chain::sweep vs 3^8 enumeration (12 rows, sigma 0.4)
  { int n = 12; Exact ex = exact3(s8, n); vector<double> nrm = col_norms(s8, n); Chain ch; ch.init(&s8, n, 1.0); Rng g(31337); vector<double> m(24, 0); double pz[T]; memset(pz, 0, sizeof pz);
    const long long N = 3000000; for (int b = 0; b < 1000; b++) ch.sweep(g, nrm);
    for (long long it = 0; it < N; it++) { ch.sweep(g, nrm); for (int j = 0; j < 8; j++) m[3 * j + ch.w[j] + 1] += 1; tally(s8, ch.w, pz); }
    double wm = 0, wz = 0; for (int i = 0; i < 24; i++) wm = max(wm, fabs(m[i] / N - ex.marg[i])); for (int t = 0; t < T; t++) wz = max(wz, fabs(pz[t] / N - ex.pz[t]));
    printf("{\"check\":\"gibbs_stationary_vs_3pow8\",\"max_marginal_error\":%.5f,\"max_sign_event_error\":%.5f,\"exact_marg_coord0\":[%.4f,%.4f,%.4f]}\n", wm, wz, ex.marg[0], ex.marg[1], ex.marg[2]); }
  // 5. committed tempered() vs 3^8 enumeration with all 48 rows (large noise so the posterior is not degenerate)
  { Inst b8; int f2 = -1; for (int idx = 0; idx < 100000 && f2 < 0; idx++) { b8 = gen(654321ULL, 8, 1500, idx); int m = 0; for (int j = 0; j < 8; j++) m += b8.w[j] != 0; if (m >= 2) f2 = idx; }
    Exact ex = exact3(b8, NMAX); double p[T]; tempered(b8, 3000000000LL, 2024, p); double wz = 0, spread = 0; for (int t = 0; t < T; t++) { wz = max(wz, fabs(p[t] - ex.pz[t])); spread = max(spread, min(ex.pz[t], 1 - ex.pz[t])); }
    double p2[T]; PTStat st; pt(b8, 800000, 8, 0.08, 77, 0, 0, p2, st); double wz2 = 0; for (int t = 0; t < T; t++) wz2 = max(wz2, fabs(p2[t] - ex.pz[t]));
    printf("{\"check\":\"tempered_vs_3pow8\",\"instance_index\":%d,\"committed_tempered_max_error\":%.5f,\"falsifier_pt_max_error\":%.5f,\"max_exact_min_p\":%.4f}\n", f2, wz, wz2, spread); }
  return 0;
}

// ---------- extra standard methods under the same multiply-add accounting ----------
// (a) annealed Gibbs: geometric ladder beta from b0 to 1 over the first half of the budget, then sample at beta = 1.
static void annealed(const Inst& in, long long budget, double b0, int chains, u64 seed, double* p) {
  int n = NMAX; vector<double> nrm = col_norms(in, n); long long used = (long long)n * in.d;
  long long reserve = 128LL * T * 48, per = (budget - used - reserve) / chains; double cnt[T]; memset(cnt, 0, sizeof cnt); int kept = 0; int keep_each = 128 / chains;
  for (int c = 0; c < chains; c++) { Rng g(mix(seed, 3000 + c)); Chain ch; ch.init(&in, n, b0); long long half = per / 2;
    while (ch.ops < half) { double f = (double)ch.ops / half; ch.beta = exp(log(b0) * (1 - f)); ch.sweep(g, nrm); }
    ch.beta = 1.0; long long start = ch.ops, span = per - start; int taken = 0; vector<vector<signed char> > states;
    while (ch.ops < per) { ch.sweep(g, nrm); if (taken < keep_each && (ch.ops - start) * keep_each >= (long long)(taken + 1) * span - span / (2 * keep_each)) { states.push_back(ch.w); taken++; } }
    if (states.empty()) states.push_back(ch.w);
    for (size_t i = 0; i < states.size(); i++) { tally(in, states[i], cnt); kept++; } }
  for (int t = 0; t < T; t++) p[t] = cnt[t] / kept;
}
// (b) small parallel tempering with every multiply-add counted (sweeps, state changes and the energy recomputation).
static void pt_counted(const Inst& in, long long budget, int R, double bmin, u64 seed, double* p) {
  int n = NMAX; vector<double> nrm = col_norms(in, n); vector<Chain> ch(R); Rng g(mix(seed, 5000 + R));
  for (int a = 0; a < R; a++) ch[a].init(&in, n, pow(bmin, a / (double)(R - 1)));
  long long reserve = 128LL * T * 48, avail = budget - (long long)n * in.d - reserve; double cnt[T]; memset(cnt, 0, sizeof cnt); long long kept = 0; double inv = 1 / (2 * in.sigma * in.sigma);
  long long s = 0; vector<vector<signed char> > states; long long total = 0, half = avail / 2;
  while (true) { total = 0; for (int a = 0; a < R; a++) total += ch[a].ops; total = total * 3 / 2;  // x1.5: also charge the E recomputation on each change (upper bound)
    if (total >= avail) break;
    for (int a = 0; a < R; a++) ch[a].sweep(g, nrm);
    for (int a = (int)(s & 1); a + 1 < R; a += 2) { double la = (ch[a].beta - ch[a + 1].beta) * (ch[a].E - ch[a + 1].E) * inv;
      if (la >= 0 || g.uni() < exp(la)) { swap(ch[a].w, ch[a + 1].w); swap(ch[a].r, ch[a + 1].r); swap(ch[a].E, ch[a + 1].E); } }
    if (total >= half) states.push_back(ch[0].w); s++; }
  if (states.empty()) states.push_back(ch[0].w);
  size_t stride = max((size_t)1, states.size() / 128);  // at most ~128 retained states, as for the committed Gibbs arm
  for (size_t i = states.size() % stride; i < states.size(); i += stride) { tally(in, states[i], cnt); kept++; }
  for (int t = 0; t < T; t++) p[t] = cnt[t] / kept;
}

int main(int argc, char** argv) {
  if (argc < 2) return 2; string mode = argv[1];
  if (mode == "fixture") return fixture();
  u64 base = strtoull(argv[2], 0, 10); int d = atoi(argv[3]), sm = atoi(argv[4]), start = atoi(argv[5]), count = atoi(argv[6]); const long long B = 2000000;
  for (int idx = start; idx < start + count; idx++) {
    Inst in = gen(base, d, sm, idx); int m = 0; for (int j = 0; j < d; j++) m += in.w[j] != 0; u64 seed = mix(mix(mix(base ^ 0xABCDEF, d), sm), idx); double p[T];
    printf("{\"base\":%llu,\"d\":%d,\"sigma_milli\":%d,\"index\":%d,\"support\":%d", base, d, sm, idx, m);
    if (mode == "diag") { long long refmult = atoll(argv[7]), longmult = atoll(argv[8]);
      printf(",\"lp_truth\":%.4f", logpost(in, in.w, NMAX));
      tempered(in, B * refmult, seed, p); printf(",\"committed_ref\":%.6g", (8 + loss_of(in, p)) / 160);
      long long mults[2] = {refmult, longmult};
      for (int q = 0; q < 2; q++) { if (mults[q] <= 0) continue; long long sweeps = B * mults[q] / (8LL * d * NMAX);
        for (int init = 0; init < 2; init++) { PTStat st; pt(in, sweeps, 8, 0.08, seed ^ (0x1111ULL * (q + 1)), init, 0, p, st);
          printf(",\"%s_%lldx\":{\"cost\":%.6g,\"max_lp\":%.4f,\"lse_distinct\":%.4f,\"frac_truth\":%.5f,\"mean_ham\":%.4f,\"distinct\":%lld,\"kept\":%lld,\"swap01\":%.3f}",
                 init ? "planted" : "null", mults[q], (8 + loss_of(in, p)) / 160, st.max_lp, st.lse_distinct, st.frac_truth, st.mean_ham, st.distinct, st.kept, st.swap01); } }
    } else if (mode == "fixedk") {  // Bayes-reference cost when only k packets are bought: (2k + loss)/160
      long long mult = atoll(argv[7]);
      for (int k = 1; k <= 4; k++) { G_ROWS = 12 * k; PTStat st; pt(in, B * mult / (8LL * d * NMAX), 8, 0.08, seed ^ (0x7777ULL * k), 0, 0, p, st);
        printf(",\"k%d\":%.6g", k, (2 * k + loss_of(in, p)) / 160); }
      G_ROWS = NMAX;
    } else if (mode == "arms") {
      for (int mult = 1; mult <= 4; mult *= 4) {
        double b0s[2] = {0.05, 0.2}; int cs[2] = {1, 2};
        for (int a = 0; a < 2; a++) for (int c = 0; c < 2; c++) { annealed(in, B * mult, b0s[a], cs[c], seed, p); printf(",\"anneal%d_c%d_%dx\":%.6g", (int)(b0s[a] * 100), cs[c], mult, (8 + loss_of(in, p)) / 160); }
        int Rs[2] = {3, 5}; for (int a = 0; a < 2; a++) { pt_counted(in, B * mult, Rs[a], 0.08, seed, p); printf(",\"pt%d_%dx\":%.6g", Rs[a], mult, (8 + loss_of(in, p)) / 160); }
      }
    }
    printf("}\n"); fflush(stdout);
  }
  return 0;
}
