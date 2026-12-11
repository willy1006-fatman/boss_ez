// verify: graph/bipartitematching
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/HopcroftKarp.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int L, R, m; cin >> L >> R >> m;
  vec<vec<int>> g(L);
  for (int i = 0, a, b; i < m; i++) cin >> a >> b, g[a].push_back(b);
  auto [l, r, d] = HopcroftKarp(L, R, g);
  int k = L - ranges::count(l, -1);
  cout << k << '\n';
  for (int u = 0; u < L; u++)
    if (l[u] != -1) cout << u << ' ' << l[u] << '\n';
}
