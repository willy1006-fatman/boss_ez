#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/PointInside.cpp"
#include "../../codebook/Geometry/DelaunayTriangulation.cpp"
#include "../../codebook/Geometry/Triangulation_Vonoroi.cpp"
using LD = long double;
LD cell(const vec<Line>& ls, i64 B) { // clip the box by the closed left sides
  vector<pair<LD, LD>> w{{-B, -B}, {B, -B}, {B, B}, {-B, B}};
  for (auto [a, b] : ls) {
    auto f = [&](pair<LD, LD> p) { return (LD)(b.x - a.x) * (p.second - a.y) - (LD)(b.y - a.y) * (p.first - a.x); };
    vector<pair<LD, LD>> nw;
    for (int i = 0; i < ssize(w); i++) { auto p = w[i], q = w[(i + 1) % size(w)]; LD fp = f(p), fq = f(q);
      if (fp >= 0) nw.push_back(p);
      if ((fp < 0 && fq > 0) || (fp > 0 && fq < 0)) { LD u = fp / (fp - fq); nw.push_back({p.first + u * (q.first - p.first), p.second + u * (q.second - p.second)}); } }
    w = nw;
  }
  LD A = 0; for (int i = 0; i < ssize(w); i++) A += w[i].first * w[(i + 1) % size(w)].second - w[i].second * w[(i + 1) % size(w)].first;
  return A / 2;
}
int main() {
  for (int t = 0; t < 3000; t++) {
    i64 C = t % 2 ? 4 : 1000, B = 100 * C; int n = rnd(1, 25); vec<Pt> p;
    while (ssize(p) < n) { Pt q = rp(C) * 2; if (ranges::none_of(p, [&](Pt r) { return same(q, r); })) p.push_back(q); if (C == 4 && ssize(p) >= 81) break; }
    n = size(p); auto res = build_voronoi_line(p);
    CHECK(ssize(res) == n);
    for (int u = 0; u < n; u++) {
      for (Line l : res[u]) CHECK(orie(l.a, l.b, p[u]) > 0, << "t=" << t); // site on the left
      vec<Line> all; // brute: all bisectors
      for (int v = 0; v < n; v++) if (v != u) { Pt m = (p[u] + p[v]) / 2; all.push_back({m, m + perp(p[v] - p[u])}); }
      LD a = cell(res[u], B), b = cell(all, B);
      CHECK(fabsl(a - b) <= 1e-9 * B * B, << "t=" << t << " u=" << u << ' ' << double(a) << ' ' << double(b));
    }
  }
  return report();
}
