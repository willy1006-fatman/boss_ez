// verify: graph/min_cost_b_flow
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/MinCostCirculation.cpp"
// lower bounds -> supplies; S -> supply, demand -> T, T -> S with cost -BIG forces all supply through
// potentials: Bellman-Ford on the residual graph of the original edges (no negative cycle at optimum)
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; cin >> n >> m;
  vec<i64> b(n); for (auto &x : b) cin >> x;
  MinCostCirculation<i64, i64> f; f.init(n + 2); int S = n, T = n + 1;
  vec<i64> lo(m), c(m); vec<pii> at(m);
  for (int i = 0; i < m; i++) { int s, t; i64 u; cin >> s >> t >> lo[i] >> u >> c[i];
    b[s] -= lo[i], b[t] += lo[i]; at[i] = {s, ssize(f.g[s])}; f.add_edge(s, t, u - lo[i], c[i]); }
  i64 need = 0, tot = 0;
  for (int v = 0; v < n; v++) if (b[v] > 0) f.add_edge(S, v, b[v], 0), need += b[v]; else if (b[v] < 0) f.add_edge(v, T, -b[v], 0), tot -= b[v];
  if (need != tot) return cout << "infeasible\n", 0;
  int k = ssize(f.g[T]); f.add_edge(T, S, need, -(i64)1e13);
  f.solve(__lg(max<i64>({1, need, 1'000'000'000'000LL})) + 1);
  if (f.g[T][k].flow != need) return cout << "infeasible\n", 0;
  vec<i64> p(n); i128 z = 0;
  for (bool ch = 1; exchange(ch, 0); ) for (int i = 0; i < m; i++) { auto [s, j] = at[i]; auto &e = f.g[s][j];
    if (e.flow < e.fcap && p[s] + c[i] < p[e.to]) p[e.to] = p[s] + c[i], ch = 1;
    if (e.flow > 0 && p[e.to] - c[i] < p[s]) p[s] = p[e.to] - c[i], ch = 1; }
  for (int i = 0; i < m; i++) z += i128(c[i]) * (f.g[at[i].first][at[i].second].flow + lo[i]);
  string zs; { i128 x = z < 0 ? -z : z; do zs += char('0' + x % 10), x /= 10; while (x); if (z < 0) zs += '-'; ranges::reverse(zs); }
  cout << zs << '\n'; for (auto x : p) cout << x << '\n';
  for (int i = 0; i < m; i++) cout << f.g[at[i].first][at[i].second].flow + lo[i] << '\n'; }
