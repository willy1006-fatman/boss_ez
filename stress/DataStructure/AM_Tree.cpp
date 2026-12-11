#include "../common.h"
#include "../../codebook/DataStructure/AM_Tree.cpp"
// brute: minimax (bottleneck) value via Kruskal over all edges so far
struct DSU { vec<int> f; DSU(int n) : f(n) { iota(ALL(f), 0); }
  int g(int x) { return f[x] == x ? x : f[x] = g(f[x]); } };
optional<int> bott(int n, vec<array<int, 3>> e, int u, int v) {
  sort(ALL(e), [](auto& a, auto& b) { return a[2] < b[2]; });
  DSU d(n); if (u == v) return nullopt;
  for (auto [a, b, w] : e) { d.f[d.g(a)] = d.g(b); if (d.g(u) == d.g(v)) return w; }
  return nullopt;
}
int main() {
  for (int t = 0; t < 1000; t++) {
    int n = rnd(1, t < 500 ? 8 : 40), W = rnd(1, 50);
    AMTree<int> am(n); vec<array<int, 3>> e; DSU d(n); int comps = n;
    for (int it = 0, m = rnd(0, 4 * n); it < m; it++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(0, W);
      if (rnd(0, 1)) {
        auto b = bott(n, e, u, v); auto r = am.path_max(u, v);
        if (u == v) CHECK(!r);
        else CHECK(r == b, << "t=" << t);
      }
      auto b = bott(n, e, u, v); auto r = am.add_edge(u, v, w);
      if (u == v) CHECK(r == w);
      else if (d.g(u) != d.g(v)) CHECK(!r, << "t=" << t), d.f[d.g(u)] = d.g(v), comps--;
      else CHECK(r && *r == max(w, *b), << "t=" << t);
      e.push_back({u, v, w});
      CHECK(am.c == comps);
    }
  }
  // greater<>: path_min / maximum spanning forest
  for (int t = 0; t < 300; t++) {
    int n = rnd(2, 10); AMTree<int, greater<int>> am(n); vec<array<int, 3>> e;
    for (int it = 0; it < 30; it++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(0, 20);
      am.add_edge(u, v, w), e.push_back({u, v, -w});
      int a = rnd(0, n - 1), b = rnd(0, n - 1); auto r = am.path_max(a, b), q = bott(n, e, a, b);
      CHECK(bool(r) == bool(q) && (!r || *r == -*q));
    }
  }
  // calibrate keeps the forest shallow even when a path is added in order
  for (int shape = 0; shape < 2; shape++) {
    int n = 1 << 14; AMTree<int> am(n);
    for (int i = 0; i < 2 * n; i++) {
      int u = shape ? rnd(0, n - 1) : i % (n - 1), v = shape ? rnd(0, n - 1) : u + 1;
      am.add_edge(u, v, rnd(0, 1e9)), am.path_max(rnd(0, n - 1), rnd(0, n - 1));
    }
    int mx = 0; for (int v = 0; v < n; v++) { int d = 0; for (int x = v; x != -1; x = am.p[x]) d++; mx = max(mx, d); }
    CHECK(mx <= 4 * 14 + 4, << "depth=" << mx);
  }
  return report();
}
