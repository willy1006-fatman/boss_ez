#include "../common.h"
#include "../../codebook/Graph/SCC.cpp"
#include "../../codebook/Graph/2SAT.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(1, 5); SAT s; s.init(n);
    vec<pii> cl; // literal x < n: var x, x >= n: not (x - n)
    for (int i = 0, m = rnd(0, 10); i < m; i++)
      cl.emplace_back(rnd(0, 2 * n - 1), rnd(0, 2 * n - 1));
    for (auto [x, y] : cl) s.add_clause(x, y);
    auto val = [&](int x, auto&& a) {
      return x < n ? a(x) : !a(x - n); };
    bool any = false;
    for (int m = 0; m < 1 << n; m++) {
      bool ok = true;
      for (auto [x, y] : cl)
        ok &= val(x, [&](int i) { return m >> i & 1; }) ||
              val(y, [&](int i) { return m >> i & 1; });
      any |= ok;
    }
    bool res = s.solve();
    CHECK(res == any, << "t=" << t);
    if (res) for (auto [x, y] : cl) {
      auto a = [&](int i) { return bool(s.is[i]); };
      CHECK(val(x, a) || val(y, a));
    }
  }
  return report();
}
