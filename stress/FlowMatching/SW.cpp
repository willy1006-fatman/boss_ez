#include "../common.h"
#include "../../codebook/FlowMatching/SW.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(2, 9);
    vec<tuple<int, int, i64>> es;
    for (int i = 0, m = rnd(0, 20); i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u != v) es.emplace_back(u, v, rnd(0, 9));
    }
    SW<i64> sw(n);
    for (auto [u, v, w] : es) sw.add_edge(u, v, w);
    auto cutw = [&](int m) {
      i64 c = 0;
      for (auto [u, v, w] : es) if ((m >> u & 1) != (m >> v & 1)) c += w;
      return c;
    };
    i64 best = LLONG_MAX;
    for (int m = 1; m + 1 < 1 << n; m++) best = min(best, cutw(m));
    CHECK(sw.solve() == best, << "t=" << t);
    int m = 0;
    for (int x : sw.cut) m |= 1 << x;
    CHECK(m != 0 && m != (1 << n) - 1 && cutw(m) == best, << "t=" << t);
  }
  return report();
}
