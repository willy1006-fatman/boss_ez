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
// a[i] = leftmost argmin_j f(i, j), i < n, j < m, f
// totally monotone, e.g. Monge: f(i, j) + f(k, l) <=
// f(i, l) + f(k, j) for i < k, j < l; O(n + m) calls
template <class F, class C = less<>>
vec<int> smawk(int n, int m, F f, C cmp = {}) {
  using T = decltype(f(0, 0));
  // rows o, o + d, o + 2d, ... < n; columns c
  auto rec = [&](auto &self, int o, int d,
      const vec<int> &c) -> vec<int> {
    if (o >= n) return {};
    int h = (n - 1 - o) / d + 1;
    auto R = [&](int t) { return o + t * d; };
    vec<int> s, a(h);
    vec<T> v; // v[t] = f(R(t), s[t])
    for (int j : c) {
      while (size(s) &&
          cmp(f(R(size(s) - 1), j), v.back()))
        s.pop_back(), v.pop_back();
      if (ssize(s) < h)
        v.push_back(f(R(size(s)), j)), s.push_back(j);
    }
    auto a2 = self(self, o + d, d * 2, s);
    for (int i = 0, k = 0; i < h; i += 2) {
      int e = i + 1 < h ? a[i + 1] = a2[i / 2]
          : s.back();
      T b = f(R(i), a[i] = s[k]);
      while (s[k] != e)
        if (T x = f(R(i), s[++k]); cmp(x, b))
          b = x, a[i] = s[k];
    }
    return a;
  };
  vec<int> c(m);
  return iota(ALL(c), 0), rec(rec, 0, 1, c);
}
