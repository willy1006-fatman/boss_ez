#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Else/CycTsearch.cpp"
#include "../../codebook/Geometry/Intersections.cpp"
#include "../../codebook/Geometry/VectorInPoly.cpp"
bool contain(Cir, Cir) { return false; } // Sort.cpp's Arc needs it; unused
#include "../../codebook/Geometry/Sort.cpp"
#include "../../codebook/Geometry/Union_of_Polygons.cpp"
// brute: union cross-section length is linear between vertex x's and edge-crossing x's
long double brute(const vec<vec<Pt>>& P) {
  vector<long double> xs; vec<pair<Pt, Pt>> E;
  for (auto& p : P) for (int i = 0; i < ssize(p); i++) E.push_back({p[i], p[(i + 1) % size(p)]}), xs.push_back(p[i].x);
  for (auto [a, b] : E) for (auto [c, d] : E) {
    long double den = (long double)(b.x - a.x) * (d.y - c.y) - (long double)(b.y - a.y) * (d.x - c.x);
    if (den == 0) continue;
    long double u = ((long double)(c.x - a.x) * (d.y - c.y) - (long double)(c.y - a.y) * (d.x - c.x)) / den;
    if (0 <= u && u <= 1) xs.push_back(a.x + u * (b.x - a.x));
  }
  ranges::sort(xs); long double s = 0;
  for (int j = 0; j + 1 < ssize(xs); j++) {
    long double L = xs[j], R = xs[j + 1]; if (R - L < 1e-12) continue;
    long double x = (L + R) / 2; vector<pair<long double, long double>> iv;
    for (auto& p : P) {
      vector<long double> ys;
      for (int i = 0; i < ssize(p); i++) { Pt a = p[i], b = p[(i + 1) % size(p)];
        if ((a.x <= x) != (b.x <= x)) ys.push_back(a.y + (b.y - a.y) * (x - a.x) / (b.x - a.x)); }
      ranges::sort(ys); for (int i = 0; i + 1 < ssize(ys); i += 2) iv.push_back({ys[i], ys[i + 1]});
    }
    ranges::sort(iv); long double len = 0, hi = -1e30;
    for (auto [l, r] : iv) if (r > hi) len += r - max(l, hi), hi = r;
    s += len * (R - L);
  }
  return s;
}
int main() {
  for (int t = 0; t < 3000; t++) {
    i64 C = t % 2 ? 4 : 1000; int k = rnd(1, 4); vec<vec<Pt>> P;
    for (int i = 0; i < k; i++) {
      Pt sh = rp(C / 2); auto s = star(rnd(3, 6), C / 2 + 1); for (auto& x : s) x = x + sh; P.push_back(s);
    }
    if (t % 4 == 0) P.push_back(P[0]); // identical copies
    if (t % 6 == 0) { auto q = P[0]; rotate(begin(q), begin(q) + 1, end(q)); P.push_back(q); }
    long double want = brute(P); double got = polys_union_area(P);
    CHECK(fabsl(got - want) <= 1e-6 * max(1.0L, want), << "t=" << t << ' ' << got << ' ' << double(want));
  }
  return report();
}
