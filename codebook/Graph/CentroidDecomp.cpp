struct CD { // 0-based, remember to build
  int n, lg; // pa, dep are centroid tree attributes
  vec<vec<int>> g, dis;
  vec<int> pa, tsz, dep, vis;
  void dfs1(int v, int p) {
    tsz[v] = 1;
    for (int u : g[v]) if (u != p && !vis[u])
      dfs1(u, v), tsz[v] += tsz[u];
  }
  int dfs2(int v, int p, int tot) {
    for (int u : g[v])
      if (u != p && !vis[u] && tsz[u] > tot / 2)
        return dfs2(u, v, tot);
    return v;
  }
  void dfs3(int v, int p, int d) {
    dis[v][d] = ~p ? dis[p][d] + 1 : 0;
    for (int u : g[v]) if (u != p && !vis[u])
      dfs3(u, v, d);
  }
  void cd(int v, int p, int d) {
    dfs1(v, -1), v = dfs2(v, -1, tsz[v]);
    vis[v] = true, pa[v] = p, dep[v] = d;
    dfs3(v, -1, d);
    for (int u : g[v]) if (!vis[u])
      cd(u, v, d + 1);
  }
  void build() { cd(0, -1, 0); }
  void add_edge(int u, int v) {
    g[u].push_back(v), g[v].push_back(u); }
  void init(int n_) {
    n = n_, lg = __lg(n) + 1, g.assign(n, {});
    dis.assign(n, vec<int>(lg));
    pa = tsz = dep = vis = vec<int>(n); }
};