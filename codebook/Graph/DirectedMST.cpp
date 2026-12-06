// 0-based, e = (u, v, w); edge ids, {} if none
template <class T>
vec<int> dmst(const vec<tuple<int, int, T>> &e,
    int n, int root) {
  auto U = [&](int i) { return get<0>(e[i]); };
  auto V = [&](int i) { return get<1>(e[i]); };
  auto W = [&](int i) { return get<2>(e[i]); };
  using P = pair<T, int>;
  using PQ = pair<priority_queue<P, vec<P>,
      greater<>>, T>;
  auto push = [](PQ &pq, P v) {
    pq.first.emplace(v.first - pq.second, v.second);
  };
  auto top = [](const PQ &pq) -> P {
    auto r = pq.first.top();
    return {r.first + pq.second, r.second};
  };
  auto join = [&push, &top](PQ &a, PQ &b) {
    if (ssize(a.first) < ssize(b.first)) swap(a, b);
    while (!b.first.empty())
      push(a, top(b)), b.first.pop();
  };
  vec<PQ> h(n * 2);
  for (int i = 0; i < ssize(e); i++)
    push(h[V(i)], {W(i), i});
  vec<int> a(n * 2), v(n * 2, -1), pa(v), r(n * 2);
  iota(ALL(a), 0);
  auto o = [&](int x) { int y;
    for (y = x; a[y] != y; y = a[y]);
    for (int ox = x; x != y; ox = x)
      x = a[x], a[ox] = y;
    return y;
  };
  v[root] = n + 1;
  int pc = n;
  for (int i = 0; i < n; i++) if (v[i] == -1) {
    for (int p = i; v[p] < 0 || v[p] == i;
        p = o(U(r[p]))) {
      if (v[p] == i) {
        int q = p; p = pc++;
        do {
          h[q].second = -h[q].first.top().first;
          join(h[pa[q] = a[q] = p], h[q]);
        } while ((q = o(U(r[q]))) != p);
      }
      v[p] = i;
      while (h[p].first.size() &&
          o(U(top(h[p]).second)) == p)
        h[p].first.pop();
      if (h[p].first.empty()) return {};
      r[p] = top(h[p]).second;
    }
  }
  vec<int> ans;
  for (int i = pc - 1; i >= 0; i--)
    if (i != root && v[i] != n) {
      for (int f = V(r[i]); f != -1 && v[f] != n;
          f = pa[f]) v[f] = n;
      ans.push_back(r[i]);
    }
  return ans;
}