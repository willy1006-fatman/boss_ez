#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
#include "../../codebook/Polynomial/Poly.cpp"
#include "../../codebook/Polynomial/MulAnyMod.cpp"
int main() {
  for (int t = 0; t < 500; t++) {
    int mod = t % 3 ? rnd(2, INT_MAX) : rnd(2, 100), n = rnd(1, 200), m = rnd(1, 200);
    vec<int> a(n), b(m); vec<i64> c(n + m - 1);
    for (auto& x : a) x = rnd(0, mod - 1);
    for (auto& x : b) x = rnd(0, mod - 1);
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) c[i + j] = (c[i + j] + i64(a[i]) * b[j]) % mod;
    auto r = MulAnyMod(a, b, mod);
    CHECK(vec<i64>(ALL(r)) == c, << "t=" << t << " mod=" << mod);
  }
  return report();
}
