// verify: graph/general_matching
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/GeneralGraphMatching.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m; Matching mt(n);
  for (int i = 0, u, v; i < m; i++) { cin >> u >> v; if (u != v) mt.add_edge(u, v); }
  int k = mt.solve(); cout << k << '\n';
  for (int v = 0; v < n; v++) if (mt.match[v] != n && v < mt.match[v]) cout << v << ' ' << mt.match[v] << '\n';
}
