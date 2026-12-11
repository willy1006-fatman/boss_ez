#include "../common.h"
#include "../../codebook/DataStructure/StaticTopTree.cpp"
// rerooting DP: f(v) = g_v[(sum of f(children) + b_v) mod K], g_v random maps Z_K -> Z_K,
// b_v = C[v] if v keeps its init-root parent, else D[v] (rev = 1); C[root] = D[root]
// Path = function of the hole value (non-linear, non-commutative), Point = int
constexpr int K = 7;
using Fn = array<int, K>;
int main() {
  for (int t = 0; t < 600; t++) {
    int n = rnd(1, t < 300 ? 10 : 300), shape = rnd(0, 3);
    vec<vec<int>> adj(n);
    for (int i = 1; i < n; i++) {
      int p = shape == 0 ? i - 1 : shape == 1 ? 0 : shape == 2 ? rnd(max(0, i - 3), i - 1) : rnd(0, i - 1);
      adj[i].push_back(p), adj[p].push_back(i);
    }
    vec<int> perm(n); iota(ALL(perm), 0); shuffle(ALL(perm), rng); // relabel
    vec<vec<int>> g(n); for (int i = 0; i < n; i++) for (int j : adj[i]) g[perm[i]].push_back(perm[j]);
    for (auto& l : g) shuffle(ALL(l), rng);
    vec<Fn> G(n); for (auto& f : G) for (int& y : f) y = rnd(0, K - 1);
    vec<int> C(n), D(n); for (int i = 0; i < n; i++) C[i] = rnd(0, K - 1), D[i] = rnd(0, K - 1);
    int root = rnd(0, n - 1); D[root] = C[root]; // root has no parent: rev is meaningless
    auto av = [&](int p, int v, int rev) {
      Fn f; for (int x = 0; x < K; x++) f[x] = G[v][(p + x + (rev ? D : C)[v]) % K]; return f; };
    auto cp = [](const Fn& up, const Fn& dn) { Fn f; for (int x = 0; x < K; x++) f[x] = up[dn[x]]; return f; };
    auto ae = [](const Fn& f) { return f[0]; };
    auto rk = [](int a, int b) { return (a + b) % K; };
    STT stt(av, cp, ae, rk, 0);
    stt.init(g, root);
    vec<int> par(n, -1); // parent w.r.t. the init root
    auto pd = [&](auto& f, int u, int p) -> void { par[u] = p; for (int v : g[u]) if (v != p) f(f, v, u); };
    pd(pd, root, -1);
    auto brute = [&](int r) {
      auto dfs = [&](auto& f, int u, int p) -> int {
        int s = p == par[u] ? C[u] : D[u]; for (int v : g[u]) if (v != p) s += f(f, v, u);
        return G[u][s % K]; };
      return dfs(dfs, r, -1);
    };
    for (int it = 0; it < 30; it++) {
      CHECK(stt.all() == brute(root), << "t=" << t);
      for (int q = 0; q < 5; q++) { int r = rnd(0, n - 1); CHECK(stt.query(r) == brute(r), << "t=" << t << " r=" << r); }
      int v = rnd(0, n - 1); for (int& y : G[v]) y = rnd(0, K - 1); stt.update(v);
    }
    for (int r = 0; r < n; r++) CHECK(stt.query(r) == brute(r), << "t=" << t);
  }
  // top tree depth must be O(log n) (balanced splits, heavy child by size)
  for (int shape = 0; shape < 4; shape++) {
    int n = 4096; vec<vec<int>> g(n);
    for (int i = 1; i < n; i++) {
      int p = shape == 0 ? i - 1 : shape == 1 ? 0 : shape == 2 ? rnd(max(0, i - 3), i - 1) : rnd(0, i - 1);
      g[i].push_back(p), g[p].push_back(i);
    }
    auto f = [](int a, auto...) { return a; }; auto add = [](int a, int b) { return a + b; };
    STT s([](int p, int, int) { return p; }, add, f, add, 0); s.init(g, 0);
    int mx = 0;
    for (int v = 0; v < n; v++) { int d = 0; for (int k = s.id[v]; k >= 0; k = s.pa[k]) d++; mx = max(mx, d); }
    CHECK(mx <= 3 * 12 + 5, << "shape=" << shape << " depth=" << mx);
  }
  return report();
}
