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
  // m = 0: exact u128 result (here up to n * (2^31)^2 ~ 9e20, and near 7.8e25 with n = 2e4 at the end)
  for (int t = 0; t < 300; t++) {
    int n = t < 299 ? rnd(1, 200) : 20000, m = t < 299 ? rnd(1, 200) : 20000; i64 hi = t % 2 ? INT_MAX : rnd(1, 1000);
    vec<int> a(n), b(m); for (auto& x : a) x = rnd(0, hi); for (auto& x : b) x = rnd(0, hi);
    if (t == 299) ranges::fill(a, INT_MAX), ranges::fill(b, INT_MAX); // c[mid] = 2e4 * (2^31 - 1)^2 ~ 9.2e22
    vec<u128> c(n + m - 1);
    if (t < 299) { for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) c[i + j] += u128(a[i]) * b[j]; }
    else for (int k = 0; k < n + m - 1; k++) c[k] = u128(min(k, n - 1) - max(0, k - m + 1) + 1) * INT_MAX * INT_MAX;
    CHECK(MulAnyMod(a, b) == c, << "exact t=" << t);
  }
  return report();
}
