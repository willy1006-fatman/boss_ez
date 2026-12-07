// all coord. is even, half plane intersection
auto build_voronoi_line(vec<Pt> arr) {
  vec<vec<Line>> res(size(arr));
  for (auto [u, v] : delaunay(arr))
    for (int t = 0; t < 2; t++, swap(u, v)) {
      Pt m = (arr[u] + arr[v]) / 2,
          d = perp(arr[v] - arr[u]);
      res[u].push_back(Line{m, m + d});
    }
  return res;
}
