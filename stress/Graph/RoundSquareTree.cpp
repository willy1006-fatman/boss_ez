#include "../common.h"
#include "../../codebook/Graph/RoundSquareTree.cpp"
int main() {
  for (int t = 0; t < 2000; t++) {
    int n = rnd(1, 8); BCC b; b.init(n);
    vec<pii> es;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(0, 2) == 0) es.emplace_back(i, j), b.add_edge(i, j);
    b.build();
    auto conn = [&](int w, int x, int y) { // x~y in G - w
      vec<int> c(n); iota(ALL(c), 0);
      for (int it = 0; it < n; it++) for (auto [u, v] : es)
        if (u != w && v != w) c[u] = c[v] = min(c[u], c[v]);
      return c[x] == c[y];
    };
    for (int x = 0; x < n; x++) { // cut vertex: some pair split
      bool cut = false;
      for (auto [u, v] : es) for (auto [p, q] : es) {
        int a = u == x ? v : u, c = p == x ? q : p;
        if ((u == x || v == x) && (p == x || q == x) &&
            !conn(x, a, c)) cut = true;
      }
      CHECK(b.is_cut(x) == cut || size(b.tr[x]) == 0,
          << "t=" << t << " x=" << x);
    }
    // two edges share a block iff no vertex separates them
    for (auto [u, v] : es) for (auto [p, q] : es) {
      bool same = true;
      for (int w = 0; w < n; w++) {
        int a = u != w ? u : v, c = p != w ? p : q;
        if (!conn(w, a, c)) same = false;
      }
      CHECK((b.bcc_id(u, v) == b.bcc_id(p, q)) == same,
          << "t=" << t);
    }
    for (auto [u, v] : es) { // the block contains u and v
      auto bl = b.bcc(b.bcc_id(u, v));
      CHECK(ranges::count(bl, u) && ranges::count(bl, v));
    }
  }
  return report();
}
