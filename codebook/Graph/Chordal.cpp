// {1, PEO} (v + later nbrs: clique) or {0, {v, p, w}}
// cycle v,w..p: BFS p->w in G - (N[v] \ {p, w})
// w = chi = max(1 + |N+(v)|); color: greedy, rev PEO
// max indep set: take v in PEO order if no nbr taken
pair<bool, vec<int>> chordal(vec<vec<int>> g) {
  int n = size(g), mx = 0; // MCS, lazy buckets
  vec<int> lab(n), pos(n, -1), ord(n), par(n);
  iota(ALL(ord), 0); vec bk(1, ord); bk.resize(n + 1);
  for (int i = n - 1; i >= 0; i--) {
    while (bk[mx].empty() || pos[bk[mx].back()] >= 0)
      bk[mx].empty() ? mx-- : (bk[mx].pop_back(), 0);
    int v = bk[mx].back(); pos[v] = i, ord[i] = v;
    for (int u : g[v]) if (pos[u] < 0) par[u] = v,
      bk[++lab[u]].push_back(u), mx = max(mx, lab[u]);
  } for (auto &a : g) sort(ALL(a));
  for (int v : ord) for (int w : g[v])
    if (int p = par[v]; pos[w] > pos[v] && w != p
        && !binary_search(ALL(g[p]), w))
      return {0, {v, p, w}};
  return {1, ord}; }
