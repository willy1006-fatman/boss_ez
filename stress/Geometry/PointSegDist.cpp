#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/PointSegDist.cpp"
int main() {
  for (int t = 0; t < 200000; t++) {
    i64 C = t % 2 ? 4 : 1e6; Pt a = rp(C), b = t % 10 ? rp(C) : a, p = rp(C);
    long double best = 1e30; // dense sampling + exact clamp projection
    long double dx = b.x - a.x, dy = b.y - a.y, L = dx * dx + dy * dy;
    long double s = L ? clamp(((p.x - a.x) * dx + (p.y - a.y) * dy) / L, 0.0L, 1.0L) : 0;
    for (long double u : {0.0L, 1.0L, s}) best = min(best, hypotl(a.x + u * dx - p.x, a.y + u * dy - p.y));
    double r = point_segment_dist(a, b, p);
    CHECK(fabsl(r - best) <= 1e-6 * max(1.0L, best), << "t=" << t << ' ' << r << ' ' << double(best));
  }
  return report();
}
