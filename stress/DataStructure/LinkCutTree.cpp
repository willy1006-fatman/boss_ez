#include "../common.h"
#include "../../codebook/DataStructure/LinkCutTree.cpp"
constexpr i64 MOD = 1'000'000'007;
struct Aff { // x -> a x + b; op(l, r): l then r (non-commutative)
  using value_type = pair<i64, i64>;
  static value_type unit() { return {1, 0}; }
  static value_type op(value_type l, value_type r) {
    return {l.first * r.first % MOD, (l.second * r.first + r.second) % MOD}; }
  static i64 weight(value_type x) { return x.second; }
};
int main() {
  for (int t = 0; t < 2000; t++) {
    int n = rnd(1, t < 1000 ? 6 : 30);
    LCT<Aff> lc(n); vec<set<int>> g(n); vec<Aff::value_type> x(n, Aff::unit());
    auto bfs = [&](int r) { // parent array rooted at r, -2 = unreachable
      vec<int> p(n, -2); p[r] = -1; queue<int> q; q.push(r);
      while (size(q)) { int u = q.front(); q.pop();
        for (int v : g[u]) if (p[v] == -2) p[v] = u, q.push(v); }
      return p;
    };
    for (int it = 0; it < 300; it++) {
      int op = rnd(0, 7), u = rnd(0, n - 1), v = rnd(0, n - 1);
      auto p = bfs(u); bool con = p[v] != -2;
      if (op <= 1) {
        CHECK(lc.link(u, v) == !con, << "t=" << t);
        if (!con) g[u].insert(v), g[v].insert(u);
      } else if (op == 2) {
        bool e = g[u].count(v); CHECK(lc.cut(u, v) == e, << "t=" << t);
        if (e) g[u].erase(v), g[v].erase(u);
      } else if (op == 3) {
        x[u] = {rnd(0, MOD - 1), rnd(0, 1000)}; lc.set_vertex(u, x[u]);
      } else if (op == 4 && con) { // fold along u -> v
        vec<int> path; for (int w = v; w != -1; w = p[w]) path.push_back(w);
        auto r = Aff::unit(); for (int w : views::reverse(path)) r = Aff::op(r, x[w]);
        CHECK(lc.path_fold(u, v) == r, << "t=" << t);
      } else if (op == 5 && con) { // subtree of v rooted at u
        i64 s = 0; auto dfs = [&](auto& f, int a, int par) -> void {
          s += Aff::weight(x[a]); for (int b : g[a]) if (b != par) f(f, b, a); };
        dfs(dfs, v, p[v]); CHECK(lc.subtree_sum(u, v) == s, << "t=" << t);
      } else if (op == 6) {
        CHECK(lc.connected(u, v) == con);
        // without make_root: find_root agrees on the whole component and stays there
        int r = lc.find_root(u); CHECK(p[r] != -2);
        for (int w = 0; w < n; w++) if (p[w] != -2) CHECK(lc.find_root(w) == r, << "t=" << t);
      } else { // lca / find_root after an explicit make_root
        int r = rnd(0, n - 1); auto q = bfs(r); lc.make_root(r);
        for (int k = rnd(0, 6); k--; ) { // ops that keep the root, then find_root
          int a = rnd(0, n - 1), b = rnd(0, n - 1), o = rnd(0, 2);
          if (o == 0) x[a] = {rnd(0, MOD - 1), rnd(0, 1000)}, lc.set_vertex(a, x[a]);
          else if (o == 1 && q[a] != -2 && q[b] != -2) lc.lca(a, b);
          else if (q[a] != -2) CHECK(lc.find_root(a) == r, << "t=" << t);
        }
        if (q[u] != -2) CHECK(lc.find_root(u) == r);
        if (q[u] != -2 && q[v] != -2) {
          set<int> anc; for (int w = u; w != -1; w = q[w]) anc.insert(w);
          int w = v; while (!anc.count(w)) w = q[w];
          CHECK(lc.lca(u, v) == w, << "t=" << t);
        }
      }
    }
  }
  return report();
}
