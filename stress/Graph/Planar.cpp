#include "../common.h"
#include "../../codebook/Graph/Planar.cpp"
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/boyer_myrvold_planar_test.hpp>
int main() {
  for (int t = -32768; t < 12000; t++) {
    int n = t < 0 ? 6 : rnd(1, 50), bit = 0;
    vec<vec<int>> g(n);
    boost::adjacency_list<boost::vecS,boost::vecS,boost::undirectedS> h(n);
    auto edge = [&](int u, int v) {
      g[u].push_back(v), g[v].push_back(u);
      boost::add_edge(u, v, h);
    };
    int p = rnd(1, 7);
    for (int i = 0; i < n; i++) for (int j = 0; j < i; j++)
      if (t < 0 ? (~t >> bit++ & 1) : rnd(1, n) <= p) {
        edge(i, j);
        if (t >= 0 && !rnd(0, 20)) edge(i,j);
      }
    for (auto &a : g) shuffle(ALL(a), rng);
    CHECK(planar(g) == boost::boyer_myrvold_planarity_test(h), << t);
  }
  return report();
}
