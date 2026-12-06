// members of struct Poly
friend T LinearRec(
    const Poly& a, const Poly& c, i64 k) {
  // a[n] = sum_j c[j] a[n-1-j], d = size(c) >= 1
  int d = size(c);
  assert(d >= 1 && ssize(a) == d && k >= 0);
  Poly q{1}; for (T x : c) q.push_back(-x);
  Poly p = Mul(a, q, d);
  const int N = bit_ceil(unsigned(d + 1));
  const T i2 = T(1) / 2;
  // values at 2N roots
  p.resize(2 * N), q.resize(2 * N), ntt(p), ntt(q);
  auto Double = [N](Poly& f) {
    // N roots -> 2N roots (deg f < N)
    Poly g = f; ntt<1>(g);
    T z = 1; For(i, 0, N) g[i] *= z, z *= W[N / 2];
    ntt(g), f.insert(end(f), ALL(g));
  };
  // k odd: [x^k] P/Q = [x^(k+1)] xP/Q
  for (; k > 1; k = (k + 1) / 2) {
    if (ssize(p) == N) Double(p), Double(q);
    // positions 2e, 2e+1 hold roots W[e], -W[e]
    For(e, 0, N) {
      T u = p[2 * e] * q[2 * e + 1];
      T v = p[2 * e + 1] * q[2 * e];
      p[e] = (k & 1 ? (u - v) * W[e] : u + v) * i2;
      q[e] = q[2 * e] * q[2 * e + 1];
    }
    p.resize(N), q.resize(N);
  }
  ntt<1>(p), ntt<1>(q);
  return k ? p[1] - p[0] * q[1] : p[0]; // q[0] == 1
}
