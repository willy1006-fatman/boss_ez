// verify: graph/dominatortree
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/DominatorTree.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m, s; cin >> n >> m >> s; DominatorTree d; d.init(n);
  for (int i = 0, u, v; i < m; i++) cin >> u >> v, d.add_edge(u, v);
  d.build(s);
  for (int v = 0; v < n; v++) cout << d.dom[v] << " \n"[v == n - 1];
}
