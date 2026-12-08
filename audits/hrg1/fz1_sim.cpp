// HRG-F feasibility simulator for class FZ-1, as declared in HRG_F_DECLARATION.md
// (SHA-256 e85dbef9d4c276d24b398865b910486ae051f6c7e15743b638f06f9f0a2f4386).
// Written after the declaration was hashed. Deterministic; no wall-clock input.
// Build: clang++ -O2 -std=c++17 -Wall -Wextra -o fz1_sim fz1_sim.cpp
// Run:   ./fz1_sim > fz1_results.tsv
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <vector>
#include <set>
#include <tuple>
#include <algorithm>

static const uint32_t N = 1u << 20;
static const int T = 12, B = 16, K = 4, NEP = 1000;
static const long long H = 65536;
static const int M = 10, W = 2, C = 1;

static inline uint64_t mix(uint64_t z) {
  z += 0x9E3779B97F4A7C15ULL;
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
  return z ^ (z >> 31);
}
static inline int gen_entry(uint32_t i, int field) {
  return (int)(mix((0x48524731ULL << 40) ^ ((uint64_t)i << 8) ^ (uint64_t)field) & 3);
}

static std::vector<uint64_t> RESP;  // 2 bits x 32 probes
static std::vector<uint16_t> ACT;   // 2 bits x 8 contexts
static inline int resp(uint32_t i, int p) { return (int)((RESP[i] >> (2 * p)) & 3); }
static inline int act(uint32_t i, int x) { return (int)((ACT[i] >> (2 * x)) & 3); }

struct Rng {
  uint64_t s;
  uint64_t next() { s += 0x9E3779B97F4A7C15ULL; uint64_t z = s;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL; z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31); }
  uint32_t u(uint32_t n) { return (uint32_t)(next() % n); }
};

struct Reading { int src, probe, val, copies; bool has; };
struct Tape {
  uint32_t rule0, rule1, start; int s; int ctx[T]; Reading rd[T];
  int raw_u[T], raw_alt[T];
};

enum Fam { DISC = 0, REUSE = 1, CHG = 2, SAME = 3 };
static const char* FNAME[] = {"DISC", "REUSE", "CHG", "SAME"};

static Tape make_tape(int fam, int ep) {
  uint64_t seed = (fam == DISC) ? 1 : (fam == REUSE) ? 2 : 3;
  Rng r{(seed << 32) | (uint64_t)ep};
  Tape tp;
  tp.rule0 = r.u(N);
  tp.s = 4 + (int)r.u(5);
  uint32_t r1 = r.u(N - 1); if (r1 >= tp.rule0) r1++; tp.rule1 = r1;
  tp.start = r.u(N);
  for (int t = 0; t < T; t++) {
    tp.ctx[t] = (int)r.u(8);
    Reading& q = tp.rd[t];
    q.has = r.u(2) == 1; q.src = 1 + (int)r.u(4); q.probe = (int)r.u(32);
    tp.raw_u[t] = (int)r.u(10); tp.raw_alt[t] = (int)r.u(3); q.copies = 1 + (int)r.u(3);
  }
  return tp;
}

struct World {
  int fam; Tape tp;
  uint32_t active(int t) const { return (fam == CHG && t >= tp.s) ? tp.rule1 : tp.rule0; }
  int menu0(int t) const { return (fam == DISC || t < 6) ? 0 : 16; }  // menu = menu0 .. menu0+15
  int reading_val(int t) const {
    const Reading& q = tp.rd[t]; int truth = resp(active(t), q.probe);
    if (tp.raw_u[t] < 7) return truth;
    int k = 0; for (int v = 0; v < 4; v++) if (v != truth) { if (k == tp.raw_alt[t]) return v; k++; }
    return -1;
  }
};

struct Result { long long cost = 0, mistakes = 0, waits = 0, checks = 0, evals = 0; int found = 0, found_right = 0; };

static void score_round(const World& w, int t, int decision, Result& R) {
  if (decision < 0) { R.waits++; R.cost += W; }
  else if (decision != act(w.active(t), w.tp.ctx[t])) { R.mistakes++; R.cost += M; }
}

// ---------- K0: always wait ----------
static Result runK0(const World& w) { Result R; for (int t = 0; t < T; t++) score_round(w, t, -1, R); return R; }

// ---------- K1: capped scan ----------
static Result runK1(const World& w) {
  Result R; long long ev = 0; int budget = B;
  std::vector<std::pair<int,int>> rep; long long matched = -1; uint32_t cursor = 0;
  auto bought = [&](int p) { for (auto& pr : rep) if (pr.first == p) return true; return false; };
  for (int t = 0; t < T; t++) {
    int rc = 0, m0 = w.menu0(t);
    if (matched < 0) {
      for (int p = m0; p < m0 + 16 && (int)rep.size() < 10 && rc < K && budget > 0; p++) {
        if (bought(p)) continue;
        int o = resp(w.active(t), p); rep.push_back({p, o}); budget--; rc++; R.checks++; R.cost += C;
        if (matched >= 0 && resp((uint32_t)matched, p) != o) matched = -1;  // (not reached: K1 buys only unmatched)
      }
      if ((int)rep.size() >= 10) {
        while (matched < 0 && ev < H && cursor < N) {
          uint32_t j = (w.tp.start + cursor) % N; bool ok = true, cut = false;
          for (auto& pr : rep) {
            if (ev >= H) { cut = true; break; }
            ev++; if (resp(j, pr.first) != pr.second) { ok = false; break; }
          }
          if (cut) break;
          cursor++;
          if (ok) { matched = j; R.found++; if (j == w.active(t)) R.found_right++; }
        }
      }
    }
    int decision = -1;
    if (matched >= 0 && ev < H) { ev++; decision = act((uint32_t)matched, w.tp.ctx[t]); }
    score_round(w, t, decision, R);
  }
  R.evals = ev; return R;
}

// ---------- U1: uncapped exact posterior (reference, violates the cap) ----------
static Result runU1(const World& w, bool recheck) {
  Result R; long long ev = 0; int budget = B;
  std::vector<uint32_t> sup(N); std::vector<double> wt(N, 1.0);
  for (uint32_t i = 0; i < N; i++) sup[i] = i;
  std::set<std::tuple<int,int,int>> seen; std::vector<int> boughtEpoch; int rot = 0;
  auto apply_reply = [&](int p, int o) {
    std::vector<uint32_t> ns; std::vector<double> nw; ev += (long long)sup.size();
    for (size_t a = 0; a < sup.size(); a++) if (resp(sup[a], p) == o) { ns.push_back(sup[a]); nw.push_back(wt[a]); }
    if (ns.empty()) {  // reset: drop all evidence except the newest reply
      seen.clear(); boughtEpoch.clear(); ev += N;
      for (uint32_t i = 0; i < N; i++) if (resp(i, p) == o) { ns.push_back(i); nw.push_back(1.0); }
    }
    sup.swap(ns); wt.swap(nw); boughtEpoch.push_back(p);
  };
  for (int t = 0; t < T; t++) {
    int rc = 0, m0 = w.menu0(t), x = w.tp.ctx[t];
    const Reading& q = w.tp.rd[t];
    if (q.has) {
      int v = w.reading_val(t); auto key = std::make_tuple(q.src, q.probe, v);
      if (!seen.count(key)) {  // copies counted once
        seen.insert(key); ev += (long long)sup.size();
        for (size_t a = 0; a < sup.size(); a++) wt[a] *= (resp(sup[a], q.probe) == v) ? 0.7 : 0.1;
      }
    }
    bool rechecked = false; int decision = -1;
    for (;;) {
      double mass[4] = {0, 0, 0, 0}, tot = 0; ev += (long long)sup.size();
      for (size_t a = 0; a < sup.size(); a++) { mass[act(sup[a], x)] += wt[a]; tot += wt[a]; }
      int best = 0; for (int a = 1; a < 4; a++) if (mass[a] > mass[best]) best = a;
      bool confident = mass[best] >= 0.8 * tot;
      if (confident) {
        if (recheck && !rechecked && budget > 0 && rc < K) {
          int p = m0 + (rot++ % 16); int o = resp(w.active(t), p);
          budget--; rc++; R.checks++; R.cost += C; rechecked = true; apply_reply(p, o); continue;
        }
        decision = best; break;
      }
      int nextp = -1;
      for (int p = m0; p < m0 + 16; p++) if (std::find(boughtEpoch.begin(), boughtEpoch.end(), p) == boughtEpoch.end()) { nextp = p; break; }
      if (nextp >= 0 && budget > 0 && rc < K) {
        int o = resp(w.active(t), nextp); budget--; rc++; R.checks++; R.cost += C; apply_reply(nextp, o); continue;
      }
      break;
    }
    score_round(w, t, decision, R);
  }
  R.evals = ev; return R;
}

int main() {
  RESP.resize(N); ACT.resize(N);
  for (uint32_t i = 0; i < N; i++) {
    uint64_t r = 0; for (int p = 0; p < 32; p++) r |= (uint64_t)gen_entry(i, p) << (2 * p);
    uint16_t a = 0; for (int x = 0; x < 8; x++) a |= (uint16_t)(gen_entry(i, 32 + x) << (2 * x));
    RESP[i] = r; ACT[i] = a;
  }
  // F-d: identifiability by the 16 layout-A replies, on the DISC tapes
  long long others = 0, action_ambiguous = 0;
  for (int ep = 0; ep < NEP; ep++) {
    Tape tp = make_tape(DISC, ep); uint64_t sig = RESP[tp.rule0] & 0xFFFFFFFFULL; bool amb = false;
    for (uint32_t i = 0; i < N; i++) if (i != tp.rule0 && (RESP[i] & 0xFFFFFFFFULL) == sig) { others++; if (ACT[i] != ACT[tp.rule0]) amb = true; }
    if (amb) action_ambiguous++;
  }
  printf("# Fd\tepisodes\t%d\tother_rules_matching_16_A_replies\t%lld\tepisodes_action_ambiguous\t%lld\n", NEP, others, action_ambiguous);
  printf("family\tpolicy\tmean_cost\tse\tmistakes\twaits\tchecks\tmean_evals\tmax_evals\tfound\tfound_right\n");
  for (int f = 0; f < 4; f++) {
    const char* pn[] = {"K0", "K1", "U1a", "U1b"};
    for (int pi = 0; pi < 4; pi++) {
      double s = 0, s2 = 0; long long mi = 0, wa = 0, ch = 0, evs = 0, evmax = 0; int fo = 0, fr = 0;
      for (int ep = 0; ep < NEP; ep++) {
        World w{f, make_tape(f, ep)};
        Result R = pi == 0 ? runK0(w) : pi == 1 ? runK1(w) : runU1(w, pi == 3);
        s += R.cost; s2 += (double)R.cost * R.cost; mi += R.mistakes; wa += R.waits; ch += R.checks;
        evs += R.evals; evmax = std::max(evmax, R.evals); fo += R.found; fr += R.found_right;
      }
      double mean = s / NEP, var = (s2 / NEP - mean * mean) * NEP / (NEP - 1);
      printf("%s\t%s\t%.4f\t%.4f\t%.4f\t%.4f\t%.4f\t%.1f\t%lld\t%d\t%d\n", FNAME[f], pn[pi], mean,
             std::sqrt(var / NEP), (double)mi / NEP, (double)wa / NEP, (double)ch / NEP,
             (double)evs / NEP, evmax, fo, fr);
      fflush(stdout);
    }
  }
  return 0;
}
