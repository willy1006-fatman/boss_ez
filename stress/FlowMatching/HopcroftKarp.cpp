#include "../common.h"
#include "../../codebook/FlowMatching/HopcroftKarp.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int L = rnd(1, 8), R = rnd(1, 8);
    vec<vec<int>> g(L);
    for (int i = 0; i < L; i++) for (int j = 0; j < R; j++)
      if (rnd(0, 2) == 0) g[i].push_back(j);
    vec<int> dp(1 << R, -1); // brute: dp over left, mask of right
    auto go = [&](auto&& self, int i, int m) -> int {
      if (i == L) return 0;
      int r = self(self, i + 1, m);
      for (int j : g[i]) if (!(m >> j & 1))
        r = max(r, 1 + self(self, i + 1, m | 1 << j));
      return r;
    };
    int best = go(go, 0, 0);
    auto [l, r, d] = HopcroftKarp(L, R, g);
    int k = 0;
    for (int u = 0; u < L; u++) if (l[u] != -1) {
      k++; CHECK(r[l[u]] == u && ranges::count(g[u], l[u]));
    }
    CHECK(k == best, << "t=" << t);
    // vertex cover from the comment: left u with d[u] == -1,
    // right v that is matched to a left u with d[u] != -1
    int cov = 0;
    for (int u = 0; u < L; u++) cov += d[u] == -1;
    for (int v = 0; v < R; v++) cov += r[v] != -1 && d[r[v]] != -1;
    CHECK(cov == best, << "t=" << t);
    for (int u = 0; u < L; u++) for (int v : g[u])
      CHECK(d[u] == -1 || (r[v] != -1 && d[r[v]] != -1), << "t=" << t);
  }
  return report();
}
