#include "../common.h"
const double eps = 1e-8;
int sign(double x) { return fabs(x) <= eps ? 0 : (x > 0 ? 1 : -1); }
#include "../../codebook/Geometry/3DPoint.cpp"
#include "../../codebook/Geometry/3DConvexHull.cpp"
using I = i128;
I vol(const vec<array<i64, 3>>& q, int a, int b, int c, int d) { // exact 6 * signed volume
  auto s = [&](int i, int k) { return I(q[i][k] - q[a][k]); };
  return s(b, 0) * (s(c, 1) * s(d, 2) - s(c, 2) * s(d, 1)) - s(b, 1) * (s(c, 0) * s(d, 2) - s(c, 2) * s(d, 0)) + s(b, 2) * (s(c, 0) * s(d, 1) - s(c, 1) * s(d, 0));
}
int main() {
  for (int t = 0; t < 3000; t++) { // general position: faces = triples with all others strictly on one side
    i64 C = t % 2 ? 50 : 1000; int n = rnd(4, t % 2 ? 10 : 25);
    vec<array<i64, 3>> q; vec<Pt> p;
    while (ssize(q) < n) {
      array<i64, 3> x{rnd(-C, C), rnd(-C, C), rnd(-C, C)}; q.push_back(x); bool ok = true; int m = size(q) - 1;
      for (int a = 0; a < m && ok; a++) for (int b = a + 1; b < m && ok; b++) for (int c = b + 1; c < m && ok; c++) if (!vol(q, a, b, c, m)) ok = false;
      for (int a = 0; a < m && ok; a++) for (int b = a + 1; b < m && ok; b++) { // no 3 collinear
        I cx = I(q[b][1] - q[a][1]) * (q[m][2] - q[a][2]) - I(q[b][2] - q[a][2]) * (q[m][1] - q[a][1]);
        I cy = I(q[b][2] - q[a][2]) * (q[m][0] - q[a][0]) - I(q[b][0] - q[a][0]) * (q[m][2] - q[a][2]);
        I cz = I(q[b][0] - q[a][0]) * (q[m][1] - q[a][1]) - I(q[b][1] - q[a][1]) * (q[m][0] - q[a][0]);
        if (!cx && !cy && !cz) ok = false; }
      if (!ok) q.pop_back();
    }
    for (auto [x, y, z] : q) p.emplace_back(x, y, z);
    set<array<int, 3>> want, got;
    auto norm = [](int a, int b, int c) { // rotate so the smallest index is first (keeps orientation)
      array<int, 3> f{a, b, c}; rotate(begin(f), ranges::min_element(f), end(f)); return f; };
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) for (int c = 0; c < n; c++) if (a != b && b != c && a != c) {
      bool ok = true; for (int d = 0; d < n && ok; d++) if (d != a && d != b && d != c && vol(q, a, b, c, d) >= 0) ok = false;
      if (ok) want.insert(norm(a, b, c)); // outward normal: all others on the negative side
    }
    for (auto f : convex_hull_3D(p)) got.insert(norm(f.a, f.b, f.c));
    CHECK(got == want, << "t=" << t << " n=" << n << " got " << size(got) << " want " << size(want));
  }
  // 3DPoint helpers
  for (int t = 0; t < 100000; t++) {
    auto r = [] { return Pt(rnd(-100, 100), rnd(-100, 100), rnd(-100, 100)); };
    Pt a = r(), b = r(), c = r(), o = r(), u = r(), v = r(); Pt n = cross3(a, b, c);
    if (abs(n) < 1) continue;
    Pt pr = proj(o, a, b, c);
    CHECK(fabs(volume(a, b, c, pr)) <= 1e-6 * abs(n) && abs((o - pr) ^ n) <= 1e-6 * abs(n) * abs(o - pr), << "proj t=" << t);
    CHECK(fabs(area(a, b, c) - abs(n)) <= 1e-9 * abs(n));
    CHECK(coplaner(a, b, c, pr) && (fabs(volume(a, b, c, o)) < 1e-9 || !coplaner(a, b, c, o)));
    Pt x = line_plane_intersect(u, v, a, b, c);
    if (sign(n * (u - v)) == 0) { CHECK(x == Pt(-1, -1, -1)); continue; }
    CHECK(fabs(volume(a, b, c, x)) <= 1e-6 * abs(n) * max(1.0, abs(x)), << "lpi t=" << t);
    CHECK(abs((x - u) ^ (v - u)) <= 1e-6 * abs(v - u) * max(1.0, abs(x - u)), << "lpi line t=" << t);
  }
  return report();
}
