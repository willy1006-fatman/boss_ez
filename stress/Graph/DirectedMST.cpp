#include "../common.h"
#include "../../codebook/Graph/DirectedMST.cpp"
int main() {
  for (int t = 0; t < 4000; t++) {
    int n = rnd(1, 6), root = rnd(0, n - 1);
    vec<tuple<int, int, i64>> e;
    for (int i = 0, m = rnd(0, 14); i < m; i++) {
      int u = rnd(0, n - 1), v = rnd(0, n - 1);
      if (u != v) e.emplace_back(u, v, rnd(-10, 10));
    }
    // brute: choose an in-edge for every non-root vertex
    vec<vec<int>> in(n);
    for (int i = 0; i < ssize(e); i++) in[get<1>(e[i])].push_back(i);
    i64 best = LLONG_MAX; vec<int> ch(n, -1);
    auto ok = [&] { // every vertex reaches root via parents
      for (int v = 0; v < n; v++) {
        int x = v;
        for (int s = 0; s < n && x != root; s++) x = get<0>(e[ch[x]]);
        if (x != root) return false;
      }
      return true;
    };
    auto go = [&](auto&& self, int v) -> void {
      if (v == n) {
        if (!ok()) return;
        i64 s = 0;
        for (int x = 0; x < n; x++) if (x != root) s += get<2>(e[ch[x]]);
        best = min(best, s); return;
      }
      if (v == root) return self(self, v + 1);
      for (int i : in[v]) ch[v] = i, self(self, v + 1);
    };
    go(go, 0);
    auto r = dmst(e, n, root);
    if (best == LLONG_MAX) { CHECK((r.empty() && n > 1) || n == 1); continue; }
    CHECK(ssize(r) == n - 1, << "t=" << t);
    if (ssize(r) != n - 1) continue;
    i64 s = 0; fill(ALL(ch), -1);
    for (int i : r) {
      s += get<2>(e[i]);
      CHECK(ch[get<1>(e[i])] == -1); ch[get<1>(e[i])] = i;
    }
    CHECK(ch[root] == -1);
    CHECK(s == best, << "t=" << t << " got " << s << " want " << best);
    CHECK(ok());
  }
  return report();
}
