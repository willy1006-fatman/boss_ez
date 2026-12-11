// verify: graph/k_shortest_walk
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/LeftistTree.cpp"
#include "../codebook/Graph/KShortestWalk.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, m, s, t, k; cin >> n >> m >> s >> t >> k; vec<tuple<int, int, i64>> e(m);
  for (auto& [u, v, w] : e) cin >> u >> v >> w;
  for (i64 x : k_shortest(n, e, s, t, k)) cout << x << '\n';
}
