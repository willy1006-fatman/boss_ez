#include "../common.h"
#include "../../codebook/Graph/Vizing.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(1, 12), p = rnd(0, 100);
    vec<pii> E;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
      if (rnd(1, 100) <= p) rnd(0, 1) ? E.emplace_back(i, j) : E.emplace_back(j, i);
    ranges::shuffle(E, rng);
    vec<int> deg(n);
    for (auto [u, v] : E) deg[u]++, deg[v]++;
    int D = n ? ranges::max(deg) : 0;
    auto c = Vizing(n, E);
    CHECK(ssize(c) == ssize(E));
    set<pii> used;
    for (int i = 0; i < ssize(E); i++) {
      CHECK(0 <= c[i] && c[i] <= D, << "t=" << t);
      CHECK(used.insert({E[i].first, c[i]}).second, << "t=" << t);
      CHECK(used.insert({E[i].second, c[i]}).second, << "t=" << t);
    }
  }
  return report();
}
