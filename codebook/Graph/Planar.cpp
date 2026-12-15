// undirected, decision only; DFS stack O(n)
bool planar(const vec<vec<int>> &g) {
  int n = size(g);
  vec<int> d(n), low(n), last(n, -1), ord;
  vec<vec<pii>> bin(n + 1), out(n);
  auto dfs = [&](auto &f, int u, int h) -> int {
    d[u] = low[u] = h;
    for (int v : g[u]) {
      int x = d[v] ? d[v] : f(f, v, h + 1);
      if (x < h) bin[x].emplace_back(u, v),
          low[u] = min(low[u], x);
    }
    return ord.push_back(u), low[u];
  };
  for (int u = 0; u < n; u++)
    if (!d[u]) dfs(dfs, u, 1);
  for (int x = 1; x < n; x++) for (auto [u,v] : bin[x])
    out[u].emplace_back(v, x);
  using Block = array<list<int>, 2>;
  vec<list<Block>> s(n);
  for (int u : ord) for (auto [v, x] : out[u]) {
    if (last[u] < 0) {
      last[u] = 0, s[u].swap(s[v]); continue;
    }
    Block p;
    for (int k : {1, 0}) {
      auto &t = s[k ? v : u];
      for (; !t.empty(); t.pop_back()) {
        auto &q = t.back();
        for (auto &l : q)
          while (size(l) && l.back() >= d[u])
            l.pop_back();
        auto hit = [&](int i) {
          return size(q[i]) && (k || q[i].back() > x);
        };
        if (hit(1)) swap(q[0], q[1]);
        if (hit(1)) return false;
        if (!hit(0) && q != Block{}) break;
        for (int i : {0, 1})
          p[i ^ k].splice(begin(p[i ^ k]), q[i]);
      }
      if (k && exchange(last[u], x) == x &&
          p == Block{}) break;
      if (k && x > low[u]) p[1].push_front(x);
    }
    if (p != Block{}) s[u].push_back(std::move(p));
  }
  return true;
}
