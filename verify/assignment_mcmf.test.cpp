// verify: graph/assignment
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/MCMF.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n;
  MCMF<int, i64> f; f.init(2 * n + 2); int s = 2 * n, t = s + 1;
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { i64 a; cin >> a; f.add_edge(i, n + j, 1, a); }
  for (int i = 0; i < n; i++) f.add_edge(s, i, 1, 0), f.add_edge(n + i, t, 1, 0);
  i64 w = 0; for (auto [fl, c] : f.min_cost_flow(s, t)) w += fl * c;
  cout << w << '\n';
  for (int i = 0; i < n; i++) for (auto &e : f.g[i]) if (e.to < 2 * n && e.flow > 0) cout << e.to - n << " \n"[i == n - 1]; }
