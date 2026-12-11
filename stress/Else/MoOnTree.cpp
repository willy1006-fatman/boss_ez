#include "../common.h"
#include "../../codebook/Else/MoOnTree.cpp"
// mirror upd() in a deque (front = u side, back = v side); at ans(i) it must be the path u -> v
int main() {
  for (int t = 0; t < 1500; t++) {
    int n = rnd(1, t < 750 ? 10 : 300), q = rnd(1, t < 750 ? 20 : 500);
    vec<vec<int>> g(n);
    for (int i = 1; i < n; i++) { int p = t % 3 ? rnd(0, i - 1) : i - 1; g[i].push_back(p), g[p].push_back(i); }
    vec<pii> qs(q); for (auto& [u, v] : qs) u = rnd(0, n - 1), v = rnd(0, n - 1);
    deque<int> dq; vec<int> seen(q); i64 moves = 0;
    auto adj = [&](int a, int b) { return ranges::count(g[a], b) > 0; };
    auto upd = [&](int x, int y, bool b, int e) {
      moves++;
      if (b) {
        if (dq.empty()) CHECK(y == -1);
        else CHECK(y == (e ? dq.back() : dq.front()) && adj(x, y), << "t=" << t);
        e ? dq.push_back(x) : dq.push_front(x);
      } else {
        CHECK(size(dq) >= 2 && x == (e ? dq.back() : dq.front()), << "t=" << t);
        e ? dq.pop_back() : dq.pop_front();
        CHECK(y == (e ? dq.back() : dq.front()) && adj(x, y));
      }
    };
    auto ans = [&](int i) {
      seen[i]++; auto [u, v] = qs[i];
      vec<int> par(n, -1), path; par[u] = u; queue<int> bq; bq.push(u);
      while (size(bq)) { int a = bq.front(); bq.pop(); for (int b : g[a]) if (par[b] < 0) par[b] = a, bq.push(b); }
      for (int x = v; x != u; x = par[x]) path.push_back(x);
      path.push_back(u); ranges::reverse(path);
      CHECK(ranges::equal(dq, path), << "t=" << t << " i=" << i);
    };
    mo_on_tree(g, qs, upd, ans);
    CHECK(ranges::count(seen, 1) == q);
    CHECK(moves <= 20 * n * sqrt(q) + 4 * n + 2 * q, << "moves=" << moves);
  }
  { // O(n sqrt q) moves: on a path the original makes ~2.65 n sqrt q, a wrong block size >= 14
    int n = 5000, q = 5000; vec<vec<int>> g(n);
    for (int i = 1; i < n; i++) g[i].push_back(i - 1), g[i - 1].push_back(i);
    vec<pii> qs(q); for (auto& [u, v] : qs) u = rnd(0, n - 1), v = rnd(0, n - 1);
    i64 mv = 0; mo_on_tree(g, qs, [&](int, int, int, int) { mv++; }, [](int) {});
    CHECK(mv <= 5 * n * sqrt(q), << "moves=" << mv);
  }
  return report();
}
