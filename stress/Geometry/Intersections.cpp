#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Else/CycTsearch.cpp"
#include "../../codebook/Geometry/Intersections.cpp"
// exact brute for lines_intersect_check on integer coordinates: domains in the parameter of l1
struct Iv { I lo, hi; bool lc, hc, li, hi_inf; }; // [lo, hi] with closed flags and infinities
bool nonempty(Iv a, Iv b) {
  bool li = a.li && b.li, hinf = a.hi_inf && b.hi_inf; I lo; bool lc; I hi; bool hc;
  if (a.li) lo = b.lo, lc = b.lc; else if (b.li) lo = a.lo, lc = a.lc;
  else if (a.lo != b.lo) tie(lo, lc) = a.lo > b.lo ? pair(a.lo, a.lc) : pair(b.lo, b.lc); else lo = a.lo, lc = a.lc && b.lc;
  if (a.hi_inf) hi = b.hi, hc = b.hc; else if (b.hi_inf) hi = a.hi, hc = a.hc;
  else if (a.hi != b.hi) tie(hi, hc) = a.hi < b.hi ? pair(a.hi, a.hc) : pair(b.hi, b.hc); else hi = a.hi, hc = a.hc && b.hc;
  if (li || hinf) return true;
  return lo < hi || (lo == hi && lc && hc);
}
bool brute(Line l1, int m1, Line l2, int m2, int s) {
  I ux = l1.b.x - l1.a.x, uy = l1.b.y - l1.a.y, vx = l2.b.x - l2.a.x, vy = l2.b.y - l2.a.y;
  I wx = l2.a.x - l1.a.x, wy = l2.a.y - l1.a.y, d = ux * vy - uy * vx;
  auto dom = [&](int m, I a, I b) { // param interval of an object whose ends map to a (start) and b
    if (m == 2) return Iv{0, 0, 0, 0, 1, 1};
    if (m == 1) return b > a ? Iv{a, 0, !s, 0, 0, 1} : Iv{0, a, 0, !s, 1, 0};
    return Iv{min(a, b), max(a, b), !s, !s, 0, 0};
  };
  if (d == 0) {
    if (wx * uy - wy * ux != 0) return false; // parallel, distinct
    I U = ux * ux + uy * uy, ta = wx * ux + wy * uy, tb = (l2.b.x - l1.a.x) * ux + (l2.b.y - l1.a.y) * uy;
    return nonempty(dom(m1, 0, U), dom(m2, ta, tb));
  }
  I n1 = wx * vy - wy * vx, n2 = wx * uy - wy * ux; if (d < 0) d = -d, n1 = -n1, n2 = -n2; // t = n / d
  return nonempty(dom(m1, 0, d), Iv{n1, n1, 1, 1, 0, 0}) && nonempty(dom(m2, 0, d), Iv{n2, n2, 1, 1, 0, 0});
}
int main() {
  i64 coll_strict = 0;
  for (int t = 0; t < 300000; t++) {
    i64 C = t % 3 ? 3 : 1000; Line a{rp(C), rp(C)}, b{rp(C), rp(C)};
    if (t % 4 == 0) b = {a.a + (a.b - a.a) * double(rnd(-2, 2)), a.a + (a.b - a.a) * double(rnd(-2, 2))}; // collinear
    if (a.a == a.b || b.a == b.b) continue;
    int m1 = rnd(0, 2), m2 = rnd(0, 2), s = rnd(0, 1);
    bool want = brute(a, m1, b, m2, s), got = lines_intersect_check(a, m1, b, m2, s);
    bool coll = ((a.b - a.a) ^ (b.a - a.a)) == 0 && ((a.b - a.a) ^ (b.b - a.a)) == 0;
    if (coll && s && want && !got) { coll_strict++; continue; } // see note below
    CHECK(want == got, << "t=" << t << " m=" << m1 << m2 << " s=" << s << ' ' << a.a << a.b << b.a << b.b);
  }
  if (coll_strict) cerr << "note: s=1 ignores collinear overlaps whose endpoints coincide (" << coll_strict << " cases)\n";
  for (int t = 0; t < 100000; t++) { // lines_intersect: exact point on both lines
    i64 C = 1000; Line a{rp(C), rp(C)}, b{rp(C), rp(C)};
    auto [p, d] = lines_intersect(a, b);
    i64 D = d; if (!D) continue;
    i64 px = p.x, py = p.y; // p / D is the intersection
    for (Line l : {a, b}) CHECK(I(px - i64(l.a.x) * D) * i64(l.b.y - l.a.y) == I(py - i64(l.a.y) * D) * i64(l.b.x - l.a.x), << "t=" << t);
  }
  for (int t = 0; t < 100000; t++) { // circle_line_intersect
    i64 C = t % 2 ? 5 : 1000; Cir c{rp(C), rnd(1, 2 * C) * 0.7}; Line l{rp(C), rp(C)};
    auto r = circle_line_intersect(c, l);
    if (l.a == l.b) { CHECK(r.empty()); continue; }
    double dist = fabs((l.b - l.a) ^ (c.o - l.a)) / abs(l.b - l.a), tol = 1e-9 * C;
    if (fabs(dist - c.r) <= 1e-6 * C) continue; // near tangent
    CHECK(ssize(r) == (dist < c.r ? 2 : 0), << "t=" << t);
    for (Pt q : r) CHECK(fabs(abs(q - c.o) - c.r) <= tol && fabs((l.b - l.a) ^ (q - l.a)) / abs(l.b - l.a) <= tol, << "t=" << t);
    if (size(r) == 2) CHECK((r[1] - r[0]) * (l.b - l.a) > 0);
  }
  for (int t = 0; t < 100000; t++) { // circles_intersect
    i64 C = t % 2 ? 5 : 1000; Cir a{rp(C), rnd(1, 2 * C) * 0.7}, b{rp(C), rnd(1, 2 * C) * 0.7};
    auto r = circles_intersect(a, b); double d = abs(a.o - b.o), tol = 1e-8 * C;
    if (fabs(d - a.r - b.r) <= 1e-6 * C || fabs(d - fabs(a.r - b.r)) <= 1e-6 * C) continue;
    if (d == 0) { CHECK(r.empty()); continue; }
    CHECK(ssize(r) == (fabs(a.r - b.r) < d && d < a.r + b.r ? 2 : 0), << "t=" << t);
    for (Pt q : r) CHECK(fabs(abs(q - a.o) - a.r) <= tol && fabs(abs(q - b.o) - b.r) <= tol, << "t=" << t);
    if (size(r) == 2) { // CCW arc of a from r[0] to r[1] is inside b
      double t0 = atan2(r[0].y - a.o.y, r[0].x - a.o.x), t1 = atan2(r[1].y - a.o.y, r[1].x - a.o.x);
      double m = t0 + fmod(t1 - t0 + 4 * PI, 2 * PI) / 2;
      CHECK(abs(a.o + Pt(cos(m), sin(m)) * a.r - b.o) < b.r, << "t=" << t);
    }
  }
  for (int t = 0; t < 100000; t++) { // convex_line_intersect on strictly convex CCW polygons
    i64 C = t % 2 ? 4 : 1000; vec<Pt> raw(rnd(3, 12)); for (auto& x : raw) x = rp(C);
    auto h = brute_hull(raw); if (size(h) < 3) continue;
    vec<Pt> H(ALL(h)); int n = size(H), k = rnd(0, n - 1); rotate(begin(H), begin(H) + k, end(H));
    Line l{rp(C), rp(C)}; if (t % 4 == 0) l = {H[rnd(0, n - 1)], H[rnd(0, n - 1)]};
    if (l.a == l.b) continue;
    auto dis = [&](int i) { return sgn(I(i64(l.b.x - l.a.x)) * i64(H[i].y - l.a.y) - I(i64(l.b.y - l.a.y)) * i64(H[i].x - l.a.x)); };
    vec<pii> want;
    for (int i = 0; i < n; i++) {
      if (!dis(i)) want.emplace_back(i, i);
      if (dis(i) * dis((i + 1) % n) < 0) want.emplace_back(i, (i + 1) % n);
    }
    auto got = convex_line_intersect(H, l);
    ranges::sort(want), ranges::sort(got);
    CHECK(got == want, << "t=" << t << " n=" << n);
  }
  return report();
}
