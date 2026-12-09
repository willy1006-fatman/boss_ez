// same as larsch (LARSCH.cpp), O(n) calls, big const
// (noshi91's port); not printed
// even d: reduce rows (size s[d]); odd d: columns
template <class W, class C = less<>>
auto larsch_linear(int n, W w, decltype(w(0, 0)) d0,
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
