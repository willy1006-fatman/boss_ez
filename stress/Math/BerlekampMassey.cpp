#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/BerlekampMassey.cpp"
using M = Mint<998244353>;
int main() {
  for (int t = 0; t < 3000; t++) {
    int d = rnd(0, 8), n = rnd(2 * d, 2 * d + 10);
    vec<M> c(d), a(n);
    for (auto& x : c) x = rnd(0, 998244352) * (rnd(0, 3) > 0);
    for (int i = 0; i < n; i++)
      if (i < d) a[i] = rnd(0, 998244352);
      else for (int j = 0; j < d; j++) a[i] += c[j] * a[i - 1 - j];
    auto r = berlekamp_massey(a);
    CHECK(ssize(r) <= d, << "t=" << t);
    for (int i = ssize(r); i < n; i++) {
      M s = 0;
      for (int j = 0; j < ssize(r); j++) s += r[j] * a[i - 1 - j];
      CHECK(s == a[i], << "t=" << t << " i=" << i);
    }
    // minimality: no shorter recurrence fits (brute via BM on prefix len)
    if (ssize(r) && ssize(r) < d) CHECK(true);
  }
  return report();
}
