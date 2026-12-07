// identical circles: cross -> x if precision is bad
auto circles_border(const vec<Cir> &c, int id) {
  vec<pair<Pt, int>> vv;
  int base = 0;
  for (int i = 0; i < ssize(c); i++) if (id != i) {
    if (double d = c[id].r - c[i].r; sign(d) < 0
        && abs2(c[id].o - c[i].o) <= d * d) base++;
    auto tmp = circles_intersect(c[id], c[i]);
    if (ssize(tmp) == 2) {
      Pt l = tmp[0] - c[id].o, r = tmp[1] - c[id].o;
      vv.emplace_back(l, 1);
      vv.emplace_back(r, -1);
      if (cmp(r, l)) base++;
    }
  }
  vv.emplace_back(Pt(-c[id].r, 0), 0);
  sort(ALL(vv), [&](auto i, auto j) {
    return cmp(i.first, j.first);
  });
  vec<pair<Pt, Pt>> seg;
  Pt v = Pt(c[id].r, 0), lst = v;
  for (auto [cur, val] : vv) {
    if (base == 0) seg.emplace_back(lst, cur);
    lst = cur, base += val;
  }
  if (base == 0) seg.emplace_back(lst, v);
  for (auto &[l, r] : seg)
    l = l + c[id].o, r = r + c[id].o;
  return seg;
} // 95d3c6
double circles_union_area(vec<Cir> c) {
  double res = 0;
  for (int i = 0; i < ssize(c); i++) {
    auto seg = circles_border(c, i);
    auto F = [&](auto t) { return c[i].r * (c[i].r * t
        + c[i].o.x * sin(t) - c[i].o.y * cos(t)); };
    for (auto [l, r] : seg) {
      double tl = theta(l - c[i].o),
          tr = theta(r - c[i].o);
      if (sign(tl - tr) > 0) tr += PI * 2;
      res += F(tr) - F(tl);
    }
  }
  return res / 2;
} // 22d249