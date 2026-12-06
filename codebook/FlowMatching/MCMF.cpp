template <signed_integral Cap = i64, class Cost = i64>
struct MCMF { // no negative cycles
  struct E { int to, rev; Cap cap, flow; Cost cost; };
  int n, st, ed; vec<vec<E>> g;
  vec<Cost> dis, pot; vec<pii> pre; // {from, idx}
  bool dijkstra() {
    dis.assign(n, infty<Cost>), dis[st] = 0;
    priority_queue pq{greater<>{},
        vec<pair<Cost, int>>{{0, st}}};
    while (!empty(pq)) {
      auto [d, u] = pq.top(); pq.pop();
      if (d > dis[u]) continue;
      for (int i = 0; i < ssize(g[u]); i++) {
        auto &[to, rev, cap, flow, cost] = g[u][i];
        Cost nd = d + cost + pot[u] - pot[to];
        if (flow < cap && nd < dis[to]) {
          dis[to] = nd, pre[to] = {u, i};
          pq.emplace(nd, to);
        }
      }
    }
    for (int v = 0; v < n; v++)
      if (dis[v] < infty<Cost>) pot[v] += dis[v];
    return dis[ed] < infty<Cost>;
  }
  // (flow, unit cost) per augmentation; sum(f) = max
  // flow, sum(f * c) = min cost, convex cost curve
  vec<pair<Cap, Cost>> min_cost_flow(int s, int t) {
    st = s, ed = t, pre.assign(n, {});
    pot.assign(n, 0); // Bellman-Ford for neg costs
    for (bool ch = true; exchange(ch, false); )
      for (int u = 0; u < n; u++)
        for (auto &[to, r, cap, flow, w] : g[u])
          if (flow < cap && pot[u] + w < pot[to])
            pot[to] = pot[u] + w, ch = true;
    vec<pair<Cap, Cost>> r;
    while (dijkstra()) {
      Cap f = infty<Cap>;
      for (int v = ed; v != st; v = pre[v].first) {
        auto [u, i] = pre[v];
        f = min(f, g[u][i].cap - g[u][i].flow);
      }
      for (int v = ed; v != st; v = pre[v].first) {
        auto &e = g[pre[v].first][pre[v].second];
        e.flow += f, g[v][e.rev].flow -= f;
      }
      r.emplace_back(f, pot[ed] - pot[st]);
    }
    return r;
  }
  void init(int n_) { g.assign(n = n_, vec<E>()); }
  void add_edge(int u, int v, Cap c, Cost w) {
    int i = size(g[u]), j = size(g[v]);
    g[u].push_back({v, j + (u == v), c, 0, w});
    g[v].push_back({u, i, 0, 0, -w});
  }
};
