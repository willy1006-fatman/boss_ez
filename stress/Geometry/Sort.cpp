#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/VectorInPoly.cpp"
bool contain(Cir a, Cir b) { // a strictly inside b
  return b.r > a.r && abs2(a.o - b.o) < (b.r - a.r) * (b.r - a.r); }
#include "../../codebook/Geometry/Sort.cpp"
using LD = long double;
bool seg_cross(Pt a, Pt b, Pt c, Pt d) { // any common point
  int o1 = orie(a, b, c), o2 = orie(a, b, d), o3 = orie(c, d, a), o4 = orie(c, d, b);
  if (o1 * o2 < 0 && o3 * o4 < 0) return true;
  return onseg(a, b, c) || onseg(a, b, d) || onseg(c, d, a) || onseg(c, d, b);
}
int main() {
  for (int t = 0; t < 100000; t++) { // cmp_line
    i64 C = t % 2 ? 5 : 1e6; Pt a = rp(C), b = rp(C); if (same(a, b)) continue;
    Pt d = b - a; i64 g = gcd(i64(d.x), i64(d.y)); d = Pt(d.x / g, d.y / g);
    Pt s = a + d * rnd(-5, 5), u = a + d * rnd(-5, 5);
    I k = I(i64((u - s).x)) * i64((b - a).x) + I(i64((u - s).y)) * i64((b - a).y);
    CHECK(cmp_line(s, u, a, b) == (k > 0), << "t=" << t);
  }
  for (int t = 0; t < 100000; t++) { // cmp_fraction_polar: points num / den, den > 0
    i64 C = t % 2 ? 4 : 1000; auto rq = [&] { return pair<Pt, ll>(rp(C), rnd(1, t % 2 ? 3 : 1000)); };
    auto o = rq(), s = rq(), u = rq();
    auto ang = [&](pair<Pt, ll> p) { LD x = LD(p.first.x) / p.second - LD(o.first.x) / o.second, y = LD(p.first.y) / p.second - LD(o.first.y) / o.second;
      LD a = atan2l(y, x); if (a < 0) a += 2 * acosl(-1); return pair(a, x == 0 && y == 0); };
    auto [as, zs] = ang(s); auto [au, zu] = ang(u);
    if (zs || zu || fabsl(as - au) < 1e-12) continue; // ties/zero vectors: skip
    CHECK(cmp_fraction_polar(o, s, u) == (as < au), << "t=" << t);
  }
  for (int t = 0; t < 100000; t++) { // Seg: sweep order of non-touching segments with a.x < b.x
    i64 C = t % 2 ? 5 : 1e6; Seg s{rp(C), rp(C)}, u{rp(C), rp(C)};
    if (s.a.x > s.b.x) swap(s.a, s.b); if (u.a.x > u.b.x) swap(u.a, u.b);
    if (t % 4 == 0) u.a = s.a; // shared left endpoint
    if (s.a.x == s.b.x || u.a.x == u.b.x) continue;
    bool share = same(s.a, u.a);
    if (share ? (orie(s.a, s.b, u.b) == 0) : seg_cross(s.a, s.b, u.a, u.b)) continue;
    i64 L = max(s.a.x, u.a.x), R = min(s.b.x, u.b.x); if (L > R) continue;
    // compare y at x = (L + R) / 2 exactly: y_s(x) < y_u(x)
    auto yv = [&](Seg g, I num, I den) { // y * den * (g.b.x - g.a.x) at x = num / den
      return I(g.a.y) * den * (g.b.x - g.a.x) + (num - I(g.a.x) * den) * (g.b.y - g.a.y); };
    I num = I(L) + R, den = 2, ys = yv(s, num, den) * (u.b.x - u.a.x), yu = yv(u, num, den) * (s.b.x - s.a.x);
    if (ys == yu) continue;
    CHECK((s < u) == (ys < yu) && (u < s) == (yu < ys), << "t=" << t << " share=" << share);
  }
  for (int t = 0; t < 100000; t++) { // Polar_Seg: closer to the origin first, along a common ray
    i64 C = t % 2 ? 5 : 1e5; Polar_Seg s{rp(C), rp(C)}, u{rp(C), rp(C)};
    if (t % 4 == 0) u.a = s.a;
    if (orie(Pt(0, 0), s.a, s.b) <= 0 || orie(Pt(0, 0), u.a, u.b) <= 0) continue;
    bool share = same(s.a, u.a);
    if (share ? orie(s.a, s.b, u.b) == 0 : seg_cross(s.a, s.b, u.a, u.b)) continue;
    auto inr = [](Polar_Seg g, Pt d) { return orie(Pt(0, 0), g.a, d) >= 0 && orie(Pt(0, 0), d, g.b) >= 0; };
    auto lam = [](Polar_Seg g, LD dx, LD dy) { // ray d * lam hits line g
      return LD(cr(g.a, g.b)) / (dx * (g.b.y - g.a.y) - dy * (g.b.x - g.a.x)); };
    LD dx, dy;
    if (share) { LD th = atan2l(s.a.y, s.a.x) + 1e-7; dx = cosl(th), dy = sinl(th); }
    else if (inr(s, u.a) && !same(u.a, s.b)) dx = u.a.x, dy = u.a.y;
    else if (inr(u, s.a) && !same(s.a, u.b)) dx = s.a.x, dy = s.a.y;
    else continue; // no common ray with positive overlap
    LD ls = lam(s, dx, dy), lu = lam(u, dx, dy);
    if (fabsl(ls - lu) <= 1e-9 * max(ls, lu)) continue;
    CHECK((s < u) == (ls < lu) && (u < s) == (lu < ls), << "t=" << t << " share=" << share);
  }
  for (int t = 0; t < 20000; t++) { // Arc: top-to-bottom order at a sweep x, nested/disjoint circles
    i64 C = t % 2 ? 8 : 1000; vec<Cir> cs;
    for (int k = 0; k < 40 && ssize(cs) < 6; k++) {
      Cir c{rp(C), double(rnd(1, C)), int(size(cs))}; bool ok = true;
      for (auto& d : cs) { i64 D = abs2(c.o - d.o); double s1 = c.r + d.r, s2 = c.r - d.r;
        if (!(D > s1 * s1 || D < s2 * s2)) ok = false; }
      if (ok) cs.push_back(c);
    }
    double x = rnd(-C, C) + 0.5; vector<pair<Arc, double>> as;
    for (auto& c : cs) { double h2 = c.r * c.r - (x - c.o.x) * (x - c.o.x);
      if (h2 > 0) as.push_back({Arc{c, 0}, c.o.y + sqrt(h2)}), as.push_back({Arc{c, 1}, c.o.y - sqrt(h2)}); }
    for (auto& [p, yp] : as) for (auto& [q, yq] : as) if (&p != &q)
      CHECK((p < q) == (yp > yq), << "t=" << t);
  }
  return report();
}
