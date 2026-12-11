#include "../common.h"
#include "../../codebook/Graph/SCC.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = rnd(1, 9); SCC s; s.init(n);
    vec<vec<char>> r(n, vec<char>(n));
    vec<pii> es;
    for (int i = 0, m = rnd(0, 20); i < m; i++)
      es.emplace_back(rnd(0, n - 1), rnd(0, n - 1));
    for (auto [u, v] : es) s.add_edge(u, v), r[u][v] = 1;
    s.build();
    for (int i = 0; i < n; i++) r[i][i] = 1;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++)
      for (int j = 0; j < n; j++) r[i][j] |= r[i][k] && r[k][j];
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
      CHECK((r[i][j] && r[j][i]) == (s.scc_id[i] == s.scc_id[j]));
    for (auto [u, v] : es) // ids are reverse topological
      CHECK(s.scc_id[u] >= s.scc_id[v]);
    CHECK(s.nscc == 1 + ranges::max(s.scc_id));
  }
  return report();
}
