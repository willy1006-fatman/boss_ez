#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
#include "../build/Poly_full.cpp"
#include "ph.h"
int main() {
  for (int t = 0; t < 2000; t++) {
    int d = rnd(1, 12); P a = rpoly(d), c = rpoly(d);
    vec<M> s(ALL(a));
    for (int i = d; i < 400; i++) { M v = 0; for (int j = 0; j < d; j++) v += c[j] * s[i - 1 - j]; s.push_back(v); }
    i64 k = rnd(0, 399);
    CHECK(LinearRec(a, c, k) == s[k], << "t=" << t << " k=" << k);
  }
  // huge k: Fibonacci via fast doubling
  P a{0, 1}, c{1, 1}; i64 k = 1e18; M f0 = 0, f1 = 1;
  for (int b = 62; b >= 0; b--) {
    M x = f0 * (f1 * 2 - f0), y = f0 * f0 + f1 * f1;
    f0 = x, f1 = y; if (k >> b & 1) f0 = exchange(f1, f0 + f1);
  }
  CHECK(LinearRec(a, c, k) == f0);
  return report();
}
