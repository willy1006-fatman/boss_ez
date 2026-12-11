#include "../common.h"
#include "../../codebook/FlowMatching/Dinic.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(2, 8), s = rnd(0, n - 1), e = rnd(0, n - 2);
    if (e >= s) e++;
    vec<tuple<int, int, i64>> es;
    for (int i = 0, m = rnd(0, 20); i < m; i++)
      es.emplace_back(rnd(0, n - 1), rnd(0, n - 1), rnd(0, 10));
    Dinic<i64> d; d.init(n);
    for (auto [u, v, c] : es) d.add_edge(u, v, c);
    i64 cut = LLONG_MAX; // brute: min s-t cut over subsets
    for (int m = 0; m < 1 << n; m++) if ((m >> s & 1) && !(m >> e & 1)) {
      i64 c = 0;
      for (auto [u, v, w] : es) if ((m >> u & 1) && !(m >> v & 1)) c += w;
      cut = min(cut, c);
    }
    CHECK(d.max_flow(s, e) == cut, << "t=" << t);
  }
  return report();
}
