#include "../common.h"
vec<int> in, dep, par;
int lca(int a, int b) {
  while (a != b) dep[a] < dep[b] ? b = par[b] : a = par[a];
  return a;
}
#include "../../codebook/Graph/VirtualTree.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(1, 15);
    vec<vec<int>> g(n); par.assign(n, -1), dep.assign(n, 0), in.assign(n, 0);
    for (int i = 1; i < n; i++) {
      int p = rnd(0, i - 1); g[p].push_back(i);
    }
    int tk = 0;
    auto dfs = [&](auto&& self, int u) -> void {
      in[u] = tk++;
      for (int v : g[u]) par[v] = u, dep[v] = dep[u] + 1, self(self, v);
    };
    dfs(dfs, 0);
    vec<int> v;
    for (int i = 0; i < n; i++) if (rnd(0, 2) == 0) v.push_back(i);
    if (v.empty()) v.push_back(rnd(0, n - 1));
    set<int> S(ALL(v)); // brute: close under pairwise lca
    for (bool ch = true; ch; ) {
      ch = false;
      for (int a : vec<int>(ALL(S))) for (int b : vec<int>(ALL(S)))
        ch |= S.insert(lca(a, b)).second;
    }
    auto ed = virtual_tree(v);
    CHECK(set<int>(ALL(v)) == S && ssize(v) == ssize(S), << "t=" << t);
    for (int i = 1; i < ssize(v); i++) CHECK(in[v[i - 1]] < in[v[i]]);
    CHECK(ssize(ed) == ssize(S) - 1);
    for (auto [p, c] : ed) { // p = nearest proper ancestor in S
      int x = par[c];
      while (!S.count(x)) x = par[x];
      CHECK(p == x, << "t=" << t);
    }
  }
  return report();
}
