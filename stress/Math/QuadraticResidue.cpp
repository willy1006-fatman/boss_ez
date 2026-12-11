#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
int main() {
  vec<int> ps{2, 3, 5, 7, 13, 17, 97, 998244353, 1000000007, 2147483647};
  for (int p = 3; ssize(ps) < 200; p += 2) {
    bool ok = true;
    for (int d = 3; d * d <= p; d += 2) if (p % d == 0) { ok = false; break; }
    if (ok) ps.push_back(p);
  }
  for (int P : ps) for (int t = 0; t < 300; t++) {
    int n = P < 300 ? t % P : rnd(0, P - 1);
    i64 e = 1, b = n; // Euler criterion
    for (i64 k = (P - 1) / 2; k; k /= 2, b = b * b % P) if (k & 1) e = e * b % P;
    bool res = P == 2 || n == 0 || e == 1;
    int r = QuadraticResidue(n, P);
    if (!res) CHECK(r == -1, << n << ' ' << P);
    else CHECK(r >= 0 && r < P && i64(r) * r % P == n, << n << ' ' << P);
  }
  return report();
}
