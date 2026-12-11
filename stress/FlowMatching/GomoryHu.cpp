#include "../common.h"
#include "../../codebook/FlowMatching/Dinic.cpp"
#include "../../codebook/FlowMatching/GomoryHu.cpp"
int main() {
  for (int t = 0; t < 2000; t++) {
    int n = rnd(1, 7);
    vec<tuple<int, int, i64>> es;
    for (int i = 0, m = rnd(0, 14); i < m; i++)
      es.emplace_back(rnd(0, n - 1), rnd(0, n - 1), rnd(0, 9));
    Dinic<i64> d; d.init(n);
    for (auto [u, v, c] : es) d.add_edge(u, v, c), d.add_edge(v, u, c);
    auto tr = GomoryHu(d);
    CHECK(ssize(tr) == n - 1);
    vec<vec<pair<int, i64>>> g(n);
    for (auto [a, b, w] : tr) g[a].emplace_back(b, w), g[b].emplace_back(a, w);
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) {
      i64 cut = LLONG_MAX;
      for (int m = 0; m < 1 << n; m++) if ((m >> a & 1) && !(m >> b & 1)) {
        i64 c = 0;
        for (auto [u, v, w] : es) if ((m >> u & 1) != (m >> v & 1)) c += w;
        cut = min(cut, c);
      }
      auto dfs = [&](auto&& self, int u, int p, i64 mn) -> i64 {
        if (u == b) return mn;
        for (auto [v, w] : g[u]) if (v != p)
          if (i64 r = self(self, v, u, min(mn, w)); r >= 0) return r;
        return -1;
      };
      CHECK(dfs(dfs, a, -1, LLONG_MAX) == cut, << "t=" << t);
    }
  }
  return report();
}
