struct SCC {
  int n, nscc, tick;
  vec<vec<int>> g;
  vec<int> dep, low, scc_id, stk;
  void dfs(int v) {
    dep[v] = low[v] = tick++, stk.push_back(v);
    for (int u : g[v]) if (scc_id[u] == -1) {
      if (low[u] == -1) dfs(u);
      low[v] = min(low[v], low[u]);
    }
    if (low[v] == dep[v]) {
      int id = nscc++, x;
      do {
        x = stk.back(), stk.pop_back(), scc_id[x] = id;
      } while (x != v);
    }
  }
  void build() {
    for (int i = 0; i < n; i++) if (low[i] == -1)
      dfs(i);
  }
  void add_edge(int u, int v) { g[u].push_back(v); }
  void init(int n_) {
    n = n_, nscc = tick = 0, g.assign(n, {});
    dep.assign(n, 0), low.assign(n, -1),
        scc_id.assign(n, -1), stk.clear(); }
};