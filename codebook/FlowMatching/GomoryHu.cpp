// undirected: add_edge(u, v, c) and add_edge(v, u, c)
// tree edges (i, p, w); mincut(u, v) = min w on path
template <class Cap>
vec<tuple<int, int, Cap>> GomoryHu(Dinic<Cap> d) {
  int n = d.n; vec<int> p(n);
  vec<tuple<int, int, Cap>> ans;
  for (int i = 1; i < n; i++) {
    for (auto& v : d.g) for (auto& e : v) e.flow = 0;
    ans.emplace_back(i, p[i], d.max_flow(i, p[i]));
    // lv[j] != 0: j on st side of this min cut
    for (int j = i + 1; j < n; j++)
      if (p[j] == p[i] && d.lv[j]) p[j] = i;
  }
  return ans;
}
