// Falsifier M1, attack 5: are the first outputs of mt19937_64 under CONSECUTIVE
// integer seeds (the fresh-seed formula 4000000000000 + 10000000*(64*f+layout) + k)
// distributed like independent uniforms?  For output position j = 0..23 over N
// consecutive seeds: frequency of u < .56 (block state 00) and u >= .64 (state 11),
// as binomial z scores, and the same after pooling positions 0..3 (the four block
// draws of a fresh tape). Uses the same u() as the archived Gen.
// usage: seed_bias BASE_SEED N
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <random>
int main(int argc, char** argv) {
  if (argc != 3) return 2;
  uint64_t base = strtoull(argv[1], nullptr, 10); long N = atol(argv[2]);
  const int J = 24; long lo[J] = {0}, hi[J] = {0}; long both00 = 0, w00 = 0;
  for (long k = 0; k < N; k++) { std::mt19937_64 g(base + (uint64_t)k); int prev = -1;
    for (int j = 0; j < J; j++) { double u = (g() >> 11) * 0x1.0p-53; lo[j] += u < .56; hi[j] += u >= .64; if (j < 4) { int s = u < .56 ? 0 : u < .60 ? 1 : u < .64 ? 2 : 3; if (j == 1 && prev == 0 && s == 0) both00++; if (j == 0) w00 += s == 0; prev = s; } } }
  printf("{\"base_seed\": %llu, \"n_seeds\": %ld, \"positions\": [", (unsigned long long)base, N);
  double worst = 0; long plo = 0, phi = 0;
  for (int j = 0; j < J; j++) { double zl = (lo[j] - .56 * N) / sqrt(.56 * .44 * N), zh = (hi[j] - .36 * N) / sqrt(.36 * .64 * N); if (fabs(zl) > worst) worst = fabs(zl); if (fabs(zh) > worst) worst = fabs(zh); if (j < 4) { plo += lo[j]; phi += hi[j]; }
    printf("%s{\"j\": %d, \"f00\": %.6f, \"z00\": %.2f, \"f11\": %.6f, \"z11\": %.2f}", j ? ", " : "", j, (double)lo[j] / N, zl, (double)hi[j] / N, zh); }
  printf("],\n \"pooled_first_four\": {\"f00\": %.6f, \"z00\": %.2f, \"f11\": %.6f, \"z11\": %.2f}, \"pair_00_00_first_two\": {\"f\": %.6f, \"z\": %.2f}, \"largest_abs_z\": %.2f}\n",
         (double)plo / (4 * N), (plo - .56 * 4 * N) / sqrt(.56 * .44 * 4 * N), (double)phi / (4 * N), (phi - .36 * 4 * N) / sqrt(.36 * .64 * 4 * N), (double)both00 / N, (both00 - .3136 * N) / sqrt(.3136 * .6864 * N), worst);
  return 0; }
