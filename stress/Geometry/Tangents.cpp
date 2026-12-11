#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Else/CycTsearch.cpp"
#include "../../codebook/Geometry/Tangents.cpp"
double dl(Pt p, Line l) { return fabs((l.b - l.a) ^ (p - l.a)) / abs(l.b - l.a); }
double side(Pt p, Line l) { return (l.b - l.a) ^ (p - l.a); }
int main() {
  for (int t = 0; t < 100000; t++) { // circle_point_tangent
    i64 C = t % 2 ? 5 : 1000; Cir c{rp(C), rnd(1, C) * 0.9}; Pt p = rp(C);
    if (t % 10 == 0) c.r = abs(p - c.o); // on the circle
    double d = abs(p - c.o), tol = 1e-8 * C; auto r = circle_point_tangent(c, p);
    if (c.r > 0 && fabs(d - c.r) <= 1e-9 * C && sign(abs2(p - c.o) - c.r * c.r) == 0) {
      CHECK(size(r) == 1 && fabs(dl(c.o, r[0]) - c.r) <= tol); continue; }
    if (fabs(d - c.r) <= 1e-6 * C) continue;
    CHECK(ssize(r) == (d > c.r ? 2 : 0), << "t=" << t);
    for (Line l : r) CHECK(l.a == p && fabs(abs(l.b - c.o) - c.r) <= tol && fabs((l.b - c.o) * (l.b - p)) <= tol * C, << "t=" << t);
    if (size(r) == 2) CHECK(abs(r[0].b - r[1].b) > 1e-9);
  }
  for (int t = 0; t < 100000; t++) { // circles_tangent
    i64 C = t % 2 ? 5 : 1000; Cir a{rp(C), rnd(0, C) * 0.9}, b{rp(C), rnd(0, C) * 0.9}; int s1 = t % 4 < 2 ? 1 : -1;
    double d = abs(a.o - b.o), need = s1 == 1 ? fabs(a.r - b.r) : a.r + b.r, tol = 1e-7 * C;
    auto r = circles_tangent(a, b, s1);
    if (d == 0) { CHECK(r.empty()); continue; }
    if (fabs(d - need) <= 1e-6 * C) continue;
    CHECK(ssize(r) == (d > need ? 2 : 0), << "t=" << t << " s1=" << s1);
    for (Line l : r) {
      CHECK(abs(l.b - l.a) > 1e-9);
      CHECK(fabs(dl(a.o, l) - a.r) <= tol && fabs(dl(b.o, l) - b.r) <= tol, << "t=" << t);
      CHECK(fabs(abs(l.a - a.o) - a.r) <= tol, << "t=" << t);
      if (a.r > 1e-9 && b.r > 1e-9) CHECK(sign(side(a.o, l)) * sign(side(b.o, l)) == s1, << "t=" << t << " side");
    }
    if (size(r) == 2) CHECK(fabs(r[0].a.x - r[1].a.x) + fabs(r[0].a.y - r[1].a.y) + fabs(dl(r[1].b, r[0])) > 1e-9 || a.r == 0);
  }
  for (int t = 0; t < 100000; t++) { // point_convex_tangent: C CCW strictly convex, p strictly outside
    i64 C = t % 2 ? 4 : 1000; vec<Pt> raw(rnd(3, 12)); for (auto& x : raw) x = rp(C);
    auto h = brute_hull(raw); if (size(h) < 3) continue;
    int n = size(h); rotate(begin(h), begin(h) + rnd(0, n - 1), end(h));
    Pt p = rp(2 * C); bool out = false;
    for (int i = 0; i < n; i++) if (orie(h[i], h[(i + 1) % n], p) < 0) out = true;
    if (!out) continue;
    auto [x, y] = point_convex_tangent(h, p);
    for (int i = 0; i < n; i++) CHECK(orie(p, h[x], h[i]) >= 0 && orie(p, h[y], h[i]) <= 0, << "t=" << t);
  }
  return report();
}
