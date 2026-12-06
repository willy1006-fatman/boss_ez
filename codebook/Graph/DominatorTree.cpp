struct DominatorTree {
  int n, id;
  vec<vec<int>> g, rg, bucket;
  vec<int> sdom, dom, vis, rev, pa, rt, mn, res;
  // dom[s] = s, dom[v] = -1 if s -> v not exists
  int query(int v, int x) {
    if (rt[v] == v) return x ? -1 : v;
    int p = query(rt[v], 1);
    if (p == -1) return x ? rt[v] : mn[v];
    if (sdom[mn[v]] > sdom[mn[rt[v]]])
      mn[v] = mn[rt[v]];
    rt[v] = p;
    return x ? p : mn[v];
  }
  void dfs(int v) {
    vis[v] = id, rev[id] = v;
    rt[id] = mn[id] = sdom[id] = id, id++;
    for (int u : g[v]) {
      if (vis[u] == -1) dfs(u), pa[vis[u]] = vis[v];
      rg[vis[u]].push_back(vis[v]);
    }
  }
  void build(int s) {
    dfs(s);
    for (int i = id - 1; ~i; i--) {
      for (int u : rg[i])
        sdom[i] = min(sdom[i], sdom[query(u, 0)]);
      if (i) bucket[sdom[i]].push_back(i);
      for (int u : bucket[i]) {
        int p = query(u, 0);
        dom[u] = sdom[p] == i ? i : p;
      }
      if (i) rt[i] = pa[i];
    }
    fill(ALL(res), -1), res[s] = s;
    for (int i = 1; i < id; i++) {
      if (dom[i] != sdom[i]) dom[i] = dom[dom[i]];
      res[rev[i]] = rev[dom[i]];
    }
    for (int i = 0; i < n; i++) dom[i] = res[i];
  }
  void add_edge(int u, int v) { g[u].push_back(v); }
  void init(int n_) {
    n = n_, id = 0, g.assign(n, {}), rg.assign(n, {});
    bucket.assign(n, {}), dom.assign(n, -1);
    vis.assign(n, -1);
    rev = pa = rt = mn = res = sdom = vec<int>(n); }
};