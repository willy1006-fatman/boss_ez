#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Else/CycTsearch.cpp"
#include "../../codebook/Geometry/Intersections.cpp"
#include "../../codebook/Geometry/PolyCut.cpp"
// keeps the closed right side of s -> e (ori(s, e, p) <= 0); signed area vs an independent clip
int main() {
  for (int t = 0; t < 100000; t++) {
    i64 C = t % 2 ? 5 : 1000; int n = rnd(3, 10);
    vec<Pt> q = t % 3 ? star(n, C) : brute_hull([&] { vec<Pt> v(n); for (auto& x : v) x = rp(C); return v; }());
    if (size(q) < 3) continue;
    Pt s = rp(C), e = rp(C); if (t % 5 == 0) s = q[0], e = q[rnd(1, ssize(q) - 1)];
    if (s == e) continue;
    auto f = [&](Pt p) { return (long double)(e.x - s.x) * (p.y - s.y) - (long double)(e.y - s.y) * (p.x - s.x); }; // > 0: left
    vector<pair<long double, long double>> w; int m = size(q);
    for (int i = 0; i < m; i++) {
      Pt a = q[i], b = q[(i + 1) % m]; long double fa = f(a), fb = f(b);
      if (fa <= 0) w.push_back({a.x, a.y});
      if ((fa < 0 && fb > 0) || (fa > 0 && fb < 0)) { long double u = fa / (fa - fb); w.push_back({a.x + u * (b.x - a.x), a.y + u * (b.y - a.y)}); }
    }
    long double A = 0; for (int i = 0; i < ssize(w); i++) A += w[i].first * w[(i + 1) % size(w)].second - w[i].second * w[(i + 1) % size(w)].first;
    auto r = cut(q, s, e);
    CHECK(fabsl(area2(r) - A) <= 1e-6 * C * C, << "t=" << t << ' ' << area2(r) << ' ' << double(A));
    for (Pt p : r) CHECK(f(p) <= 1e-6 * C * C, << "t=" << t);
  }
  return report();
}
