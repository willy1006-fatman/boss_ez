struct Matching { // 0-based, unmatched = -1
  int n; vec<vec<int>> g;
  vec<int> match;
  vec<pii> via; // edge that exposed each outer vertex
  void flip(int x, int y) {
    int z = exchange(match[x], y);
    if (match[z] == x) {
      auto [u, v] = via[x];
      flip(u, v), flip(v, u);
    }
  }
  bool bfs(int s) {
    vec<int> id(n + 1), q{n, s}; id[s] = 1;
    auto base = [&](int v) { // DSU on queue indices
      while (id[v] != id[q[id[v]]])
        id[v] = id[q[id[v]]], v = q[id[v]];
      return id[v];
    };
    for (int i = 1; i < ssize(q); i++) {
      int x = q[i];
      for (int y : g[x]) for (;;) {
        int u = y, k = size(q);
        if (id[y]) { // contract the later base
          int a = base(x), b = base(y);
          if (a == b) break;
          k = max(a, b), u = q[k];
        } else if (id[match[y]]) break;
        int z = match[u];
        if (z == n)
          return flip(x, y), match[y] = x, true;
        via[z] = {x, y}, id[z] = k, q.push_back(z);
        if (!id[y]) break;
        id[u] = id[via[u].first];
      }
    }
    return false;
  }
  int solve() {
    int res = 0; match.assign(n + 1, n);
    for (int x = 0; x < n; x++) if (match[x] == n)
      for (int u : g[x]) if (u != x && match[u] == n) {
        match[x] = u, match[u] = x, res++; break;
      }
    for (int x = 0; x < n; x++) if (match[x] == n)
      res += bfs(x);
    match.resize(n), replace(ALL(match), n, -1);
    return res;
  }
  void add_edge(int u, int v) {
    g[u].push_back(v), g[v].push_back(u); }
  Matching(int m) : n(m), g(n), via(n) {}
};
