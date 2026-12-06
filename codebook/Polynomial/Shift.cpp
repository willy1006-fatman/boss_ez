// members of struct Poly
Poly TaylorShift(T c) const {
  auto& p = *this; // p(x + c)
  const int n = size(p); if (!n) return {};
  Poly a(n), b(n);
  T z = 1; For(i, 0, n) {
    a[i] = p[i] * B::Fac(i);
    b[i] = z * B::IFac(i), z *= c;
  }
  // k! [x^k] p(x + c) = sum_j (k+j)! p[k+j] c^j / j!
  a = MulT(a, b, n);
  For(i, 0, n) a[i] *= B::IFac(i);
  return a;
}
friend Poly SampleShift(const Poly& f, T c, int m) {
  // f(0..n-1) -> f(c..c+m-1); deg < n; max(n, m) < mod
  const int n = size(f); if (!n) return Poly(m);
  Poly a(n), e(n), b(n), r(m);
  T z = 1; For(i, 0, n) {
    a[i] = f[i] * B::IFac(i);
    e[i] = i & 1 ? -B::IFac(i) : B::IFac(i);
    b[i] = z * B::IFac(i), z *= c - i;
  }
  a = Mul(a, e, n); // a[k] = D^k f(0) / k!
  For(i, 0, n) a[i] *= B::Fac(i);
  // a[k] = D^k f(c) = sum_l D^(k+l) f(0) C(c, l)
  a = MulT(a, b, n);
  For(i, 0, n) a[i] *= B::IFac(i);
  For(i, 0, m) r[i] = B::IFac(i);
  // f(c + j) / j! = sum_k D^k f(c) / k! * 1 / (j-k)!
  r = Mul(a, r, m);
  For(i, 0, m) r[i] *= B::Fac(i);
  return r;
}
