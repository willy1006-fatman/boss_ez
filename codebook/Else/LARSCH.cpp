// dp[i] = min_{k < i} dp[k] + w(k, i), dp[0] = d0, w
// Monge; O(n log n) calls; returns {dp, argmin k}
template <class W, class C = less<>>
auto larsch(int n, W w, decltype(w(0, 0)) d0,
    C cmp = {}) {
  vec<int> a(n + 1, -1);
  vec v(n + 1, d0);
  auto chk = [&](int i, int k) {
    auto x = v[k] + w(k, i);
    if (a[i] < 0 || cmp(x, v[i])) a[i] = k, v[i] = x;
  };
  auto rec = [&](auto &self, int l, int r) -> void {
    if (r - l < 2) return;
    int m = (l + r) / 2;
    for (int k = a[l]; k <= a[r]; k++) chk(m, k);
    self(self, l, m);
    for (int k = l + 1; k <= m; k++) chk(r, k);
    self(self, m, r);
  };
  if (a[0] = 0; n) chk(n, 0), rec(rec, 0, n);
  return pair{v, a};
}
