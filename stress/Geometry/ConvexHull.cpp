#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/ConvexHull.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    int n = rnd(1, t < 10000 ? 8 : 40); i64 C = t % 3 ? 3 : 1e9;
    vec<Pt> p(n); for (auto& x : p) x = rp(C);
    if (t % 5 == 0) for (auto& x : p) x = Pt(x.x, x.x * 2 + 1); // all collinear
    auto h = convex_hull(p), b = brute_hull(p);
    if (size(b) == 1) { CHECK(size(h) >= 1 && ranges::all_of(h, [&](Pt q) { return same(q, b[0]); })); continue; }
    CHECK(size(h) == size(b) && ranges::equal(h, b, same), << "t=" << t << " n=" << n);
  }
  return report();
}
