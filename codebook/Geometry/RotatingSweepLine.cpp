// p distinct; events u -> v with d = p[v] - p[u] in
// [0, pi); parallel ones by projection on d, so a
// collinear block reverses by adjacent swaps
auto rotating_events(const vec<Pt> &p) {
  int n = size(p); vec<tuple<Pt, int, int>> e;
  for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++)
      if (Pt d = p[j] - p[i]; i != j && !pos(d))
        e.emplace_back(d, i, j);
  sort(ALL(e), [&](auto &a, auto &b) {
    auto &[d, u, v] = a; auto &[o, x, y] = b;
    if (int s = sign(d ^ o)) return s > 0;
    return pair(d * p[u], d * p[v]) <
        pair(d * p[x], d * p[y]); });
  return e;
}
// f(u, v, ord, at): u, v adjacent and just swapped;
// ord is non-decreasing in d ^ p, d = p[v] - p[u]
void rotating_sweepline(const vec<Pt> &p,
    const auto &e, auto f) {
  int n = size(p); vec<int> ord(n), at(n);
  iota(ALL(ord), 0), sort(ALL(ord), [&](int i, int j) {
    return pair(p[i].y, p[i].x) <
        pair(p[j].y, p[j].x); });
  for (int i = 0; i < n; i++) at[ord[i]] = i;
  for (auto &[d, u, v] : e)
    swap(ord[at[u]], ord[at[v]]), swap(at[u], at[v]),
        f(u, v, ord, at);
}
// e.g. 3 * #triangles with 2 * area <= X (no 3 coll.)
// auto e = rotating_events(p); // sort once, reuse e
// rotating_sweepline(p, e, [&](int u, int v, auto &o,
//     auto &at) { int l = min(at[u], at[v]);
//   // |(p[v] - p[u]) ^ (p[o[i]] - p[u])| grows as i
//   // leaves [l, l + 2): binary search the w with
//   // <= X in o[0, l) and o[l + 2, n), add counts
// });