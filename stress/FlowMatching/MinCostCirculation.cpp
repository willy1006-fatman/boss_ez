#include "../common.h"
#include "../../codebook/FlowMatching/MinCostCirculation.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = rnd(1, 5), m = rnd(0, 6);
    vec<array<i64, 4>> es(m);
    for (auto& [u, v, c, w] : es)
      u = rnd(0, n - 1), v = rnd(0, n - 1), c = rnd(0, 3), w = rnd(-9, 9);
    MinCostCirculation<i64, i64> mc; mc.init(n);
    for (auto [u, v, c, w] : es) mc.add_edge(u, v, c, w);
    mc.solve(2);
    i64 best = 0; vec<i64> f(m); // brute: every flow vector
    auto go = [&](auto&& self, int i) -> void {
      if (i == m) {
        vec<i64> bal(n); i64 c = 0;
        for (int j = 0; j < m; j++)
          bal[es[j][0]] -= f[j], bal[es[j][1]] += f[j], c += f[j] * es[j][3];
        if (ranges::count(bal, 0) == n) best = min(best, c);
        return;
      }
      for (f[i] = 0; f[i] <= es[i][2]; f[i]++) self(self, i + 1);
    };
    go(go, 0);
    i64 c = 0; vec<i64> bal(n);
    for (int u = 0; u < n; u++) for (auto& e : mc.g[u]) if (e.fcap > 0) {
      CHECK(0 <= e.flow && e.flow <= e.fcap);
      c += e.flow * e.cost, bal[u] -= e.flow, bal[e.to] += e.flow;
    }
    CHECK(ranges::count(bal, 0) == n, << "t=" << t);
    CHECK(c == best, << "t=" << t << " got " << c << " want " << best);
  }
  return report();
}
