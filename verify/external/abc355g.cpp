// submit: https://atcoder.jp/contests/abc355/tasks/abc355_g
// nodes 0, 1..N, N + 1; dp over chosen positions with w(k, i) = cost of the y in (k, i) (Monge), + lambda per pick;
// Aliens: (cost, count) compared lexicographically, smallest lambda with count <= K
#include "../../codebook/Basic/DefaultCode.cpp"
#include "../../codebook/Else/LARSCH.cpp"
struct V { i64 c; int k; V operator+(V o) const { return {c + o.c, k + o.k}; } auto operator<=>(const V &) const = default; };
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, K; cin >> n >> K; vec<i64> s0(n + 2), s1(n + 2);
  for (int i = 1; i <= n; i++) { i64 p; cin >> p; s0[i] = s0[i - 1] + p, s1[i] = s1[i - 1] + p * i; }
  s0[n + 1] = s0[n], s1[n + 1] = s1[n];
  auto S0 = [&](int l, int r) { return l > r ? 0 : s0[r] - s0[l - 1]; }; // y in [l, r]
  auto S1 = [&](int l, int r) { return l > r ? 0 : s1[r] - s1[l - 1]; };
  auto run = [&](i64 lam) {
    auto w = [&](int k, int i) -> V {
      if (k == 0 && i == n + 1) return {(i64)4e18 / 4, 0};
      i64 c; if (k == 0) c = i * S0(1, i - 1) - S1(1, i - 1);
      else if (i == n + 1) c = S1(k + 1, n) - k * S0(k + 1, n);
      else { int m = (k + i) / 2; c = S1(k + 1, m) - k * S0(k + 1, m) + i * S0(m + 1, i - 1) - S1(m + 1, i - 1); }
      return i <= n ? V{c + lam, 1} : V{c, 0}; };
    return larsch(n + 1, w, V{0, 0}).first[n + 1]; };
  i64 lo = 0, hi = 1e10;
  while (lo < hi) { i64 m = (lo + hi) / 2; run(m).k <= K ? hi = m : lo = m + 1; }
  cout << run(lo).c - lo * K << '\n'; }
