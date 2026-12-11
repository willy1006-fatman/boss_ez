#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/MinkowskiSum_Linear.cpp"
vec<Pt> strict(vec<Pt> v) { // drop collinear / duplicate vertices of a convex cyclic polygon
  for (bool ch = true; ch && size(v) > 1; ) {
    ch = false;
    for (int i = 0, n = size(v); i < n && n > 1; i++) {
      Pt a = v[(i + n - 1) % n], b = v[i], c = v[(i + 1) % n];
      if (same(a, b) || (n > 2 && orie(a, b, c) == 0)) { v.erase(begin(v) + i), ch = true; break; }
    }
  }
  if (size(v) == 2 && same(v[0], v[1])) v.pop_back();
  return v;
}
int main() {
  for (int t = 0; t < 20000; t++) {
    i64 C = t % 2 ? 4 : 1e8; vec<Pt> a(rnd(1, 10)), b(rnd(1, 10));
    for (auto& x : a) x = rp(C); for (auto& x : b) x = rp(C);
    auto P = brute_hull(a), Q = brute_hull(b);
    if (size(P) < 2 || size(Q) < 2) continue; // a single point walks out of range (not a polygon)
    if (t % 3 == 0) rotate(begin(P), begin(P) + rnd(0, ssize(P) - 1), end(P)); // any start
    vec<Pt> s; for (Pt x : P) for (Pt y : Q) s.push_back(x + y);
    auto want = brute_hull(s), got = strict(minkowski(P, Q));
    if (size(got) > 2) { // rotate to the lexicographically smallest
      auto m = ranges::min_element(got, [](Pt x, Pt y) { return pair(x.x, x.y) < pair(y.x, y.y); });
      rotate(begin(got), m, end(got));
    } else ranges::sort(got, [](Pt x, Pt y) { return pair(x.x, x.y) < pair(y.x, y.y); });
    CHECK(size(got) == size(want) && ranges::equal(got, want, same), << "t=" << t << " |P|=" << size(P) << " |Q|=" << size(Q));
  }
  return report();
}
