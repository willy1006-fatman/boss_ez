// verify: graph/bipartitematching
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/Dinic.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int l, r, m; cin >> l >> r >> m;
  Dinic<int> d; d.init(l + r + 2); int s = l + r, t = s + 1; vec<pii> at(m);
  for (int i = 0; i < l; i++) d.add_edge(s, i, 1);
  for (int i = 0; i < r; i++) d.add_edge(l + i, t, 1);
  for (int i = 0, a, b; i < m; i++) cin >> a >> b, at[i] = {a, ssize(d.g[a])}, d.add_edge(a, l + b, 1);
  cout << d.max_flow(s, t) << '\n';
  for (int i = 0; i < m; i++) if (auto &e = d.g[at[i].first][at[i].second]; e.flow) cout << at[i].first << ' ' << e.to - l << '\n'; }
