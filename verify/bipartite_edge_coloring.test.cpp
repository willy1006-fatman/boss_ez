// verify: graph/bipartite_edge_coloring
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/BipartiteEdgeColoring.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int l, r, m; cin >> l >> r >> m; vec<pii> e(m);
  for (auto& [a, b] : e) cin >> a >> b;
  auto c = BipartiteEdgeColoring(l, r, e);
  cout << (m ? ranges::max(c) + 1 : 0) << '\n';
  for (int x : c) cout << x << '\n';
}
