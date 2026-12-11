#include "../common.h"
#include "../../codebook/Graph/EdgeBCC.cpp"
// connectivity of n vertices using edges es except mask
vec<int> comp(int n, const vec<pii>& es, auto&& skip) {
  vec<int> c(n); iota(ALL(c), 0);
  for (int it = 0; it < n; it++)
    for (int i = 0; i < ssize(es); i++) if (!skip(i)) {
      auto [u, v] = es[i]; c[u] = c[v] = min(c[u], c[v]); }
  return c;
}
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = rnd(1, 8); EBCC b; b.init(n);
    vec<pii> es; // multi-edges allowed
    for (int i = 0, m = rnd(0, 12); i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u != v) es.emplace_back(u, v), b.add_edge(u, v);
    }
    b.build();
    auto c0 = comp(n, es, [](int) { return false; });
    for (int e = 0; e < ssize(es); e++) {
      auto c = comp(n, es, [&](int i) { return i == e; });
      CHECK(bool(b.is_bridge[e]) ==
          (c[es[e].first] != c[es[e].second]), << "t=" << t);
    }
    auto c = comp(n, es, [&](int i) { return b.is_bridge[i]; });
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
      CHECK((c[i] == c[j]) == (b.bcc_id[i] == b.bcc_id[j]));
  }
  return report();
}
