template <class T> struct SW { // 0-based, O(n^3)
  int n; vec<vec<T>> g; vec<int> cut; // cut: one side
  SW(int n_) : n(n_), g(n, vec<T>(n)) {}
  void add_edge(int u, int v, T w) {
    g[u][v] += w, g[v][u] += w; }
  T solve() { // destroys g
    T ans = infty<T>; vec<vec<int>> grp(n);
    for (int i = 0; i < n; i++) grp[i] = {i};
    for (int m = n; m > 1; m--) {
      vec<T> w(m); vec<bool> vis(m);
      int s = 0, t = 0; // max adjacency order from 0
      for (int k = 1; k < m; k++) {
        vis[s = t] = 1, t = -1;
        for (int i = 0; i < m; i++) if (!vis[i]) {
          w[i] += g[s][i];
          if (t < 0 || w[i] > w[t]) t = i;
        }
      }
      if (m == n || w[t] < ans)
        ans = w[t], cut = grp[t];
      grp[s].insert(end(grp[s]), ALL(grp[t]));
      for (int i = 0; i < m; i++)
        g[s][i] += g[t][i], g[i][s] = g[s][i];
      swap(g[t], g[m - 1]), swap(grp[t], grp[m - 1]);
      for (auto& r : g) swap(r[t], r[m - 1]);
    }
    return ans;
  }
};
