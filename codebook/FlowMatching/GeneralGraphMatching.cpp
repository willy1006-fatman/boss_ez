struct Matching { // 0-based
  int n, tk;
  vec<vec<int>> g;
  vec<int> fa, pre, match, s, t;
  queue<int> q;
  int Find(int u) {
    return u == fa[u] ? u : fa[u] = Find(fa[u]); }
  int lca(int x, int y) {
    tk++, x = Find(x), y = Find(y);
    for (; ; swap(x, y)) if (x != n) {
      if (t[x] == tk) return x;
      t[x] = tk;
      x = Find(pre[match[x]]);
    }
  }
  void blossom(int x, int y, int l) {
    for (; Find(x) != l; x = pre[y]) {
      pre[x] = y, y = match[x];
      if (s[y] == 1) q.push(y), s[y] = 0;
      for (int z : {x, y}) if (fa[z] == z) fa[z] = l;
    }
  }
  bool bfs(int r) {
    iota(ALL(fa), 0), fill(ALL(s), -1);
    while (!q.empty()) q.pop();
    q.push(r), s[r] = 0;
    while (!q.empty()) {
      int x = q.front(); q.pop();
      for (int u : g[x]) {
        if (s[u] == -1) {
          pre[u] = x, s[u] = 1;
          if (match[u] == n) {
            for (int a = u, b = x, z; b != n;
                a = z, b = pre[a])
              z = match[b], match[b] = a, match[a] = b;
            return true;
          }
          q.push(match[u]);
          s[match[u]] = 0;
        } else if (!s[u] && Find(u) != Find(x)) {
          int l = lca(u, x);
          blossom(x, u, l), blossom(u, x, l);
        }
      }
    }
    return false;
  }
  int solve() { // greedy first, then BFS from free
    int res = 0;
    for (int x = 0; x < n; x++) for (int u : g[x])
      if (u != x && match[x] == n && match[u] == n)
        match[x] = u, match[u] = x, res++;
    for (int x = 0; x < n; x++) if (match[x] == n)
      res += bfs(x);
    return res;
  }
  void add_edge(int u, int v) {
    g[u].push_back(v), g[v].push_back(u); }
  Matching(int _n) : n(_n), tk(0), g(n), fa(n + 1),
    pre(n + 1, n), match(n + 1, n), s(n + 1), t(n) {}
};
