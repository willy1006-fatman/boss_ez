#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/HalfPlaneIntersection.cpp"
// keep the closed left side of a -> b; brute: clip a big box, compare areas
using LD = long double;
LD clip_area(const vec<Line>& ls, i64 B) {
  vector<pair<LD, LD>> w{{-B, -B}, {B, -B}, {B, B}, {-B, B}};
  for (auto [a, b] : ls) {
    auto f = [&](pair<LD, LD> p) { return (LD)(b.x - a.x) * (p.second - a.y) - (LD)(b.y - a.y) * (p.first - a.x); };
    vector<pair<LD, LD>> nw;
    for (int i = 0; i < ssize(w); i++) {
      auto p = w[i], q = w[(i + 1) % size(w)]; LD fp = f(p), fq = f(q);
      if (fp >= 0) nw.push_back(p);
      if ((fp < 0 && fq > 0) || (fp > 0 && fq < 0)) { LD u = fp / (fp - fq); nw.push_back({p.first + u * (q.first - p.first), p.second + u * (q.second - p.second)}); }
    }
    w = nw;
  }
  LD A = 0; for (int i = 0; i < ssize(w); i++) A += w[i].first * w[(i + 1) % size(w)].second - w[i].second * w[(i + 1) % size(w)].first;
  return A / 2;
}
int main() {
  for (int t = 0; t < 30000; t++) {
    i64 C = t % 2 ? 4 : 1000, B = 10 * C; vec<Line> ls{{Pt(-B, -B), Pt(B, -B)}, {Pt(B, -B), Pt(B, B)}, {Pt(B, B), Pt(-B, B)}, {Pt(-B, B), Pt(-B, -B)}};
    for (int i = rnd(1, 8); i--; ) { Line l{rp(C), rp(C)}; if (!same(l.a, l.b)) ls.push_back(l); }
    if (ssize(ls) == 4) continue;
    if (t % 3 == 0) ls.push_back(ls[rnd(4, ssize(ls) - 1)]); // duplicate
    if (t % 5 == 0) { Line l = ls[rnd(4, ssize(ls) - 1)]; ls.push_back({l.b, l.a}); } // opposite
    shuffle(ALL(ls), rng);
    LD want = clip_area(ls, B); auto h = halfplane_intersection(ls);
    if (want > 1e-9) {
      CHECK(ssize(h) > 2, << "t=" << t);
      if (ssize(h) <= 2) continue;
      vector<pair<LD, LD>> poly; int m = size(h);
      for (int i = 0; i < m; i++) { // vertex = h[i] x h[i+1]
        Line a = h[i], b = h[(i + 1) % m];
        LD d = (LD)(a.b.x - a.a.x) * (b.b.y - b.a.y) - (LD)(a.b.y - a.a.y) * (b.b.x - b.a.x);
        LD u = ((LD)(b.a.x - a.a.x) * (b.b.y - b.a.y) - (LD)(b.a.y - a.a.y) * (b.b.x - b.a.x)) / d;
        poly.push_back({a.a.x + u * (a.b.x - a.a.x), a.a.y + u * (a.b.y - a.a.y)});
      }
      LD A = 0; for (int i = 0; i < m; i++) A += poly[i].first * poly[(i + 1) % m].second - poly[i].second * poly[(i + 1) % m].first;
      CHECK(fabsl(A / 2 - want) <= 1e-9 * B * B, << "t=" << t << ' ' << double(A / 2) << ' ' << double(want));
    } else CHECK(ssize(h) <= 2, << "t=" << t << " empty but size " << size(h));
  }
  return report();
}
