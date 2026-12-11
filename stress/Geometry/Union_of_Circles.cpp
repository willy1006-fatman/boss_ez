#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Else/CycTsearch.cpp"
#include "../../codebook/Geometry/Intersections.cpp"
#include "../../codebook/Geometry/Union_of_Circles.cpp"
// brute: integrate the union length of vertical chords; pieces split at circle ends and at
// x-coordinates of pairwise intersections, x = L + (R - L)(1 - cos(ph)) / 2 within a piece
long double brute(const vec<Cir>& c) {
  vector<long double> xs;
  for (auto& a : c) xs.push_back(a.o.x - a.r), xs.push_back(a.o.x + a.r);
  for (auto& a : c) for (auto& b : c) for (Pt q : circles_intersect(a, b)) xs.push_back(q.x);
  ranges::sort(xs); const int M = 400; long double s = 0;
  for (int j = 0; j + 1 < ssize(xs); j++) {
    long double L = xs[j], R = xs[j + 1]; if (R - L < 1e-12) continue;
    for (int k = 0; k < M; k++) {
      long double ph = PI * (k + 0.5) / M, x = L + (R - L) * (1 - cosl(ph)) / 2;
      vector<pair<long double, long double>> iv;
      for (auto& a : c) { long double d = (long double)a.r * a.r - (x - a.o.x) * (x - a.o.x); if (d > 0) iv.push_back({a.o.y - sqrtl(d), a.o.y + sqrtl(d)}); }
      ranges::sort(iv); long double len = 0, hi = -1e30;
      for (auto [l, r] : iv) { if (r > hi) len += r - max(l, hi), hi = r; }
      s += len * (R - L) / 2 * sinl(ph) * (PI / M);
    }
  }
  return s;
}
int main() {
  for (int t = 0; t < 1500; t++) {
    i64 C = t % 2 ? 6 : 1000; vec<Cir> c(rnd(1, 7));
    for (auto& x : c) x = {rp(C), rnd(1, C) * 0.7};
    if (t % 5 == 0) c.push_back({c[0].o, c[0].r * 0.5}); // nested, concentric
    if (t % 7 == 0) c.push_back({c[0].o + Pt(c[0].r * 0.3, 0), c[0].r * 0.4}); // inside
    // identical circles must be removed first (each would treat the other as covering it)
    ranges::sort(c, {}, [](const Cir& a) { return tuple(a.o.x, a.o.y, a.r); });
    c.erase(unique(ALL(c), [](const Cir& a, const Cir& b) { return a.o == b.o && a.r == b.r; }), end(c));
    long double want = brute(c); double got = circles_union_area(c);
    CHECK(fabsl(got - want) <= 1e-5 * max(1.0L, want), << "t=" << t << ' ' << got << ' ' << double(want));
  }
  return report();
}
