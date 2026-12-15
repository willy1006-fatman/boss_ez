// verify: graph/general_matching
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/GeneralGraphMatching.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m; Matching mt(n);
  for (int i = 0, u, v; i < m; i++) { cin >> u >> v; if (u != v) mt.add_edge(u, v); }
  int k = mt.solve(); cout << k << '\n';
  for (int u = 0; u < n; u++) if (u < mt.match[u]) cout << u << ' ' << mt.match[u] << '\n';
}
