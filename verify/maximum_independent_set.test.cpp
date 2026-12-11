// verify: graph/maximum_independent_set
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/MaxCliqueDyn.cpp"
int main() {
  int n, m; cin >> n >> m; vec<bitset<64>> a(n);
  for (int i = 0, u, v; i < m; i++) cin >> u >> v, a[u][v] = a[v][u] = 1;
  static MaxClique<64> mc; mc.init(n); // clique of the complement
  for (int u = 0; u < n; u++) for (int v = u + 1; v < n; v++) if (!a[u][v]) mc.add_edge(u, v);
  cout << mc.solve() << '\n';
  for (int v : mc.sol) cout << v << ' ';
  cout << '\n';
}
