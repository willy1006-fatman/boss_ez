// Delaunay triangulation, O(n log n) (KACTL)
// no duplicate points, |coord| <= 1e9
// returns each edge once (all collinear: the path)
vec<pii> delaunay(const vec<Pt> &pts) {
  int n = ssize(pts);
  vec<int> id(n), o, v, p, fr; // half-edge e, twin e^1
  iota(ALL(id), 0); // o/v: next/prev edge around p[e]
  sort(ALL(id), [&](int a, int b) {
    return pair{pts[a].x, pts[a].y}
      < pair{pts[b].x, pts[b].y}; });
  auto F = [&](int e) { return p[e ^ 1]; };
  auto sd = [&](int q, int e) {
    return ori(pts[q], pts[F(e)], pts[p[e]]); };
  auto circ = [&](int q, int a, int b, int c) {
    return point_in_cc(
        {pts[a], pts[b], pts[c]}, pts[q]); };
  auto make = [&](int a, int b) {
    int e = ssize(p);
    if (size(fr)) e = fr.back(), fr.pop_back();
    else for (auto *w : {&o, &v, &p}) w->resize(e + 2);
    o[e] = v[e] = e, o[e ^ 1] = v[e ^ 1] = e ^ 1;
    return p[e] = a, p[e ^ 1] = b, e;
  };
  auto splice = [&](int a, int b) {
    swap(o[a], o[b]), v[o[a]] = a, v[o[b]] = b; };
  auto connect = [&](int a, int b) {
    int q = make(F(a), p[b]);
    splice(q, v[a ^ 1]), splice(q ^ 1, b);
    return q;
  };
  function<pii(int, int)> rec = [&](int l, int r) {
    if (r - l <= 3) {
      int a = make(id[l], id[l + 1]), b;
      if (r - l == 2) return pii{a, a ^ 1};
      b = make(id[l + 1], id[l + 2]), splice(a ^ 1, b);
      int s = sd(id[l + 2], a ^ 1);
      int c = s ? connect(b, a) : -1;
      return s < 0 ? pii{c ^ 1, c} : pii{a, b ^ 1};
    }
    auto [ra, A] = rec(l, (l + r) / 2);
    auto [B, rb] = rec((l + r) / 2, r);
    while ((sd(p[B], A) < 0 && (A = v[A ^ 1], 1)) ||
        (sd(p[A], B) > 0 && (B = o[B ^ 1], 1)));
    int base = connect(B ^ 1, A);
    if (p[A] == p[ra]) ra = base ^ 1;
    if (p[B] == p[rb]) rb = base;
    auto ok = [&](int e) {
      return sd(F(e), base) > 0; };
    auto del = [&](int e, vec<int> &w) {
      if (ok(e = w[e]))
        while (circ(F(w[e]), F(base), p[base], F(e))) {
          int x = w[e];
          splice(e, v[e]), splice(e ^ 1, v[e ^ 1]);
          fr.push_back(e & ~1), p[e & ~1] = -1, e = x;
        }
      return e;
    };
    for (;;) {
      int L = del(base ^ 1, o), R = del(base, v);
      if (!ok(L) && !ok(R)) break;
      if (!ok(L) || (ok(R) &&
          circ(F(R), p[R], F(L), p[L])))
        base = connect(R, base ^ 1);
      else base = connect(base ^ 1, L ^ 1);
    }
    return pii{ra, rb};
  };
  if (n > 1) rec(0, n);
  vec<pii> res;
  for (int e = 0; e < ssize(p); e += 2)
    if (p[e] >= 0) res.emplace_back(p[e], p[e ^ 1]);
  return res;
}
