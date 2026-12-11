#include "../common.h"
#include "../../codebook/Graph/CentroidDecomp.cpp"
int main() {
  for (int t = 0; t < 2000; t++) {
    int n = rnd(1, 40); CD c; c.init(n);
    vec<vec<int>> g(n), d(n, vec<int>(n, -1));
    for (int i = 1; i < n; i++) {
      int p = rnd(0, i - 1);
      c.add_edge(i, p), g[i].push_back(p), g[p].push_back(i);
    }
    c.build();
    for (int s = 0; s < n; s++) { // brute distances
      queue<int> q; q.push(s), d[s][s] = 0;
      while (!empty(q)) {
        int u = q.front(); q.pop();
        for (int v : g[u]) if (d[s][v] < 0)
          d[s][v] = d[s][u] + 1, q.push(v);
      }
    }
    vec<int> sz(n);
    for (int v = 0; v < n; v++) { // walk up centroid tree
      CHECK(c.dep[v] == (c.pa[v] < 0 ? 0 : c.dep[c.pa[v]] + 1));
      for (int a = v; a >= 0; a = c.pa[a]) {
        sz[a]++;
        CHECK(c.dis[v][c.dep[a]] == d[v][a], << "t=" << t);
      }
    }
    for (int v = 0; v < n; v++) if (c.pa[v] >= 0)
      CHECK(2 * sz[v] <= sz[c.pa[v]]); // centroid halves
    CHECK(c.dep[c.pa.size() ? int(ranges::find(c.pa, -1) -
        begin(c.pa)) : 0] == 0);
    CHECK(ranges::count(c.pa, -1) == 1);
    CHECK(ranges::max(c.dep) < c.lg);
  }
  return report();
}
