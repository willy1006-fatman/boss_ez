#define GEO_DOUBLE
#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/Heart.cpp"
double dl(Pt p, Pt a, Pt b) { return fabs((b - a) ^ (p - a)) / abs(b - a); } // dist to line ab
int main() {
  for (int t = 0; t < 100000; t++) {
    i64 C = t % 2 ? 10 : 1e4; Pt a = rp(C), b = rp(C), c = rp(C);
    double A2 = fabs((b - a) ^ (c - a)); if (A2 < 1) continue; // nondegenerate
    double sc = max({abs(a - b), abs(b - c), abs(c - a)}), tol = 1e-7 * sc;
    if (A2 < 1e-3 * sc * sc) tol = 1e-4 * sc; // very thin triangles lose precision
    Pt o = circenter(a, b, c);
    CHECK(fabs(abs(o - a) - abs(o - b)) <= tol && fabs(abs(o - a) - abs(o - c)) <= tol, << "circ t=" << t);
    Pt i = incenter(a, b, c); double r = A2 / (abs(a - b) + abs(b - c) + abs(c - a));
    CHECK(fabs(dl(i, a, b) - r) <= tol && fabs(dl(i, b, c) - r) <= tol && fabs(dl(i, c, a) - r) <= tol, << "in t=" << t);
    CHECK(orie(a, b, c) * ((b - a) ^ (i - a)) > 0, << "in inside t=" << t); // same side as c
    Pt g = masscenter(a, b, c);
    CHECK(fabs(g.x - (a.x + b.x + c.x) / 3) <= 1e-9 * sc && fabs(g.y - (a.y + b.y + c.y) / 3) <= 1e-9 * sc);
    Pt h = orthocenter(a, b, c); double s2 = sc * sc;
    CHECK(fabs((h - a) * (b - c)) <= 1e-6 * s2 && fabs((h - b) * (c - a)) <= 1e-6 * s2, << "ortho t=" << t);
  }
  return report();
}
