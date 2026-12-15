// verify: graph/general_weighted_matching
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/WeightGeneralGraphMatching.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m; WeightGraph<i64> wg(n);
  for (int i = 0, u, v; i < m; i++) { i64 c; cin >> u >> v >> c; wg.add_edge(u, v, c); }
  auto [tot, k] = wg.solve();
  cout << k << ' ' << tot << '\n';
  for (int u = 0; u < n; u++) if (u < wg.match[u]) cout << u << ' ' << wg.match[u] << '\n';
}
