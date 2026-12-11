#include "../common.h"
#include "../../codebook/Graph/MaxCliqueDyn.cpp"
int main() {
  static MaxClique<64> mc;
  for (int t = 0; t < 3000; t++) {
    int n = rnd(1, 16), p = rnd(0, 100);
    vec<vec<int>> g(n, vec<int>(n));
    mc.init(n);
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= p) g[i][j] = g[j][i] = 1, mc.add_edge(i, j);
    int best = 0;
    for (int m = 0; m < 1 << n; m++) {
      bool ok = true;
      for (int i = 0; i < n && ok; i++) if (m >> i & 1)
        for (int j = i + 1; j < n; j++)
          if ((m >> j & 1) && !g[i][j]) { ok = false; break; }
      if (ok) best = max(best, popcount(unsigned(m)));
    }
    CHECK(mc.solve() == best, << "t=" << t);
    CHECK(ssize(mc.sol) == best);
    for (int a : mc.sol) for (int b : mc.sol)
      CHECK(a == b || g[a][b]);
  }
  return report();
}
