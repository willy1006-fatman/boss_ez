// members of struct Poly
static void Halve(
    Poly& Q, int& s, int& a, int& b, int m, auto&& f) {
  // x-even part of Q(x,y)Q(-x,y); f(D, ntt(Q)) first
  const int D = bit_ceil(unsigned(2 * s - 1)),
      Y = bit_ceil(unsigned(b - 1 + max(a, b - 1)));
  // y^Y = 1: row 2b-2 of Q(x,y)Q(-x,y) = T(x)T(-x)
  Poly q(D * Y), t(D);
  For(j, 0, b)
    copy_n(begin(Q) + s * j, s, begin(q) + D * j);
  copy_n(begin(Q) + s * (b - 1), s, begin(t));
  // stride D even: Q(-x,y) = Q(-z), y = z^D, i.e. k^1
  ntt(q), ntt(t), f(D, q);
  for (int k = 0; k < D * Y; k += 2)
    q[k] = q[k + 1] = q[k] * q[k + 1];
  for (int k = 0; k < D; k += 2)
    t[k] = t[k + 1] = t[k] * t[k + 1];
  ntt<1>(q), ntt<1>(t);
  if (Y < 2 * b - 1) For(i, 0, D) q[i] -= t[i];
  s = (s + 1) / 2;
  a = min(a + b - 1, m), b = min(2 * b - 1, m);
  Q.assign(s * b, 0);
  For(j, 0, min(b, Y))
    For(i, 0, s) Q[i + s * j] = q[2 * i + D * j];
  // the wrapped row is T(x)T(-x) itself
  if (b > Y)
    For(i, 0, s) Q[i + s * Y] = t[2 * i];
}
friend Poly PowProj(
    const Poly& w, const Poly& g, int m) {
  // r[k] = sum_i w[i] [x^i] g^k, k < m
  if (!m) return {};
  int s = size(w), a = 1, b = 2;
  // [x^(s-1)] P/Q: P = rev(w), Q = 1 - y g
  // x^i y^j at i + s j
  if (!s) return Poly(m);
  Poly P = Rev(w), Q = Pre(Poly{1}, s), p;
  for (T x : Pre(g, s)) Q.push_back(-x);
  while (s > 1) { // a, b = y-sizes of P, Q
    int D = 0, o = (s - 1) & 1;
    Halve(Q, s, a, b, m, [&](int d, const Poly& q) {
      D = d, p.assign(size(q), 0);
      For(j, 0, a)
        copy_n(begin(P) + s * j, s, begin(p) + D * j);
      ntt(p);
      For(k, 0, ssize(p)) p[k] *= q[k ^ 1];
      ntt<1>(p);
    });
    P.assign(s * a, 0);
    For(j, 0, a)
      For(i, 0, s) P[i + s * j] = p[2 * i + o + D * j];
  }
  // s == 1: P(0, y) / Q(0, y)
  return Mul(Pre(P, m), Pre(Q, m).Inv(), m);
}
friend Poly Compose(const Poly& f, const Poly& g) {
  // f(g(x)) mod x^size(g), transpose of PowProj
  const int m = size(f); int s = size(g), a = 1, b = 2;
  if (!s || !m) return Poly(s);
  Poly Q = Pre(Poly{1}, s);
  for (T x : g) Q.push_back(-x);
  // per level: s, a, D and the ntt of Q
  vec<array<int, 3>> st; vec<Poly> Qs;
  while (s > 1)
    Halve(Q, s, a, b, m, [&](int D, const Poly& q) {
      st.push_back({s, a, D}), Qs.push_back(q); });
  // transpose of Mul(Pre(P, m), 1 / Q(0, y), m)
  Poly P = MulT(f, Pre(Q, m).Inv(), a);
  // parity part of P(x,y)Q(-x,y), last level first
  for (int l = size(st); l--; ) {
    const auto [S, A, D] = st[l];
    const int o = (S - 1) & 1;
    Poly u(size(Qs[l]));
    For(j, 0, a)
      For(i, 0, s) u[2 * i + o + D * j] = P[i + s * j];
    // (F^-1 diag F)^T = J F^-1 diag F J
    reverse(1 + ALL(u)), ntt(u);
    For(k, 0, ssize(u)) u[k] *= Qs[l][k ^ 1];
    ntt<1>(u), reverse(1 + ALL(u));
    s = S, a = A, P.assign(s * a, 0);
    For(j, 0, a)
      copy_n(begin(u) + D * j, s, begin(P) + s * j);
  }
  return Rev(P); // a == 1, s == size(g)
}
Poly CompInv() const {
  auto& f = *this;
  // f[0]==0, f[1]!=0: f(g) = x mod x^size(f)
  const int n = size(f) - 1;
  if (n < 1) return Poly(size(f));
  Poly w(n + 1), H(n); w[n] = 1;
  auto A = PowProj(w, f, n + 1); // A[k] = [x^n] f^k
  // Lagrange: H = (x/g)^n mod x^n
  For(k, 1, n + 1) H[n - k] = A[k] * n * B::Inv(k);
  // x/g = f[1] (H/H[0])^(1/n)
  H = ((H * (T(1) / H[0])).Log() * B::Inv(n)).Exp();
  H = (H * f[1]).Inv();
  H.insert(begin(H), 0);
  return H;
}
