// 0-based tree g; for query i = (u, v), calls ans(i)
// while the "in" set is exactly the path u..v
// upd(x, y, b, e): x enters (b = 1) / leaves (b = 0)
// at end e (0: u side, 1: v side), y = x's neighbour
// on the path (-1 for the first vertex added);
// edge values: use edge (x, y) and skip y = -1
// O(n sqrt q) moves; dfs depth = tree height
template <class U, class A>
void mo_on_tree(const vec<vec<int>> &g,
    const vec<pair<int, int>> &qs, U upd, A ans) {
  int n = ssize(g), q = ssize(qs), t = 0, p[2]{};
  vec<int> I(n), L(n), R(n), pa(n), st(n), id(q);
  // I: pre-order on odd depth, post-order on even
  // depth, so dist(x, y) <= 3 |I[x] - I[y]|
  auto dfs = [&](auto &&f, int x, int d) -> void {
    L[x] = t;
    if (d) I[x] = t++;
    for (int z : g[x])
      if (z != pa[x]) pa[z] = x, f(f, z, !d);
    if (!d) I[x] = t++;
    R[x] = t; // subtree of x: [L[x], R[x])
  };
  dfs(dfs, 0, 0);
  int B = max(1, (int)(n / sqrt(max(1, q))));
  iota(ALL(id), 0); // by (block of I[u], I[v]), snake
  ranges::sort(id, {}, [&](int i) {
    int b = I[qs[i].first] / B, r = I[qs[i].second];
    return pair(b, b & 1 ? -r : r); });
  vec<char> on(n); // in set = path p[0]..p[1]
  on[0] = 1, upd(0, -1, 1, 0);
  for (int i : id) {
    auto [u, v] = qs[i];
    for (int e : {0, 1}) { // move p[e] to b
      int &a = p[e], b = e ? v : u, k = 0;
      while (L[a] < L[b] || R[b] < R[a]) // climb b to
        st[k++] = b, b = pa[b]; // lca(a, b), keep way
      auto step = [&](int c) { // a -> adjacent c
        if (on[c]) on[a] = 0, upd(a, c, 0, e);
        else on[c] = 1, upd(c, a, 1, e);
        a = c; // c in: path shrinks, else it grows
      };
      while (a != b) step(pa[a]);
      while (k--) step(st[k]);
    }
    ans(i);
  }
}
