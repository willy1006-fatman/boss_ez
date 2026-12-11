#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/Heart.cpp"
#include "../../codebook/Geometry/Minimum_Enclosing_Circle.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    i64 C = t % 2 ? 5 : 1e4; vec<Pt> p(rnd(1, 25)); for (auto& x : p) x = rp(C);
    // brute: min over circles from 2 or 3 points that cover everything
    double best = 0; int n = size(p);
    auto covers = [&](Pt o, double r) { for (Pt q : p) if (abs(q - o) > r * (1 + 1e-9) + 1e-9) return false; return true; };
    best = 1e18;
    if (ranges::all_of(p, [&](Pt q) { return q == p[0]; })) best = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
      Pt o = (p[i] + p[j]) / 2; if (covers(o, abs(p[i] - o))) best = min(best, abs(p[i] - o));
      for (int k = j + 1; k < n; k++) if (fabs((p[j] - p[i]) ^ (p[k] - p[i])) > 0.5) {
        Pt c = circenter(p[i], p[j], p[k]); if (covers(c, abs(p[i] - c))) best = min(best, abs(p[i] - c)); }
    }
    Cir c = min_enclosing(p);
    CHECK(fabs(c.r - best) <= 1e-7 * max(1.0, best), << "t=" << t << ' ' << c.r << ' ' << best);
    CHECK(covers(c.o, c.r * (1 + 1e-7) + 1e-7), << "t=" << t);
  }
  return report();
}
