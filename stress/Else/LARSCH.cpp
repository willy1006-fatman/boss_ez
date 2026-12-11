#include "../common.h"
#include "../../codebook/Else/LARSCH.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int n = rnd(0, t < 2500 ? 8 : 150), V = rnd(0, 3);
    // Monge w(k, i), k < i: convex g(i - k) + density prefix + row/col terms
    vec<i64> g(n + 2); i64 d = rnd(-20, 0), s = 0;
    for (auto& x : g) x = (s += (d += rnd(0, V + 1)));
    vec S(n + 2, vec<i64>(n + 2));
    for (int i = 1; i <= n + 1; i++) for (int j = 1; j <= n + 1; j++)
      S[i][j] = S[i - 1][j] + S[i][j - 1] - S[i - 1][j - 1] + (rnd(0, 3) == 0 ? rnd(0, V) : 0);
    vec<i64> A(n + 1), B(n + 1); for (auto& x : A) x = rnd(-5, 5); for (auto& x : B) x = rnd(-5, 5);
    auto w = [&](int k, int i) { CHECK(0 <= k && k < i && i <= n); return g[i - k] - S[k + 1][i + 1] + A[k] + B[i]; };
    i64 d0 = rnd(-10, 10); bool mx = t % 2;
    auto W = [&](int k, int i) { return mx ? -w(k, i) : w(k, i); };
    auto [v, a] = mx ? larsch(n, W, -d0, greater<>()) : larsch(n, W, d0);
    vec<i64> dp(n + 1, infty<i64>); dp[0] = d0;
    for (int i = 1; i <= n; i++) for (int k = 0; k < i; k++) dp[i] = min(dp[i], dp[k] + w(k, i));
    for (int i = 0; i <= n; i++) {
      CHECK((mx ? -v[i] : v[i]) == dp[i], << "t=" << t << " i=" << i);
      if (i) CHECK(0 <= a[i] && a[i] < i && dp[a[i]] + w(a[i], i) == dp[i]);
    }
    CHECK(a[0] == 0);
  }
  return report();
}
