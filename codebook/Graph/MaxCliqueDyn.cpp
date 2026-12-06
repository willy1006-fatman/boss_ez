template <int N> struct MaxClique { // n <= N
  int n, ans; vec<int> cur, sol; // sol: the clique
  bitset<N> g[N], adj[N];
  void init(int n_) { fill_n(g, n = n_, bitset<N>()); }
  void add_edge(int u, int v) {
    g[u][v] = g[v][u] = 1; }
  void dfs(bitset<N> p) {
    vec<pii> ord; // {v, colour}, by colour
    int lo = ans - ssize(cur) + 1;
    bitset<N> u = p;
    for (int k = 1; u.any(); k++)
      for (auto q = u; q.any();) {
        int v = q._Find_first();
        q &= ~adj[v], q[v] = u[v] = 0;
        if (k >= lo) ord.emplace_back(v, k);
      }
    for (auto [v, k] : ord | views::reverse) {
      if (ssize(cur) + k <= ans) return;
      cur.push_back(v);
      if (auto q = p & adj[v]; q.any()) dfs(q);
      else if (ssize(cur) > ans)
        ans = ssize(cur), sol = cur;
      cur.pop_back(), p[v] = 0;
    }
  }
  int solve(bitset<N> mask = bitset<N>().set()) {
    vec<int> id(n); iota(ALL(id), 0); // by degree
    ranges::sort(id, greater{},
        [&](int v) { return (g[v] & mask).count(); });
    bitset<N> p;
    for (int i = 0; i < n; i++) {
      p[i] = mask[id[i]];
      for (int j = 0; j < n; j++)
        adj[i][j] = g[id[i]][id[j]];
    }
    ans = 0, cur.clear(), sol.clear(), dfs(p);
    for (int &v : sol) v = id[v];
    return ans;
  }
};
