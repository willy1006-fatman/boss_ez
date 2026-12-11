#include "../common.h"
#include "../../codebook/Else/Smawk.cpp"
// random Monge matrix: convex g(j - i) + density prefix + row/col terms; small values -> ties
vec<vec<i64>> monge(int n, int m) {
  int V = rnd(0, 3);
  vec<i64> g(n + m + 1); i64 d = rnd(-20, 0);
  for (auto& x : g) x = (d += rnd(0, V + 1)); // nondecreasing diffs -> convex
  for (int i = 1; i < ssize(g); i++) g[i] += g[i - 1];
  vec S(n + 1, vec<i64>(m + 1));
  for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++)
    S[i][j] = S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1] + (rnd(0, 3) == 0 ? rnd(0, V) : 0);
  vec f(n, vec<i64>(m)); vec<i64> A(n), B(m);
  for (auto& x : A) x = rnd(-5, 5); for (auto& x : B) x = rnd(-5, 5);
  for (int i = 0; i < n; i++) for (int j = 0; j < m; j++)
    f[i][j] = (V ? g[j - i + n] : 0) - S[i + 1][j + 1] + A[i] + B[j];
  return f;
}
int main() {
  for (int t = 0; t < 20000; t++) {
    int n = rnd(1, t < 10000 ? 8 : 60), m = rnd(1, t < 10000 ? 8 : 60);
    auto f = monge(n, m); bool mx = t % 2; // mx: argmax of -f with greater<>
    vec<int> want(n);
    for (int i = 0; i < n; i++) want[i] = ranges::min_element(f[i]) - begin(f[i]);
    int calls = 0;
    auto F = [&](int i, int j) { calls++; CHECK(0 <= i && i < n && 0 <= j && j < m); return mx ? -f[i][j] : f[i][j]; };
    auto a = mx ? monotone_minima(n, m, F, greater<>()) : monotone_minima(n, m, F);
    CHECK(a == want, << "t=" << t << " mm");
    calls = 0;
    auto b = mx ? smawk(n, m, F, greater<>()) : smawk(n, m, F);
    CHECK(b == want, << "t=" << t << " smawk");
    CHECK(calls <= 6 * (n + m), << "calls=" << calls); // O(n + m)
  }
  return report();
}
