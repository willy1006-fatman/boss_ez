#include "../common.h"
#include "../../codebook/Graph/BipartiteEdgeColoring.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int L = rnd(1, 7), R = rnd(1, 7);
    vec<pair<int, int>> E; // multi-edges allowed
    for (int i = 0, m = rnd(0, 30); i < m; i++)
      E.emplace_back(rnd(0, L - 1), rnd(0, R - 1));
    vec<int> deg(L + R);
    for (auto [a, b] : E) deg[a]++, deg[L + b]++;
    int D = ranges::max(deg);
    auto c = BipartiteEdgeColoring(L, R, E);
    CHECK(ssize(c) == ssize(E));
    set<pii> used;
    for (int i = 0; i < ssize(E); i++) {
      CHECK(0 <= c[i] && c[i] < D, << "t=" << t);
      CHECK(used.insert({E[i].first, c[i]}).second, << "t=" << t);
      CHECK(used.insert({L + E[i].second, c[i]}).second, << "t=" << t);
    }
  }
  return report();
}
