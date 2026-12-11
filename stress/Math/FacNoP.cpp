#include "../common.h"
#include "../../codebook/Math/FacNoP.cpp"
int main() {
  for (auto [p, k] : vec<pii>{{2, 1}, {2, 5}, {3, 1}, {3, 3}, {5, 2}, {7, 1}, {11, 2}, {13, 1}}) {
    i64 pk = 1; for (int i = 0; i < k; i++) pk *= p;
    auto F = fac_no_p(p, pk);
    i64 r = 1, e = 0;
    for (i64 n = 0; n <= 3000; n++) {
      if (n) { i64 x = n; while (x % p == 0) x /= p, e++; r = r * (x % pk) % pk; }
      auto [gr, ge] = F(n);
      CHECK(gr == r && ge == e, << p << '^' << k << " n=" << n);
    }
  }
  return report();
}
