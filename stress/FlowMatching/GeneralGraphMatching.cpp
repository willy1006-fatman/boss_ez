#include "../common.h"
#include "../../codebook/FlowMatching/GeneralGraphMatching.cpp"
int main() {
  for (int t = -32768; t < 10000; t++) {
    int n = t < 0 ? 6 : rnd(1, 12), p = rnd(0, 100);
    Matching mt(n); vec<vec<char>> adj(n, vec<char>(n));
    vec<pii> edges;
    int bit = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (t < 0 ? ((~t >> bit++) & 1) : rnd(1, 100) <= p)
        edges.emplace_back(i, j), adj[i][j] = adj[j][i] = 1;
    shuffle(ALL(edges), rng);
    for (auto [u, v] : edges) {
      mt.add_edge(u, v);
      if (t >= 0 && !rnd(0, 4)) mt.add_edge(u, v);
    }
    if (t >= 0) mt.add_edge(0, 0);
    vec<int> dp(1 << n, -1); // brute: match lowest free vertex
    auto go = [&](auto&& self, int m) -> int {
      if (m == 0) return 0;
      if (dp[m] >= 0) return dp[m];
      int i = countr_zero(unsigned(m)), r = self(self, m ^ 1 << i);
      for (int j = i + 1; j < n; j++)
        if ((m >> j & 1) && adj[i][j]) r = max(r, 1 + self(self, m ^ 1 << i ^ 1 << j));
      return dp[m] = r;
    };
    int best = go(go, (1 << n) - 1), r = mt.solve(), k = 0;
    CHECK(r == best, << "t=" << t);
    CHECK(mt.solve() == best && ssize(mt.match) == n);
    for (int i = 0; i < n; i++) if (int v = mt.match[i]; v != -1) {
      k++; CHECK(0 <= v && v < n && mt.match[v] == i && adj[i][v]);
    }
    CHECK(k == 2 * best);
  }
  return report();
}
