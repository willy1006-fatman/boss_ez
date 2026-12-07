// 0-based, e = (u, v, w); edge ids, {} if none
template <class T>
vec<int> dmst(const vec<tuple<int, int, T>> &e,
    int n, int root) {
  auto U = [&](int i) { return get<0>(e[i]); };
  vec<vec<pair<T, int>>> hp(n * 2); vec<T> off(n * 2);
  auto join = [&](int x, int y) {
    if (size(hp[x]) < size(hp[y]))
      swap(hp[x], hp[y]), swap(off[x], off[y]);
    for (auto [w, i] : hp[y])
      hp[x].emplace_back(w + off[y] - off[x], i),
      push_heap(ALL(hp[x]));
  };
  for (int i{}; auto [u, v, w] : e)
    hp[v].emplace_back(-w, i++); // max-heap of -w
  for (auto &h : hp) make_heap(ALL(h));
  vec<int> vis(n * 2, -1), in(vis), dsu(vis);
  vec<int> up(n * 2, root);
  iota(ALL(dsu), 0);
  auto find = [&](int x) {
    while (dsu[x] != x) x = dsu[x] = dsu[dsu[x]];
    return x;
  };
  int tot = vis[root] = n;
  for (int i = 0; i < n; i++)
    for (int x = i; vis[x] < 0 || vis[x] == i;
        x = find(U(in[x] = hp[x][0].second))) {
      if (vis[x] == i)
        for (int y = exchange(x, tot++); y != x;
            y = find(U(in[y])))
          off[y] = -hp[y][0].first,
          join(up[y] = dsu[y] = x, y);
      auto &d = (vis[x] = i, hp[x]);
      while (size(d) && find(U(d[0].second)) == x)
        pop_heap(ALL(d)), d.pop_back();
      if (d.empty()) return {};
    }
  vec<int> ans;
  for (int i = tot, t; i--;) if (vis[i] < n)
    for (ans.push_back(in[i]), t = get<1>(e[in[i]]);
        exchange(vis[t], n) < n; t = up[t]);
  return ans;
}