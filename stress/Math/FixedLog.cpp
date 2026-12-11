#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/FixedLog.cpp"
using T = Mint<0>;
bool isp(int p) { for (int d = 2; d * d <= p; d++) if (p % d == 0) return false; return p > 1; }
int root(int P) {
  vec<int> f; int n = P - 1;
  for (int q = 2; q * q <= n; q++) if (n % q == 0) { f.push_back(q); while (n % q == 0) n /= q; }
  if (n > 1) f.push_back(n);
  for (int g = 1; ; g++) {
    bool ok = true;
    for (int q : f) ok &= T(g).pow((P - 1) / q) != T(1);
    if (ok) return g;
  }
}
int main() {
  vec<int> ps;
  for (int p = 2; p < 2000; p++) if (isp(p)) ps.push_back(p);
  for (int t = 0; t < 40; t++) { int p; do p = rnd(1e8, 1e9); while (!isp(p)); ps.push_back(p); }
  for (int P : ps) {
    T::mod = P; int g = root(P); T::g = g; FixedLog<T> L;
    for (int q = 0; q < min(P - 1, 2000); q++) {
      int x = P < 2000 ? q + 1 : rnd(1, P - 1), r = L(x);
      CHECK(0 <= r && r < max(P - 1, 1) && T(g).pow(r) == T(x), << P << ' ' << x);
    }
  }
  return report();
}
