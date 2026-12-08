// dp[i] = min_{k < i} dp[k] + w(k, i), dp[0] = d0, w
// Monge; O(n log n) calls; returns {dp, argmin k}
template <class W, class C = less<>>
auto larsch_simple(int n, W w, decltype(w(0, 0)) d0,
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
// same as larsch_simple, O(n) calls (noshi91's port):
// even d: reduce rows (size s[d]); odd d: columns
template <class W, class C = less<>>
auto larsch(int n, W w, decltype(w(0, 0)) d0,
    C cmp = {}) {
  using T = decltype(w(0, 0));
  vec<int> s, fr(n + 1);
  for (int x = n; x; x >>= size(s) % 2) s.push_back(x);
  vec<int> cur(size(s)), st(cur);
  vec<vec<int>> cs(size(s));
  vec<T> v(n + 1, d0);
  auto ev = [&](int d, int i, int j) { // at level d
    for (; d--;) d % 2 ? j = cs[d][j] : i = 2 * i + 1;
    return v[j] + w(j, i + 1);
  };
  auto go = [&](auto &self, int d) -> int {
    int r = cur[d]++;
    if (d % 2) {
      auto &c = cs[d];
      for (int j = 2 * r - !!r; j <= 2 * r; j++) {
        for (int t; (t = ssize(c) - 1) != r - 1 &&
            cmp(ev(d, t, j), ev(d, t, c[t]));)
          c.pop_back();
        if (ssize(c) != s[d]) c.push_back(j);
      }
      return c[self(self, d + 1)];
    }
    if (r % 2) return cmp(ev(d, r, r),
        ev(d, r, st[d])) ? r : st[d];
    int p = st[d], e = st[d] = r + 1 == s[d] ? r
        : self(self, d + 1);
    T b = ev(d, r, p);
    for (int j = p + 1; j <= e; j++)
      if (T x = ev(d, r, j); cmp(x, b)) b = x, p = j;
    return p;
  };
  for (int i = 1; i <= n; i++)
    fr[i] = go(go, 0), v[i] = ev(0, i - 1, fr[i]);
  return pair{v, fr};
}
