// helpers for geometry tests; include after geo.h
using I = i128;
inline Pt rp(i64 C) { return Pt(rnd(-C, C), rnd(-C, C)); }
inline i64 cr(Pt a, Pt b) { return i64(a.x) * i64(b.y) - i64(a.y) * i64(b.x); } // integer-valued coords
inline int sgn(I x) { return (x > 0) - (x < 0); }
inline int orie(Pt o, Pt a, Pt b) { return sgn(I(i64(a.x - o.x)) * i64(b.y - o.y) - I(i64(a.y - o.y)) * i64(b.x - o.x)); }
inline bool onseg(Pt a, Pt b, Pt p) { // closed segment, exact
  return orie(a, b, p) == 0 && min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x) && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y); }
inline bool same(Pt a, Pt b) { return a.x == b.x && a.y == b.y; }
// strict hull, CCW from the lexicographically smallest point; O(n^3)
inline vec<Pt> brute_hull(vec<Pt> v) {
  sort(ALL(v), [](Pt a, Pt b) { return pair(a.x, a.y) < pair(b.x, b.y); });
  v.erase(unique(ALL(v), [](Pt a, Pt b) { return same(a, b); }), end(v));
  int n = size(v); vec<Pt> h;
  for (int i = 0; i < n; i++) {
    bool ext = true;
    for (int a = 0; a < n && ext; a++) for (int b = a + 1; b < n && ext; b++) {
      if (a == i || b == i) continue;
      if (onseg(v[a], v[b], v[i])) ext = false;
      for (int c = b + 1; c < n && ext; c++) if (c != i) {
        int o1 = orie(v[a], v[b], v[i]), o2 = orie(v[b], v[c], v[i]), o3 = orie(v[c], v[a], v[i]);
        if (orie(v[a], v[b], v[c]) && ((o1 >= 0 && o2 >= 0 && o3 >= 0) || (o1 <= 0 && o2 <= 0 && o3 <= 0))) ext = false;
      }
    }
    if (ext) h.push_back(v[i]);
  }
  if (size(h) > 2) sort(1 + ALL(h), [&](Pt a, Pt b) { return orie(h[0], a, b) > 0; });
  return h;
}
// random simple polygon: star-shaped around the origin (every angular gap < pi), CCW
inline vec<Pt> star(int n, i64 C) {
  for (;;) {
    vec<Pt> v;
    while (ssize(v) < n) {
      Pt p = rp(C); if (p.x == 0 && p.y == 0) continue;
      bool ok = true; for (Pt q : v) if (orie(Pt(0, 0), p, q) == 0 && p.x * q.x + p.y * q.y > 0) ok = false;
      if (ok) v.push_back(p);
    }
    sort(ALL(v), [](Pt a, Pt b) { return cmp(a, b); });
    bool good = true; for (int i = 0; i < n; i++) if (orie(Pt(0, 0), v[i], v[(i + 1) % n]) <= 0) good = false;
    if (good) return v;
  }
}
template <class V> double area2(const V& p) { // twice signed area
  double s = 0; for (int i = 0; i < ssize(p); i++) s += double(p[i].x) * p[(i + 1) % size(p)].y - double(p[i].y) * p[(i + 1) % size(p)].x;
  return s;
}
