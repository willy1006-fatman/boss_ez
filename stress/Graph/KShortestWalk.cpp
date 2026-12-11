#include "../common.h"
#include "../../codebook/DataStructure/LeftistTree.cpp"
#include "../../codebook/Graph/KShortestWalk.cpp"
int main() {
  for (int it = 0; it < 4000; it++) {
    int n = rnd(1, 6), m = rnd(0, 11), k = rnd(1, 30);
    int s = rnd(0, n - 1), t = rnd(0, n - 1);
    vec<tuple<int, int, i64>> e(m);
    for (auto& [u, v, w] : e)
      u = rnd(0, n - 1), v = rnd(0, n - 1), w = rnd(it % 5 ? 1 : 0, it % 3 ? 10 : 3);
    auto got = k_shortest(n, e, s, t, k);
    // brute: best-first over walks; give up if it blows up
    vec<i64> want; vec<vec<int>> g(n);
    for (int i = 0; i < m; i++) g[get<0>(e[i])].push_back(i);
    priority_queue<pair<i64, int>, vec<pair<i64, int>>, greater<>> pq;
    pq.emplace(0, s); int pops = 0;
    while (size(pq) && ssize(want) < k && ++pops < 20000) {
      auto [c, v] = pq.top(); pq.pop();
      if (v == t) want.push_back(c);
      for (int i : g[v]) pq.emplace(c + get<2>(e[i]), get<1>(e[i]));
    }
    if (pops >= 20000) continue;
    want.resize(k, -1);
    CHECK(got == want, << "it=" << it);
  }
  return report();
}
