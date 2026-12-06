// in CCW order, use index as tiebreaker when collinear
// needs floating-point Pt (p / d from lines_intersect)
auto polys_border(const vec<vec<Pt>>& poly, int id) {
  auto get = [&](auto &p, int i) {
    return make_pair(p[i], p[(i + 1) % ssize(p)]); };
  vec<pair<Pt, Pt>> seg;
  for (int e = 0; e < ssize(poly[id]); e++) {
    auto [s, t] = get(poly[id], e);
    vec<pair<Pt, int>> vv;
    vv.emplace_back(s, -1 << 30);
    vv.emplace_back(t, 1 << 30);
    for (int i = 0; i < ssize(poly); i++) {
      int st = find_if(ALL(poly[i]), [&](Pt p) {
        return ori(p, s, t) == 1; }) - poly[i].begin();
      if (st == ssize(poly[i])) continue;
      for (int j = st; j < st + ssize(poly[i]); j++) {
        auto [a, b] = get(poly[i], j % ssize(poly[i]));
        if (same_vec(a - b, s - t, -1)) {
          if (!ori(a, b, s) &&
              same_vec(a - b, s - t, 1) && i <= id) {
            vv.emplace_back(a, -1);
            vv.emplace_back(b, 1);
          }
        } else {
          int s1 = ori(a, s, t) == 1,
              s2 = ori(b, s, t) == 1;
          if (s1 ^ s2) {
            auto [p, d] =
                lines_intersect({a, b}, {s, t});
            vv.emplace_back(p / d, s1 ? 1 : -1);
          }
        }
      }
    }
    sort(ALL(vv), [&](auto i, auto j) {
      return cmp_line(i.first, j.first, s, t); });
    int base = 1 << 30; Pt lst(0, 0);
    for (auto [cur, val] : vv) {
      if (!base) seg.emplace_back(lst, cur);
      lst = cur, base += val;
    }
  }
  return seg;
} // 704477
double polys_union_area(const vec<vec<Pt>>& poly) {
  double res = 0;
  for (int i = 0; i < ssize(poly); i++) {
    auto seg = polys_border(poly, i);
    for (auto [l, r] : seg) res += l ^ r;
  }
  return res / 2;
} // d055fb