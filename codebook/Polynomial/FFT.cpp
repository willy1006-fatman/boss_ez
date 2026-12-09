// same layout as Poly::ntt (output in bit-rev order)
using C = complex<double>;
template <bool inv = 0> void fft(vec<C>& a) {
  static vec<C> W{1}; const int n = size(a);
  while (2 * ssize(W) < n) {
    const int t = size(W); // 4t-th root
    const C z = polar(1.0, numbers::pi / (2 * t));
    for (int d = 0; d < t; d++) W.push_back(W[d] * z);
  }
  for (int h = 1; h < n; h *= 2) {
    const int p = inv ? h : n / 2 / h;
    for (int j = 0, d = 0; j < n; j += 2 * p, d++)
      for (int k = j; k < j + p; k++) {
        C &x = a[k], &y = a[k + p];
        if (!inv) y *= W[d];
        tie(x, y) = pair(x + y, x - y);
        if (inv) y *= W[d];
      }
  }
  if (inv) reverse(1 + ALL(a));
  if (inv) for (C& x : a) x /= n;
}
// exact if n max|a| max|b| < ~5e14; a, b nonempty
vec<i64> FFTMul(const vec<i64>& a, const vec<i64>& b) {
  int m = size(a) + size(b) - 1;
  vec<C> c(bit_ceil(unsigned(m)));
  for (int i = 0; i < ssize(a); i++) c[i].real(a[i]);
  for (int i = 0; i < ssize(b); i++) c[i].imag(b[i]);
  fft(c); for (C& x : c) x *= x; fft<1>(c);
  vec<i64> r(m); // (a + bi)^2 = ... + 2abi
  for (int i = 0; i < m; i++)
    r[i] = llround(c[i].imag() / 2);
  return r;
}
