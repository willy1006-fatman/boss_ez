#include "geo.h"
#include "gh.h"
#include "../../codebook/Geometry/PointInside.cpp"
#include "../../codebook/Geometry/DelaunayTriangulation.cpp"
// own exact incircle (CCW a, b, c): > 0 inside
int incirc(Pt a, Pt b, Pt c, Pt d) {
  I ax = a.x - d.x, ay = a.y - d.y, bx = b.x - d.x, by = b.y - d.y, cx = c.x - d.x, cy = c.y - d.y;
  return sgn((ax * ax + ay * ay) * (bx * cy - by * cx) - (bx * bx + by * by) * (ax * cy - ay * cx) + (cx * cx + cy * cy) * (ax * by - ay * bx));
}
bool proper_cross(Pt a, Pt b, Pt c, Pt d) {
  return orie(a, b, c) * orie(a, b, d) < 0 && orie(c, d, a) * orie(c, d, b) < 0; }
int main() {
  for (int t = 0; t < 4000; t++) {
    int mode = t % 4; i64 C = mode == 0 ? 1e6 : mode == 1 ? 4 : mode == 2 ? 1e6 : 3;
    int n = rnd(1, mode == 1 || mode == 3 ? 20 : 30); vec<Pt> p;
    while (ssize(p) < n) {
      Pt q = mode == 2 ? Pt(rnd(-C, C), 0) * 1 + Pt(0, 0) : rp(C);
      if (mode == 2) q = Pt(q.x, q.x * 3 - 7); // all collinear
      if (ranges::none_of(p, [&](Pt r) { return same(q, r); })) p.push_back(q);
      if (mode == 3 && ssize(p) >= 2 * C * 2 * C) break;
    }
    n = size(p); auto e = delaunay(p);
    set<pii> E; vec<set<int>> adj(n);
    for (auto [u, v] : e) {
      CHECK(0 <= u && u < n && 0 <= v && v < n && u != v, << "t=" << t);
      CHECK(E.insert(minmax(u, v)).second, << "dup edge t=" << t);
      adj[u].insert(v), adj[v].insert(u);
    }
    // planar straight-line: no proper crossings, no edge through another point
    for (auto [a, b] : E) {
      for (int k = 0; k < n; k++) if (k != a && k != b) CHECK(!onseg(p[a], p[b], p[k]), << "t=" << t);
      for (auto [c, d] : E) if (pii(a, b) < pii(c, d)) CHECK(!proper_cross(p[a], p[b], p[c], p[d]), << "t=" << t);
    }
    // maximal: 3n - 3 - h edges (h = points on the hull boundary), or a path if collinear
    auto h = brute_hull(p); int hb = 0;
    for (int k = 0; k < n; k++) for (int i = 0; i < ssize(h); i++)
      if (onseg(h[i], h[(i + 1) % size(h)], p[k])) { hb++; break; }
    if (size(h) <= 2) CHECK(ssize(E) == n - 1, << "t=" << t);
    else CHECK(ssize(E) == 3 * n - 3 - hb, << "t=" << t << " E=" << size(E) << " want " << 3 * n - 3 - hb);
    // Delaunay: every empty triangle face has an empty circumcircle
    for (int a = 0; a < n; a++) for (int b : adj[a]) if (b > a) for (int c : adj[b]) if (c > b && adj[a].count(c)) {
      Pt A = p[a], B = p[b], Cc = p[c]; if (orie(A, B, Cc) < 0) swap(B, Cc);
      bool face = true;
      for (int k = 0; k < n; k++) if (k != a && k != b && k != c && orie(A, B, p[k]) >= 0 && orie(B, Cc, p[k]) >= 0 && orie(Cc, A, p[k]) >= 0) face = false;
      if (!face) continue;
      for (int k = 0; k < n; k++) CHECK(incirc(A, B, Cc, p[k]) <= 0, << "t=" << t);
    }
  }
  return report();
}
