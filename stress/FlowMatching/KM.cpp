#include "../common.h"
#include "../../codebook/FlowMatching/KM.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(1, 6), m = rnd(n, 7);
    KM<i64> km; km.init(n, m);
    vec<vec<i64>> w(n, vec<i64>(m, -infty<i64>));
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++)
      if (rnd(0, 4)) w[i][j] = rnd(-1e9, 1e9), km.add_edge(i, j, w[i][j]);
    vec<int> p(m); iota(ALL(p), 0);
    i64 best = -infty<i64>; // brute: all injections row -> col
    do {
      i64 s = 0; bool ok = true;
      for (int i = 0; i < n; i++)
        if (w[i][p[i]] == -infty<i64>) ok = false; else s += w[i][p[i]];
      if (ok) best = max(best, s);
    } while (next_permutation(ALL(p)));
    auto [r, mt] = km.solve();
    if (best == -infty<i64>) { CHECK(r <= -infty<i64> / 2, << "t=" << t); continue; }
    CHECK(r == best, << "t=" << t << " " << r << " " << best);
    i64 s = 0; set<int> used;
    for (int i = 0; i < n; i++) s += w[i][mt[i]], used.insert(mt[i]);
    CHECK(s == best && ssize(used) == n);
  }
  return report();
}
