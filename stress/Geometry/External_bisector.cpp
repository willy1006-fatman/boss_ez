#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/External_bisector.cpp"
// the returned vector bisects the angle between p1->p2 and p1->p3 (internal bisector at p1)
int main() {
  for (int t = 0; t < 100000; t++) {
    i64 C = t % 2 ? 5 : 1e4; Pt a = rp(C), b = rp(C), c = t % 20 ? rp(C) : a;
    if (a == b) continue;
    Pt v = external_bisector(a, b, c), u = b - a, w = c - a;
    if (abs(w) == 0) { CHECK(v == u); continue; }
    if (fabs(u ^ w) < 1e-9 && u * w < 0) continue; // opposite: bisector is 0
    double cu = (v * u) / abs(v) / abs(u), cw = (v * w) / abs(v) / abs(w);
    CHECK(fabs(cu - cw) <= 1e-9, << "t=" << t);
    CHECK(fabs(abs(v) - abs(u + w * (abs(u) / abs(w)))) <= 1e-9 * abs(u));
  }
  return report();
}
