// verify: graph/directedmst
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/DirectedMST.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m, s; cin >> n >> m >> s; vec<tuple<int, int, i64>> e(m);
  for (auto& [u, v, w] : e) cin >> u >> v >> w;
  auto r = dmst(e, n, s); i64 tot = 0; vec<int> p(n, s);
  for (int i : r) { auto [u, v, w] = e[i]; tot += w, p[v] = u; }
  cout << tot << '\n';
  for (int v = 0; v < n; v++) cout << p[v] << " \n"[v == n - 1];
}
