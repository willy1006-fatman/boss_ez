#include "../common.h"
#include "../../codebook/FlowMatching/MCMF.cpp"
// reference: augment one unit at a time along Bellman-Ford
// shortest paths; returns min cost for each flow value
vec<i64> ref(int n, auto& es, int s, int t) {
  struct E { int to, rev; i64 cap, cost; };
  vec<vec<E>> g(n);
  for (auto [u, v, c, w] : es) {
    g[u].push_back({int(v), int(size(g[v])) + (u == v), c, w});
    g[v].push_back({int(u), int(size(g[u])) - 1, 0, -w});
  }
  vec<i64> res{0};
  while (true) {
    vec<i64> d(n, LLONG_MAX); vec<pii> pr(n, {-1, -1}); d[s] = 0;
    for (int it = 0; it < n; it++) for (int u = 0; u < n; u++)
      if (d[u] < LLONG_MAX) for (int i = 0; i < ssize(g[u]); i++)
        if (auto& e = g[u][i]; e.cap && d[u] + e.cost < d[e.to])
          d[e.to] = d[u] + e.cost, pr[e.to] = {u, i};
    if (d[t] == LLONG_MAX) return res;
    for (int v = t; v != s; v = pr[v].first) {
      auto& e = g[pr[v].first][pr[v].second];
      e.cap--, g[e.to][e.rev].cap++;
    }
    res.push_back(res.back() + d[t]);
  }
}
int main() {
  for (int it = 0; it < 4000; it++) {
    int n = rnd(2, 7), s = rnd(0, n - 1), t = rnd(0, n - 2);
    if (t >= s) t++;
    vec<array<i64, 4>> es; // costs >= 0: no negative cycles
    for (int i = 0, m = rnd(0, 14); i < m; i++)
      es.push_back({rnd(0, n - 1), rnd(0, n - 1), rnd(0, 4), rnd(0, 9)});
    MCMF<i64, i64> f; f.init(n);
    for (auto [u, v, c, w] : es) f.add_edge(u, v, c, w);
    auto want = ref(n, es, s, t);
    vec<i64> got{0};
    for (auto [df, c] : f.min_cost_flow(s, t))
      for (i64 k = 0; k < df; k++) got.push_back(got.back() + c);
    CHECK(got == want, << "it=" << it);
  }
  return report();
}
