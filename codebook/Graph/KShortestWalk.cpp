// k shortest s->t walk lengths (a walk may repeat
// vertices/edges), -1 if fewer; e = (u, v, w), w >= 0
// Eppstein, needs LeftistTree, O((m + k) log)
vec<i64> k_shortest(int n,
    const vec<tuple<int, int, i64>> &e, int s, int t,
    int k) {
  using P = pair<i64, int>;
  vec<vec<int>> g(n), rg(n);
  for (int i = 0; i < ssize(e); i++)
    g[get<0>(e[i])].push_back(i),
    rg[get<1>(e[i])].push_back(i);
  vec<i64> d(n, -1); vec<int> pe(n, -1), ord;
  priority_queue<P, vec<P>, greater<>> pq;
  for (pq.emplace(d[t] = 0, t); size(pq);) {
    auto [x, v] = pq.top(); pq.pop();
    if (x > d[v]) continue;
    ord.push_back(v);
    for (int i : rg[v])
      if (auto [u, _, w] = e[i];
          d[u] < 0 || x + w < d[u])
        d[u] = x + w, pe[u] = i, pq.emplace(d[u], u);
  }
  if (d[s] < 0) return vec<i64>(k, -1);
  using L = LeftistTree<pair<i64, int>, 1>;
  auto &h = L::t; // key {-detour, head}; pool reset
  h.resize(1);
  vec<L> Q(n); // Q[v]: detours on the v -> t tree path
  for (int v : ord) {
    if (v != t) Q[v] = Q[get<1>(e[pe[v]])];
    for (int i : g[v])
      if (auto [_, x, w] = e[i]; i != pe[v] && ~d[x])
        Q[v].push({d[v] - w - d[x], x});
  }
  vec<i64> ans{d[s]};
  auto add = [&](i64 c, int p) { // c: w/o p's detour
    if (p) pq.emplace(c - h[p].x.first, p); };
  add(d[s], Q[s].rt);
  while (ssize(ans) < k && size(pq)) {
    auto [c, p] = pq.top(); pq.pop();
    ans.push_back(c), add(c, Q[h[p].x.second].rt);
    for (int x : {h[p].l, h[p].r})
      add(c + h[p].x.first, x);
  }
  return ans.resize(k, -1), ans;
}
