#include "../common.h"
#include "../../codebook/Graph/DominatorTree.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = rnd(1, 9), s = rnd(0, n - 1);
    DominatorTree d; d.init(n);
    vec<pii> es;
    for (int i = 0, m = rnd(0, 20); i < m; i++)
      es.emplace_back(rnd(0, n - 1), rnd(0, n - 1));
    for (auto [u, v] : es) d.add_edge(u, v);
    d.build(s);
    auto reach = [&](int ban) { // reachable from s avoiding ban
      vec<char> r(n); if (s == ban) return r;
      r[s] = 1;
      for (int it = 0; it < n; it++) for (auto [u, v] : es)
        if (r[u] && v != ban) r[v] = 1;
      return r;
    };
    auto r0 = reach(-1);
    vec<vec<char>> dom(n, vec<char>(n)); // dom[v][u]: u dom v
    for (int u = 0; u < n; u++) {
      auto r = reach(u);
      for (int v = 0; v < n; v++) dom[v][u] = r0[v] && !r[v];
    }
    for (int v = 0; v < n; v++) {
      if (!r0[v]) { CHECK(d.dom[v] == -1); continue; }
      if (v == s) { CHECK(d.dom[v] == s); continue; }
      int best = -1, bc = -1; // idom: strict dom, most doms
      for (int u = 0; u < n; u++) if (u != v && dom[v][u]) {
        int c = ranges::count(dom[u], 1);
        if (c > bc) bc = c, best = u;
      }
      CHECK(d.dom[v] == best, << "t=" << t << " v=" << v);
    }
  }
  return report();
}
