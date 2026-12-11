// verify: graph/general_weighted_matching
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/WeightGeneralGraphMatching.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m; WeightGraph<i64> wg(n);
  vec<vec<i64>> w(n, vec<i64>(n));
  for (int i = 0, u, v, c; i < m; i++) { cin >> u >> v >> c; if (u != v) w[u][v] = w[v][u] = max(w[u][v], i64(c)); }
  for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (w[u][v]) wg.add_edge(u + 1, v + 1, w[u][v]);
  auto [tot, k] = wg.solve();
  cout << k << ' ' << tot << '\n';
  for (int u = 1; u <= n; u++) if (int v = wg.match[u]; v && u < v) cout << u - 1 << ' ' << v - 1 << '\n';
}
