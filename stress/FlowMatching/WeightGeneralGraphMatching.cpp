#include "../common.h"
#include "../../codebook/FlowMatching/WeightGeneralGraphMatching.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = rnd(1, 10), p = rnd(0, 100);
    WeightGraph<i64> wg(n); vec<vec<i64>> w(n, vec<i64>(n));
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= p) w[i][j] = w[j][i] = rnd(1, t % 2 ? 5 : 1e9),
          wg.add_edge(i + 1, j + 1, w[i][j]);
    vec<i64> dp(1 << n, -1);
    auto go = [&](auto&& self, int m) -> i64 {
      if (m == 0) return 0;
      if (dp[m] >= 0) return dp[m];
      int i = countr_zero(unsigned(m)); i64 r = self(self, m ^ 1 << i);
      for (int j = i + 1; j < n; j++)
        if ((m >> j & 1) && w[i][j]) r = max(r, w[i][j] + self(self, m ^ 1 << i ^ 1 << j));
      return dp[m] = r;
    };
    auto [tot, k] = wg.solve();
    CHECK(tot == go(go, (1 << n) - 1), << "t=" << t);
    i64 s = 0; int c = 0;
    for (int u = 1; u <= n; u++) if (int v = wg.match[u]; v) {
      CHECK(wg.match[v] == u && w[u - 1][v - 1] > 0);
      if (u < v) s += w[u - 1][v - 1], c++;
    }
    CHECK(s == tot && c == k);
  }
  return report();
}
