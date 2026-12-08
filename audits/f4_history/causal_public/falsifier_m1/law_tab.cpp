// Falsifier M1, attack 2: law fidelity, measured on the archived generator itself.
// Includes planner_scaled.hpp unmodified (its main renamed) and calls the original
// generate(0, index) for fresh indices, then tabulates every modelling step the M1
// recursion relies on, and every side channel it ignores:
//   arrival hazards; usable probability; view likelihoods; independence of the
//   contradiction entry, copy entry, delay, duplicate and late conflict from the
//   world and from the content; the form of duplicate / conflict packets; order of
//   packets; independence of arrivals across groups; the paid-outcome tape.
// Each line is a binomial test against the value the recursion assumes.
// usage: law_tab N_TAPES FIRST_INDEX > law_tab.json
#define main archived_main
#include "planner_scaled.hpp"
#undef main
#include <vector>

struct Bn { long k = 0, n = 0; };
static vector<string> lines; static double worstz = 0; static string worstname;
static void rep(const string& name, Bn b, double p0) {
  double ph = b.n ? (double)b.k / b.n : 0, se = b.n ? sqrt(p0 * (1 - p0) / b.n) : 0, z = se > 0 ? (ph - p0) / se : 0;
  char buf[512]; snprintf(buf, sizeof buf, " {\"test\": \"%s\", \"k\": %ld, \"n\": %ld, \"observed\": %.6f, \"assumed\": %.6f, \"z\": %.2f}", name.c_str(), b.k, b.n, ph, p0, z);
  lines.push_back(buf); if (fabs(z) > fabs(worstz)) { worstz = z; worstname = name; }
}
static void add(Bn& b, bool ok) { b.n++; b.k += ok; }
static bool same(const Packet& a, const Packet& b) { if (a.stamp != b.stamp || a.gid != b.gid || a.q != b.q || a.n != b.n) return false; for (int j = 0; j < a.n; j++) if (a.id[j] != b.id[j] || a.z[j] != b.z[j]) return false; return true; }
static bool flipped0(const Packet& a, const Packet& b) { if (a.stamp != b.stamp || a.gid != b.gid || a.q != b.q || a.n != b.n) return false; for (int j = 0; j < a.n; j++) if (a.id[j] != b.id[j] || b.z[j] != (a.id[j] == 0 ? -a.z[j] : a.z[j])) return false; return true; }

int main(int argc, char** argv) {
  if (argc != 3) { fprintf(stderr, "usage: law_tab N_TAPES FIRST_INDEX\n"); return 2; }
  long N = atol(argv[1]); int first = atoi(argv[2]);
  ck(first >= 30000 && first + N < 2000000000L, "index range must avoid the original seeds and int overflow");
  Bn blk[4], d0, d1, d2, never, qb[8], contra, contra_z0ok, contra_z0bad, contra_bit1, contra_bit0, contra_agree, contra_dis, contra_del, copy, copy_bit1, copy_z0ok, copy_agree;
  Bn v_pp, v_mm, v_dis, lv_pp, lv_mm, c_pp, c_mm, dup, conf, dup_bit1, conf_bit1, dup_z0ok, conf_z0ok, dup_invalid, conf_invalid, dup_conf, conf_agree, dup_agree;
  Bn post_pp, post_pp_copy, post_pp_dup, post_pp_conf, post_pp_del1, post_pp_del2, post_mm, post_inv, post_dis, post_none, post_pp_nextlate, post_inv_pp_raw;
  Bn nx_after0, nx_afternever, nx_afterlate, pz0, pzok, pz2_0, pz2_bad, pz_across;
  Bn del1_bit1, del_z0ok, d0_bit1;
  long badform = 0, badorder = 0, unexpected = 0, changes = 0, npk = 0, maxpk = 0, late_extra = 0;
  for (long k = 0; k < N; k++) {
    Tape a = generate(0, first + (int)k);
    changes += a.changes; int w = a.worlds[0];
    for (int b = 0; b < 4; b++) { int s = (w >> (2 * b)) & 3; for (int x = 0; x < 4; x++) add(blk[x], s == x); }
    int arrival[T]; Packet firstp[T]; for (int g = 0; g < T; g++) arrival[g] = -1;
    int ndup[T] = {0}, nconf[T] = {0};
    for (int t = 0; t < T; t++) { npk += a.in[t].n; maxpk = max<long>(maxpk, a.in[t].n);
      int lastgid = -1;
      for (int i = 0; i < a.in[t].n; i++) { const Packet& p = a.in[t].packets[i];
        if (p.gid < lastgid) badorder++; lastgid = p.gid; // packets of a tick are ordered by generation tick
        if (p.stamp != p.gid || p.stamp > t || p.stamp < t - 3) unexpected++;
        int g = p.gid;
        if (arrival[g] < 0) { arrival[g] = t; firstp[g] = p; if (!(p.n >= 2 && p.n <= 4 && p.id[0] == 0 && p.id[1] == 1)) badform++; for (int j = 2; j < p.n; j++) if (p.id[j] != 0 || abs(p.z[j]) != 1 || abs(p.z[j]) != abs(p.z[0])) badform++; }
        else { if (t != arrival[g] + 1) late_extra++;
          if (same(firstp[g], p)) { ndup[g]++; if (nconf[g]) badorder++; } // duplicate precedes the conflict copy
          else if (flipped0(firstp[g], p)) nconf[g]++;
          else badform++; } } }
    for (int g = 0; g < T; g++) {
      int del = arrival[g] < 0 ? -1 : arrival[g] - g;
      if (g <= 5) { add(d0, del == 0); if (del != 0) { add(d1, del == 1); if (del != 1) add(d2, del == 2); } add(never, del < 0); }
      if (g + 1 <= 5) { bool nx0 = arrival[g + 1] == g + 1; if (del == 0) add(nx_after0, nx0); else if (del < 0) add(nx_afternever, nx0); else add(nx_afterlate, nx0); }
      if (del < 0) { if (g <= 5) for (int q = 0; q < Q; q++) add(post_none, signbit(w, q) > 0); continue; }
      const Packet& p = firstp[g]; int tr = signbit(w, p.q); bool bit1 = tr > 0; int z0 = p.z[0], z1 = p.z[1];
      bool hasct = false, hascp = false; for (int j = 2; j < p.n; j++) { if (p.z[j] == -z0) hasct = true; else hascp = true; }
      // reimplemented validity rule
      int zz[2] = {0, 0}; bool valid = true; for (int j = 0; j < p.n && valid; j++) { if (zz[p.id[j]] && zz[p.id[j]] != p.z[j]) valid = false; else zz[p.id[j]] = p.z[j]; }
      if (valid != !hasct) badform++;
      for (int q = 0; q < Q; q++) add(qb[q], p.q == q);
      add(contra, hasct); add(z0 == tr ? contra_z0ok : contra_z0bad, hasct); add(bit1 ? contra_bit1 : contra_bit0, hasct); add(z0 == z1 ? contra_agree : contra_dis, hasct); if (del > 0) add(contra_del, hasct);
      add(copy, hascp); if (bit1) add(copy_bit1, hascp); if (z0 == tr) add(copy_z0ok, hascp); if (z0 == z1) add(copy_agree, hascp);
      add(v_pp, z0 == tr && z1 == tr); add(v_mm, z0 == -tr && z1 == -tr); add(v_dis, z0 != z1);
      add(lv_pp, valid && z0 == tr && z1 == tr); add(lv_mm, valid && z0 == -tr && z1 == -tr);
      if (hasct) { add(c_pp, z0 == tr && z1 == tr); add(c_mm, z0 == -tr && z1 == -tr); }
      add(del1_bit1, false); // placeholder count of first arrivals
      if (del > 0) { add(del_z0ok, z0 == tr); add(d0_bit1, bit1); }
      if (arrival[g] + 1 < T) { bool du = ndup[g] > 0, co = nconf[g] > 0; if (ndup[g] > 1 || nconf[g] > 1) badform++;
        add(dup, du); add(conf, co); if (bit1) { add(dup_bit1, du); add(conf_bit1, co); } if (z0 == tr) { add(dup_z0ok, du); add(conf_z0ok, co); } if (!valid) { add(dup_invalid, du); add(conf_invalid, co); } if (du) add(dup_conf, co); if (z0 == z1) { add(conf_agree, co); add(dup_agree, du); }
        if (valid && z0 > 0 && z1 > 0) { if (du) add(post_pp_dup, bit1); if (co) add(post_pp_conf, bit1); }
      } else if (ndup[g] || nconf[g]) badform++;
      if (valid && z0 > 0 && z1 > 0) { add(post_pp, bit1); if (hascp) add(post_pp_copy, bit1); if (del == 1) add(post_pp_del1, bit1); if (del == 2) add(post_pp_del2, bit1); if (g + 1 <= 5 && arrival[g + 1] != g + 1) add(post_pp_nextlate, bit1); }
      if (valid && z0 < 0 && z1 < 0) add(post_mm, bit1);
      if (!valid) { add(post_inv, bit1); if (z0 > 0 && z1 > 0) add(post_inv_pp_raw, bit1); }
      if (valid && z0 != z1) add(post_dis, bit1);
    }
    for (int t = 0; t < T; t++) for (int q = 0; q < Q; q++) { int tr = signbit(w, q), x = a.z[t][0][q], y = a.z[t][1][q];
      add(pz0, x == 0); if (x) add(pzok, x == tr); add(pz0, y == 0); if (y) add(pzok, y == tr);
      if (x == 0) add(pz2_0, y == 0); if (x && x != tr && y) add(pz2_bad, y != tr);
      if (t + 1 < T) { int u = a.z[t + 1][0][q]; if (x && x != tr && u) add(pz_across, u != tr); } }
  }
  const double p_pp = .75 * .85 * .85 + .25 * .15 * .15, p_mm = .25 * .85 * .85 + .75 * .15 * .15, post = .4 * p_pp / (.4 * p_pp + .6 * p_mm), postm = .4 * p_mm / (.4 * p_mm + .6 * p_pp);
  const double pr[4] = {.56, .04, .04, .36};
  for (int x = 0; x < 4; x++) rep("block prior state " + to_string(x), blk[x], pr[x]);
  rep("first arrival at its own tick (hazard now)", d0, .525); rep("arrives next tick given not yet seen (hazard 1)", d1, .1125 / .475); rep("arrives two ticks late given not seen (hazard 2)", d2, .1125 / .3625); rep("group never seen (stamps 0..5)", never, .25);
  for (int q = 0; q < Q; q++) rep("queried bit uniform, bit " + to_string(q), qb[q], .125);
  rep("contradiction entry present", contra, .12); rep("contradiction | child0 correct", contra_z0ok, .12); rep("contradiction | child0 wrong", contra_z0bad, .12); rep("contradiction | bit set", contra_bit1, .12); rep("contradiction | bit clear", contra_bit0, .12); rep("contradiction | children agree", contra_agree, .12); rep("contradiction | children disagree", contra_dis, .12); rep("contradiction | delayed", contra_del, .12);
  rep("copy entry present", copy, .25); rep("copy | bit set", copy_bit1, .25); rep("copy | child0 correct", copy_z0ok, .25); rep("copy | children agree", copy_agree, .25);
  rep("children by position both equal the bit", v_pp, p_pp); rep("children by position both opposite", v_mm, p_mm); rep("children by position disagree", v_dis, 1 - p_pp - p_mm);
  rep("legal view: valid and both equal the bit", lv_pp, .88 * p_pp); rep("legal view: valid and both opposite", lv_mm, .88 * p_mm);
  rep("contradictory group: children by position both equal the bit", c_pp, p_pp); rep("contradictory group: children by position both opposite", c_mm, p_mm);
  rep("child0 correct | delayed", del_z0ok, .75 * .85 + .25 * .15); rep("bit set | delayed first arrival", d0_bit1, .4);
  rep("duplicate one tick after first arrival", dup, .35); rep("duplicate | bit set", dup_bit1, .35); rep("duplicate | child0 correct", dup_z0ok, .35); rep("duplicate | invalid group", dup_invalid, .35); rep("duplicate | children agree", dup_agree, .35);
  rep("late conflict one tick after first arrival", conf, .25); rep("conflict | bit set", conf_bit1, .25); rep("conflict | child0 correct", conf_z0ok, .25); rep("conflict | invalid group", conf_invalid, .25); rep("conflict | children agree", conf_agree, .25); rep("conflict | duplicate also sent", dup_conf, .25);
  rep("P(bit set | valid ++ view)", post_pp, post); rep("P(bit set | valid ++ view, copy entry)", post_pp_copy, post); rep("P(bit set | valid ++ view, duplicate follows)", post_pp_dup, post); rep("P(bit set | valid ++ view, conflict follows)", post_pp_conf, post); rep("P(bit set | valid ++ view, delay 1)", post_pp_del1, post); rep("P(bit set | valid ++ view, delay 2)", post_pp_del2, post); rep("P(bit set | valid ++ view, next group not on time)", post_pp_nextlate, post);
  rep("P(bit set | valid -- view)", post_mm, postm); rep("P(bit set | invalid group)", post_inv, .4); rep("P(bit set | invalid group, raw children ++)", post_inv_pp_raw, post); rep("P(bit set | valid, children disagree)", post_dis, .4); rep("P(any bit set | group never seen)", post_none, .4);
  rep("next group on time | this group on time", nx_after0, .525); rep("next group on time | this group never seen", nx_afternever, .525); rep("next group on time | this group late", nx_afterlate, .525);
  rep("paid outcome erased", pz0, .15); rep("paid outcome correct | not erased", pzok, .85); rep("second attempt erased | first erased (same tick, same bit)", pz2_0, .15); rep("second attempt wrong | first wrong (same tick, same bit)", pz2_bad, .15); rep("next tick first attempt wrong | this tick wrong (same bit)", pz_across, .15);
  printf("{\"tapes\": %ld, \"first_index\": %d, \"seed_of_first\": %ld, \"world_changes\": %ld, \"packets\": %ld, \"max_packets_in_a_tick\": %ld,\n", N, first, 91000000L + first, changes, npk, maxpk);
  printf(" \"packets_not_of_the_form_children_copy_contradiction_or_exact_duplicate_or_child0_flip\": %ld, \"order_violations\": %ld, \"stamp_gid_violations\": %ld, \"repeat_packets_not_exactly_one_tick_after_first\": %ld,\n", badform, badorder, unexpected, late_extra);
  printf(" \"largest_abs_z\": %.2f, \"largest_abs_z_test\": \"%s\", \"tests\": [\n", fabs(worstz), worstname.c_str());
  for (size_t i = 0; i < lines.size(); i++) { if (lines[i].find("placeholder") != string::npos) continue; printf("%s%s\n", lines[i].c_str(), i + 1 < lines.size() ? "," : ""); }
  printf(" ]}\n"); return 0;
}
