// m=0: segment, m=1: ray from l.a to l.b, m=2: line
bool lines_intersect_check(Line l1, int m1, Line l2,
    int m2, int s) {
  auto on = [&](Line l, int m, Pt p) {
    if (ori(l.a, l.b, p) != 0) return false;
    if (m && abs2(l.a - p) > abs2(l.b - p)) return !!m;
    return m > 1 || sign((p - l.a) * (p - l.b)) <= -s;
  };
  if (same_vec(l1, l2, 0)) {
    return on(l1, m1, l2.a) || on(l1, m1, l2.b) ||
        on(l2, m2, l1.a) || on(l2, m2, l1.b);
  }
  auto good = [&](Line l, int m, Line o) {
    if (m && abs((l.a - o.a) ^ (l.a - o.b))
        > abs((l.b - o.a) ^ (l.b - o.b))) return !!m;
    return m > 1 ||
        ori(l.a, o.a, o.b) * ori(l.b, o.a, o.b) == -1;
  };
  if (good(l1, m1, l2) && good(l2, m2, l1)) return 1;
  if (!s) {
    if (m2 != 2 && on(l1, m1, l2.a)) return 1;
    if (m2 == 0 && on(l1, m1, l2.b)) return 1;
    if (m1 != 2 && on(l2, m2, l1.a)) return 1;
    if (m1 == 0 && on(l2, m2, l1.b)) return 1;
  }
  return 0;
} // 56cc8d
// notice two lines are parallel
auto lines_intersect(Line a, Line b) {
  auto abc = (a.b - a.a) ^ (b.a - a.a);
  auto abd = (a.b - a.a) ^ (b.b - a.a);
  return make_pair((b.b * abc - b.a * abd), abc - abd);
} // 726acc
// res[0] -> res[1] and l.a -> l.b: same direction
vec<Pt> circle_line_intersect(Cir c, Line l) {
  Pt v = l.b - l.a;
  if (sign(abs2(v)) == 0) return {};
  Pt p = l.a + v * ((c.o - l.a) * v) / abs2(v);
  double s = v ^ (c.o - l.a),
      h2 = c.r * c.r - s * s / abs2(v);
  if (sign(h2) == -1) return {};
  if (sign(h2) == 0) return {p};
  Pt h = (l.b - l.a) / abs(l.b - l.a) * sqrt(h2);
  return {p - h, p + h};
} // b7bdce
// covered area of c1: arc from res[0] to res[1], CCW 
vec<Pt> circles_intersect(Cir c1, Cir c2) {
  double d2 = abs2(c1.o - c2.o), d = sqrt(d2);
  if (sign(d2) == 0 || d < abs(c1.r - c2.r) ||
      d > c1.r + c2.r) return {};
  Pt u = (c1.o + c2.o) / 2 + (c1.o - c2.o)
      * ((c2.r * c2.r - c1.r * c1.r) / (2 * d2));
  double A = sqrt(max(0.0, (c1.r + c2.r + d)
      * (c1.r - c2.r + d) * (c1.r + c2.r - d)
      * (-c1.r + c2.r + d)));
  Pt v = perp(c2.o - c1.o) * A / (2 * d2);
  if (sign(v.x) == 0 && sign(v.y) == 0) return {u};
  return {u - v, u + v};
} // 0acf68
// return edge endpoint, at point -> ids are the same
vec<pii> convex_line_intersect(vec<Pt> &C, Line la) {
  auto dis = [&](int p)
  { return (la.b - la.a) ^ (C[p] - la.a); };
  auto gao = [&](int s) {
    return cyc_tsearch(ssize(C), [&](int i, int j)
    { return sign(dis(i) - dis(j)) == s; });
  };
  int x = gao(1), y = gao(-1), n = ssize(C);
  if (sign(dis(x)) < 0 || sign(dis(y)) > 0) return {};
  if (sign(dis(x)) == 0 || sign(dis(y)) == 0) {
    int v = ((sign(dis(x)) == 0 ? x : y) + n - 1) % n;
    vec<pii> res;
    for (int i = 0; i < 3; i++, v = (v + 1) % n)
      if (sign(dis(v)) == 0) res.emplace_back(v, v);
    return res;
  }
  auto get = [&](int l, int r, int s) {
    while ((l + 1) % n != r) {
      int m = ((l + r + (l < r ? 0 : n)) / 2) % n;
      (sign(dis(m)) == s ? l : r) = m;
    }
    if (sign(dis(r)) == 0) return pii(r, r);
    return pii(l, r);
  };
  return {get(x, y, 1), get(y, x, -1)};
} // 5ddd35