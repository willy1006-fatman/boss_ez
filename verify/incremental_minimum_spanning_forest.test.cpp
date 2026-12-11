// verify: graph/incremental_minimum_spanning_forest
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/AM_Tree.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m; AMTree<pii> am(n);
  for (int i = 0, u, v, w; i < m; i++) {
    cin >> u >> v >> w; auto r = am.add_edge(u, v, {w, i});
    cout << (r ? r->second : -1) << " \n"[i == m - 1];
  }
}
