struct CD { // 0-based, remember to build
  int n, lg; // p: DFS parent, par: centroid parent
  vec<vec<int>> g, dis;
  vec<int> pa, tsz, dep; // pa = -2: live
  void fill_dist(int v, int p, int d) {
    dis[v][d] = p < 0 ? 0 : dis[p][d] + 1;
    for (int u : g[v]) if (u != p && pa[u] == -2)
      fill_dist(u, v, d);
  }
  int cd(int v, int m, int par = -1, int p = -1) {
    int sz = 1;
    for (int u : g[v]) if (u != p && pa[u] == -2)
      sz += cd(u, m, par, v);
    if (sz <= m / 2) return tsz[v] = sz;
    pa[v] = par, dep[v] = par < 0 ? 0 : dep[par] + 1;
    fill_dist(v, -1, dep[v]);
    for (int u : g[v]) if (pa[u] == -2)
      cd(u, u == p ? m - sz : tsz[u], v);
    return 0; // component already decomposed
  }
  void build() { if (n) cd(0, n); }
  void add_edge(int u, int v) {
    g[u].push_back(v), g[v].push_back(u); }
  void init(int n_) {
    n = n_, lg = bit_width(0u + n), g.assign(n, {});
    dis.assign(n, vec<int>(lg));
    pa = tsz = dep = vec<int>(n, -2); }
};
