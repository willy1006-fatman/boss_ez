template <signed_integral Cap = i64, class Cost = i64>
struct MinCostCirculation { // 0-base, O(VE * ElogC)
  struct E { int to, rev; Cap cap, fcap, flow;
      Cost cost; };
  int n; vec<vec<E>> g;
  vec<Cost> dis; vec<char> inq;
  vec<pii> pre; // {from, edge idx}
  void bellman_ford(int s) {
    dis.assign(n, infty<Cost>), inq.assign(n, 0),
        pre.assign(n, {-1, 0});
    queue<int> q;
    auto relax = [&](int u, Cost d, int fr, int i) {
      if (dis[u] > d) {
        dis[u] = d, pre[u] = {fr, i};
        if (!inq[u]) inq[u] = 1, q.push(u);
      }
    };
    relax(s, 0, -1, -1);
    while (!q.empty()) {
      int u = q.front();
      q.pop(), inq[u] = 0;
      for (int i = 0; i < ssize(g[u]); i++)
        if (auto &e = g[u][i]; e.cap > e.flow)
          relax(e.to, dis[u] + e.cost, u, i);
    }
  }
  void try_edge(E &cur, int fr) {
    if (cur.cap > cur.flow) return cur.cap++, void();
    bellman_ford(cur.to);
    if (dis[fr] + cur.cost < 0) {
      cur.flow++, g[cur.to][cur.rev].flow--;
      for (auto p = pre[fr]; p.first != -1;
          p = pre[p.first]) {
        auto &e = g[p.first][p.second];
        e.flow++, g[e.to][e.rev].flow--;
      }
    }
    cur.cap++;
  }
  void solve(int mxlg) {
    for (int b = mxlg; b >= 0; b--) {
      for (int i = 0; i < n; i++)
        for (auto &e : g[i])
          e.cap *= 2, e.flow *= 2;
      for (int i = 0; i < n; i++)
        for (auto &e : g[i])
          if (e.fcap >> b & 1) try_edge(e, i);
    }
  }
  void init(int n_) { g.assign(n = n_, vec<E>()); }
  void add_edge(int u, int v, Cap c, Cost w) {
    int i = size(g[u]), j = size(g[v]);
    g[u].push_back({v, j + (u == v), 0, c, 0, w});
    g[v].push_back({u, i, 0, 0, 0, -w});
  }
};
