struct DominatorTree { // root -> root, unreachable -1
  vec<vec<int>> g, rg, bucket;
  vec<int> dfn, semi, pa, best, dom, ord; int t;
  int eval(int x, int from = -1) {
    int &p = pa[x], &v = best[x];
    if (!dfn[x]) {
      dfn[x] = semi[x] = ++t, ord.push_back(x);
      p = from, v = x;
      for (int y : g[x])
        rg[y].push_back(x), eval(y, x);
    } else if (dfn[p] > t) { // processed ancestors
      int y = eval(p);
      if (semi[y] < semi[v]) v = y;
      p = pa[p];
    }
    return v;
  }
  void build(int root) {
    for (eval(root, root); t; t--) {
      int x = ord[t];
      for (int y : rg[x])
        semi[x] = min(semi[x], semi[eval(y)]);
      for (int y : bucket[t]) dom[y] = eval(y);
      bucket[semi[x]].push_back(x);
    }
    dom[root] = root;
    for (int x : ord | views::drop(2))
      dom[x] = dom[x] == x ?
          ord[semi[x]] : dom[dom[x]];
  }
  void add_edge(int u, int v) { g[u].push_back(v); }
  void init(int n) {
    t = 0, ord = {-1}, dom.assign(n, -1);
    g = rg = bucket = vec<vec<int>>(n + 1);
    dfn = semi = pa = best = vec<int>(n); }
};
