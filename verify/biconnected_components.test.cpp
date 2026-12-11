// verify: graph/biconnected_components
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/RoundSquareTree.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m; BCC b; b.init(n);
  for (int i = 0, u, v; i < m; i++) { cin >> u >> v; if (u != v) b.add_edge(u, v); }
  b.build();
  vec<vec<int>> res;
  for (int id = 0; id < b.nbcc; id++) res.push_back(b.bcc(id));
  for (int v = 0; v < n; v++) if (b.tr[v].empty()) res.push_back({v}); // isolated
  cout << size(res) << '\n';
  for (auto& x : res) { cout << size(x); for (int v : x) cout << ' ' << v; cout << '\n'; }
}
