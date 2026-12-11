#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/VectorInPoly.cpp"
// exact CCW angle order from base direction b: key(v) = (half, v), compare within half by cross
bool lessang(Pt b, Pt u, Pt v) { // angle(b -> u) < angle(b -> v), angles in [0, 2pi)
  auto half = [&](Pt w) { i64 c = cr(b, w), d = b.x * w.x + b.y * w.y; return c > 0 || (c == 0 && d > 0) ? 0 : (c == 0 && d < 0 ? 1 : (c > 0 ? 0 : 1)); };
  auto h = [&](Pt w) { i64 c = cr(b, w), d = b.x * w.x + b.y * w.y; if (c == 0 && d > 0) return 0; return c > 0 ? 1 : (c == 0 ? 2 : 3); };
  (void)half; int hu = h(u), hv = h(v);
  if (hu != hv) return hu < hv;
  return hu % 2 == 1 && cr(u, v) > 0;
}
int main() {
  for (int t = 0; t < 200000; t++) {
    i64 C = t % 2 ? 3 : 1e9; Pt prv = rp(C), cur = rp(C), nxt = rp(C), p = rp(C);
    if (same(prv, cur) || same(nxt, cur) || same(p, cur)) continue;
    Pt a = nxt - cur, b = prv - cur, d = p - cur;
    if (cr(a, b) == 0 && a.x * b.x + a.y * b.y > 0) continue; // spike: angle 0 or 2pi
    // interior angle of a CCW polygon at cur: from a = nxt - cur CCW to b = prv - cur
    bool zero = cr(a, d) == 0 && a.x * d.x + a.y * d.y > 0, edge2 = cr(b, d) == 0 && b.x * d.x + b.y * d.y > 0;
    bool inside_closed = zero || !lessang(a, b, d); // angle(d) <= angle(b)
    bool inside_open = !zero && !edge2 && lessang(a, d, b);
    CHECK(inside(prv, cur, nxt, p, 0) == inside_closed, << "t=" << t);
    CHECK(inside(prv, cur, nxt, p, 1) == inside_open, << "t=" << t);
  }
  return report();
}
