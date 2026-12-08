// c[k] = min_j a[k - j] + b[j], a convex, b arbitrary
// out-of-range a[i] = convex extension by +inf;
// uses monotone_minima (or smawk, same interface)
template <class T>
vec<T> min_plus_conv(const vec<T> &a,
    const vec<T> &b) {
  int n = size(a), m = size(b), N = n + m - 1;
  if (!n || !m) return {};
  auto f = [&](int k, int j) {
    int i = k - j;
    return pair{max({0, -i, i - n + 1}),
        a[clamp(i, 0, n - 1)] + b[j]};
  };
  auto p = monotone_minima(N, m, f);
  vec<T> c(N);
  for (int k = 0; k < N; k++) c[k] = f(k, p[k]).second;
  return c;
}
