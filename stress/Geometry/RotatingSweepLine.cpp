#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/RotatingSweepLine.cpp"
// every call: u, v adjacent and just swapped (v now first), at is the inverse of ord, ord non-decreasing in
// (p[v] - p[u]) ^ p, directions non-decreasing in angle within [0, pi); n(n - 1) / 2 calls; at the end ord is
// the initial order reversed (half turn). Many collinear points (C = 2, 3) exercise the bubble-order tie-break
int t;
int main() {
  for (t = 0; t < 20000; t++) {
    i64 C = t % 3 == 0 ? 2 : t % 3 == 1 ? 3 : 1e6; int n = rnd(1, t % 3 == 2 ? 30 : 20); vec<Pt> p;
    for (int tries = 0; ssize(p) < n && tries < 1000; tries++) { Pt q = rp(C); if (ranges::none_of(p, [&](Pt r) { return same(q, r); })) p.push_back(q); }
    n = size(p); auto e = rotating_events(p);
    CHECK(ssize(e) == n * (n - 1) / 2, << "t=" << t);
    vec<int> init(n); iota(ALL(init), 0); ranges::sort(init, [&](int i, int j) { return pair(p[i].y, p[i].x) < pair(p[j].y, p[j].x); });
    int calls = 0; Pt last; vec<int> fin;
    rotating_sweepline(p, e, [&](int u, int v, auto &ord, auto &at) {
      Pt d = p[v] - p[u]; calls++;
      CHECK(at[v] + 1 == at[u], << "t=" << t);
      CHECK(d.y > 0 || (d.y == 0 && d.x > 0), << "t=" << t); // angle in [0, pi)
      if (calls > 1) CHECK(cr(last, d) >= 0, << "t=" << t);
      last = d;
      for (int i = 0; i < n; i++) CHECK(at[ord[i]] == i);
      for (int i = 0; i + 1 < n; i++) CHECK(cr(d, p[ord[i]]) <= cr(d, p[ord[i + 1]]), << "t=" << t);
      fin = ord; });
    CHECK(calls == n * (n - 1) / 2);
    if (n > 1) { ranges::reverse(init); CHECK(fin == init, << "t=" << t); }
  }
  return report();
}
