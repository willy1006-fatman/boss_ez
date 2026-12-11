// {1, PEO}: v + its later neighbors form a clique
// {0, {v, p, w}}: p, w later neighbors of v, p !~ w;
//   induced cycle (len >= 4): BFS shortest p -> w in
//   G - (N[v] \ {p, w}), then v, w, ..., p
pair<bool, vec<int>> chordal(vec<vec<int>> g) {
  int n = size(g), mx = 0;
  vec<int> lab(n), pos(n, -1), ord(n);
  vec<vec<int>> bk(n + 1); // MCS, lazy buckets
  for (int v = 0; v < n; v++) bk[0].push_back(v);
  for (int i = n - 1; i >= 0; i--) {
    int v;
    do { while (bk[mx].empty()) mx--;
      v = bk[mx].back(), bk[mx].pop_back();
    } while (pos[v] >= 0); // stale entry
    pos[v] = i, ord[i] = v;
    for (int u : g[v]) if (pos[u] < 0)
      bk[++lab[u]].push_back(u), mx = max(mx, lab[u]);
  }
  for (auto &a : g) sort(ALL(a));
  for (int v : ord) {
    int p = -1; // later neighbor with min pos
    for (int u : g[v]) if (pos[u] > pos[v] &&
        (p < 0 || pos[u] < pos[p])) p = u;
    for (int w : g[v]) if (pos[w] > pos[v] && w != p
        && !binary_search(ALL(g[p]), w))
      return {0, {v, p, w}};
  }
  return {1, ord};
}
