#include "../common.h"
#include "../../codebook/FlowMatching/GeneralGraphMatching.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(1, 12), p = rnd(0, 100);
    Matching mt(n); vec<vec<char>> adj(n, vec<char>(n));
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= p) mt.add_edge(i, j), adj[i][j] = adj[j][i] = 1;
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
    for (int i = 0; i < n; i++) if (mt.match[i] != n) {
      k++; CHECK(mt.match[mt.match[i]] == i && adj[i][mt.match[i]]);
    }
    CHECK(k == 2 * best);
  }
  return report();
}
