// verify: graph/two_edge_connected_components
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/EdgeBCC.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m; EBCC b; b.init(n);
  for (int i = 0, u, v; i < m; i++) cin >> u >> v, b.add_edge(u, v);
  b.build();
  vec<vec<int>> c(b.nbcc); for (int v = 0; v < n; v++) c[b.bcc_id[v]].push_back(v);
  cout << b.nbcc << '\n';
  for (auto& x : c) { cout << size(x); for (int v : x) cout << ' ' << v; cout << '\n'; }
}
