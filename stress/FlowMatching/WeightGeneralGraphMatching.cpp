#include "../common.h"
#include "../../codebook/FlowMatching/WeightGeneralGraphMatching.cpp"
int main() {
  for (int t = 0; t < 50000; t++) {
    int n = rnd(1, 10), p = rnd(0, 100);
    WeightGraph<i64> wg(n); vec<vec<i64>> w(n, vec<i64>(n));
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= p) {
        i64 x = rnd(1, t % 3 ? 5 : 1000000000000LL);
        w[i][j] = w[j][i] = x;
        wg.add_edge(i, j, x);
        wg.add_edge(j, i, x - 1);
      }
    vec<i64> dp(1 << n, -1);
    auto go = [&](auto&& self, int m) -> i64 {
      if (m == 0) return 0;
      if (dp[m] >= 0) return dp[m];
      int i = countr_zero(unsigned(m)); i64 r = self(self, m ^ 1 << i);
      for (int j = i + 1; j < n; j++)
        if ((m >> j & 1) && w[i][j]) r = max(r, w[i][j] + self(self, m ^ 1 << i ^ 1 << j));
      return dp[m] = r;
    };
    wg.add_edge(0, 0, 1000000000001LL);
    auto [tot, k] = wg.solve();
    CHECK(tot == go(go, (1 << n) - 1), << "t=" << t);
    i64 s = 0; int c = 0;
    CHECK(wg.solve().first == tot && ssize(wg.match) == n);
    for (int u = 0; u < n; u++) if (int v = wg.match[u]; v != -1) {
      CHECK(0 <= v && v < n && wg.match[v] == u && w[u][v] > 0);
      if (u < v) s += w[u][v], c++;
    }
    CHECK(s == tot && c == k);
  }
  return report();
}
