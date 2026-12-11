#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
#include "../build/Poly_full.cpp"
#include "../../codebook/Polynomial/MulAnyMod.cpp"
// conv: naive below a random threshold (exercise both paths), else MulAnyMod
int TH;
vec<i64> conv(const vec<i64> &a, const vec<i64> &b) {
  if (a.empty() || b.empty()) return {};
  if (int(min(size(a), size(b))) <= TH) { vec<i64> r(size(a) + size(b) - 1);
    for (int i = 0; i < ssize(a); i++) for (int j = 0; j < ssize(b); j++) r[i + j] += a[i] * b[j]; return r; }
  auto r = MulAnyMod(vec<int>(ALL(a)), vec<int>(ALL(b))); return vec<i64>(ALL(r)); }
#include "../../codebook/Graph/TreeDistFreq.cpp"
// vs BFS from every vertex; shapes: path, star, caterpillar-ish, random, broom (long path + many leaves near the top)
int main() {
  for (int t = 0; t < 1500; t++) {
    int n = rnd(1, t < 1000 ? 40 : 300), sh = rnd(0, 4); TH = rnd(0, 1) ? 0 : 32;
    vec<pii> e;
    for (int i = 1; i < n; i++) {
      int p = sh == 0 ? i - 1 : sh == 1 ? 0 : sh == 2 ? rnd(max(0, i - 3), i - 1) : sh == 3 ? rnd(0, i - 1) : (i < n / 2 ? i - 1 : rnd(0, min(3, i - 1)));
      e.push_back({p, i});
    }
    vec<int> perm(n); iota(ALL(perm), 0); shuffle(ALL(perm), rng);
    vec<vec<int>> g(n); for (auto [a, b] : e) g[perm[a]].push_back(perm[b]), g[perm[b]].push_back(perm[a]);
    for (auto &l : g) shuffle(ALL(l), rng);
    vec<i64> c(n + 1);
    for (int s = 0; s < n; s++) { vec<int> d(n, -1); d[s] = 0; queue<int> q; q.push(s);
      while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (d[v] < 0) d[v] = d[u] + 1, q.push(v); }
      for (int v = s + 1; v < n; v++) c[d[v]]++; }
    auto r = tree_dist_freq(g);
    CHECK(ssize(r) == n + 1, << "t=" << t);
    for (int k = 1; k < n; k++) CHECK(r[k] == c[k], << "t=" << t << " n=" << n << " k=" << k);
  }
  return report();
}
