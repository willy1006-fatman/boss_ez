// verify: graph/scc
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/SCC.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m; cin >> n >> m;
  SCC s; s.init(n);
  for (int i = 0, a, b; i < m; i++) cin >> a >> b, s.add_edge(a, b);
  s.build();
  vec<vec<int>> c(s.nscc); // Tarjan ids: reverse topological
  for (int v = 0; v < n; v++) c[s.nscc - 1 - s.scc_id[v]].push_back(v);
  cout << s.nscc << '\n';
  for (auto& x : c) {
    cout << size(x);
    for (int v : x) cout << ' ' << v;
    cout << '\n';
  }
}
