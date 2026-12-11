#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/Intersection_of_Polygon_and_Circle.cpp"
// brute: integrate the vertical cross-section length; pieces split at vertex x's (vertical
// edges make jumps), x = L + (R - L)(1 - cos(ph)) / 2 handles the sqrt ends of the circle
long double brute(const vec<Pt>& p, Pt o, double r) {
  const int M = 3000; long double s = 0; int n = size(p);
  vector<long double> xs{o.x - r, o.x + r};
  for (Pt a : p) if (o.x - r < a.x && a.x < o.x + r) xs.push_back(a.x);
  ranges::sort(xs);
  for (int j = 0; j + 1 < ssize(xs); j++) {
    long double L = xs[j], R = xs[j + 1]; if (R - L < 1e-12) continue;
    for (int k = 0; k < M; k++) {
      long double ph = PI * (k + 0.5) / M, x = L + (R - L) * (1 - cosl(ph)) / 2;
      long double h = sqrtl(max(0.0L, (long double)r * r - (x - o.x) * (x - o.x)));
      vector<long double> ys;
      for (int i = 0; i < n; i++) {
        Pt a = p[i], b = p[(i + 1) % n];
        if ((a.x <= x) != (b.x <= x)) ys.push_back(a.y + (b.y - a.y) * (x - a.x) / (b.x - a.x));
      }
      ranges::sort(ys); long double len = 0;
      for (int i = 0; i + 1 < ssize(ys); i += 2) len += max(0.0L, min(ys[i + 1], o.y + h) - max(ys[i], o.y - h));
      s += len * (R - L) / 2 * sinl(ph) * (PI / M);
    }
  }
  return s;
}
int main() {
  for (int t = 0; t < 800; t++) {
    i64 C = t % 2 ? 6 : 1000; int n = rnd(3, 10); auto p = star(n, C); if (t % 3 == 0) ranges::reverse(p);
    Pt o = rp(C); double r = rnd(1, 2 * C) * 0.6;
    long double want = brute(p, o, r); double got = area_poly_circle(p, o, r);
    CHECK(fabsl(got - want) <= 1e-5 * C * C, << "t=" << t << ' ' << got << ' ' << double(want));
  }
  return report();
}
