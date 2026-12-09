// a[i] = leftmost argmin_j f(i, j), i < n, j < m,
// a must be nondecreasing; O((n + m) log n) calls
template <class F, class C = less<>>
vec<int> monotone_minima(int n, int m, F f,
    C cmp = {}) {
  vec<int> a(n);
  auto rec = [&](auto &self, int l, int r, int jl,
      int jr) -> void {
    if (l >= r) return;
    int i = (l + r) / 2;
    auto b = f(i, a[i] = jl);
    for (int j = jl + 1; j < jr; j++)
      if (auto x = f(i, j); cmp(x, b)) b = x, a[i] = j;
    self(self, l, i, jl, a[i] + 1);
    self(self, i + 1, r, a[i], jr);
  };
  return rec(rec, 0, n, 0, m), a;
}
// same as monotone_minima, f totally monotone, e.g.
// Monge: f(i, j) + f(k, l) <= f(i, l) + f(k, j) for
// i < k, j < l; O(n + m) calls
template <class F, class C = less<>>
vec<int> smawk(int n, int m, F f, C cmp = {}) {
  using T = decltype(f(0, 0));
  auto rec = [&](auto &self, const vec<int> &r,
      const vec<int> &c) -> vec<int> {
    const int h = size(r); vec<int> a(h), nr, s;
    if (!h) return a;
    vec<T> v; // v[t] = f(r[t], s[t])
    for (int j : c) {
      for (int t; (t = size(s)) &&
          cmp(f(r[t - 1], j), v.back()); )
        s.pop_back(), v.pop_back();
      if (int t = size(s); t < h)
        v.push_back(f(r[t], j)), s.push_back(j);
    }
    for (int i = 1; i < h; i += 2) nr.push_back(r[i]);
    auto na = self(self, nr, s);
    for (int i = 0, k = 0; i < h; i += 2) {
      if (i + 1 < h) a[i + 1] = na[i / 2];
      int e = i + 1 < h ? a[i + 1] : s.back();
      for (T b = f(r[i], a[i] = s[k]); s[k] != e; )
        if (T x = f(r[i], s[++k]); cmp(x, b))
          b = x, a[i] = s[k];
    }
    return a;
  };
  vec<int> r(n), c(m); iota(ALL(r), 0);
  return iota(ALL(c), 0), rec(rec, r, c);
}
