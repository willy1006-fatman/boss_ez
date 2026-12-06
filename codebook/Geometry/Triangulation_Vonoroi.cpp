// all coord. is even, half plane intersection
auto build_voronoi_line(vec<Pt> arr) {
  int n = size(arr);
  Delaunay tool(arr);
  vec<vec<Line>> res(n);
  for (int i = 0; i < n; i++)
    for (auto e : tool.head[i]) {
      int u = tool.oidx[i], v = tool.oidx[e.id];
      Pt m = (arr[v] + arr[u]) / 2,
          d = perp(arr[v] - arr[u]);
      res[u].push_back(Line{m, m + d});
    }
  return res;
}