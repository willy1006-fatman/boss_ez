// verify: graph/chordal_graph_recognition
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Graph/Chordal.cpp" // not printed
#include "../stress/Graph/chordal_cycle.h" // cycle from {v, p, w} as the comment says
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; cin >> n >> m; vec<vec<int>> g(n);
  for (int i = 0, a, b; i < m; i++) cin >> a >> b, g[a].push_back(b), g[b].push_back(a);
  auto [ok, r] = chordal(g); if (!ok) r = chordal_cycle(g, r[0], r[1], r[2]);
  if (ok) cout << "YES\n"; else cout << "NO\n" << size(r) << '\n';
  for (int i = 0; i < ssize(r); i++) cout << r[i] << " \n"[i + 1 == ssize(r)]; }
