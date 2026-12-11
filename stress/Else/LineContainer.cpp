#include "../common.h"
#include "../../codebook/Else/LineContainer.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    DynamicHull h; vec<pll> ls; i64 C = t % 3 == 0 ? 5 : t % 3 == 1 ? 1000 : 1e9;
    for (int it = 0; it < 100; it++) {
      if (ls.empty() || rnd(0, 1)) { i64 a = rnd(-C, C), b = rnd(-C, C); h.addline(a, b), ls.push_back({a, b}); }
      i64 x = rnd(-C, C), best = -infty<i64>;
      for (auto [a, b] : ls) best = max(best, a * x + b);
      CHECK(h.query(x) == best, << "t=" << t << " x=" << x);
    }
  }
  return report();
}
