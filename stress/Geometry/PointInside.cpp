#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/PointInside.cpp"
int main() {
  for (int t = 0; t < 30000; t++) { // point_in_convex: strictly convex, either orientation
    i64 C = t % 2 ? 4 : 1e9; vec<Pt> raw(rnd(1, 12)); for (auto& x : raw) x = rp(C);
    auto h = brute_hull(raw); if (t % 4 == 0) ranges::reverse(h);
    Pt q = t % 3 ? rp(C) : h[rnd(0, ssize(h) - 1)];
    int in = 1, on = 0, k = size(h); // brute
    if (k == 1) in = 0, on = same(q, h[0]);
    else if (k == 2) in = 0, on = onseg(h[0], h[1], q);
    else {
      int s = orie(h[0], h[1], h[2]);
      for (int i = 0; i < k; i++) { int o = orie(h[i], h[(i + 1) % k], q) * s; if (o < 0) in = 0; if (o == 0 && onseg(h[i], h[(i + 1) % k], q)) on = 1; }
      if (on) in = 0; if (!in && !on) on = 0;
    }
    CHECK(point_in_convex(h, q, true) == bool(in), << "t=" << t << " k=" << k);
    CHECK(point_in_convex(h, q, false) == bool(in || on), << "t=" << t << " k=" << k);
  }
  for (int t = 0; t < 30000; t++) { // point_in_poly: simple (star) polygons, either orientation
    i64 C = t % 2 ? 5 : 1e9; int n = rnd(3, 10); auto p = star(n, C); if (t % 3 == 0) ranges::reverse(p);
    Pt q = t % 4 ? rp(C) : t % 8 ? p[rnd(0, n - 1)] : Pt((p[0].x + p[1].x) / 2, (p[0].y + p[1].y) / 2);
    int edge = 0, cnt = 0;
    for (int i = 0; i < n; i++) {
      Pt a = p[i], b = p[(i + 1) % n];
      if (onseg(a, b, q)) edge = 1;
      if ((a.y > q.y) != (b.y > q.y)) { // crossing x vs q.x, exact
        int o = orie(a, b, q); if ((b.y > a.y) ? o > 0 : o < 0) cnt ^= 1; }
    }
    int want = edge ? 0 : cnt ? 1 : -1;
    CHECK(point_in_poly(p, q, 1) == want, << "t=" << t);
    CHECK(point_in_poly(p, q, 0) == (edge ? 1 : want), << "t=" << t);
  }
  for (int t = 0; t < 30000; t++) { // point_in_cc vs exact rational circumcircle; CCW triangles only
    i64 C = t % 2 ? 6 : 1e6; array<Pt, 3> a{rp(C), rp(C), rp(C)}; Pt q = t % 5 ? rp(C) : a[1];
    int o = orie(a[0], a[1], a[2]); if (!o) continue; if (o < 0) swap(a[1], a[2]);
    // |q - O|^2 vs R^2 with O = circumcenter, scaled by D = 2 * cross (exact in i128)
    I bx = a[1].x - a[0].x, by = a[1].y - a[0].y, cx = a[2].x - a[0].x, cy = a[2].y - a[0].y;
    I D = 2 * (bx * cy - by * cx), B2 = bx * bx + by * by, C2 = cx * cx + cy * cy;
    I ux = cy * B2 - by * C2, uy = bx * C2 - cx * B2; // O - a0 = (ux, uy) / D
    I qx = (q.x - a[0].x) * D - ux, qy = (q.y - a[0].y) * D - uy;
    I lhs = qx * qx + qy * qy, rhs = ux * ux + uy * uy; // < : inside
    bool in = lhs < rhs, r = point_in_cc(a, q);
    CHECK(r == in, << "t=" << t);
  }
  return report();
}
