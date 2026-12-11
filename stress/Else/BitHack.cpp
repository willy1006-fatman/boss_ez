#include "../common.h"
#include "../../codebook/Else/BitHack.cpp"
int main() {
  for (int k = 1; k <= 12; k++) { // all k-bit subsets of 16 bits, in order
    i64 v = (1ll << k) - 1;
    for (i64 w = v + 1; w < (1 << 16); w++) if (popcount(u64(w)) == k) {
      i64 nx = next_perm(v); CHECK(nx == w, << v); v = w; }
  }
  for (int t = 0; t < 100000; t++) {
    i64 v = rng() >> rnd(2, 62); if (!v) v = 1;
    i64 w = v + 1; while (popcount(u64(w)) != popcount(u64(v))) w++;
    if (__builtin_clzll(v) > 2) CHECK(next_perm(v) == w, << v);
  }
  return report();
}
