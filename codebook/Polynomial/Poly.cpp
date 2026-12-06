#define For(i, a, b) for (int i : views::iota(a, b))
template <class T> struct Poly : vec<T> {
using vec<T>::vec;
using B = Binom<T>;
static inline vec<T> W{1}; // twiddle of block d
template <bool inv = 0> static void ntt(Poly& a) {
  const int n = size(a);
  // W[d + t] = W[d] * (primitive 4t-th root)
  while (2 * ssize(W) < n) {
    const int t = size(W);
    const T z = T(T::g).pow((T::mod - 1) / (4 * t));
    For(d, 0, t) W.push_back(W[d] * z);
  }
  for (int h = 1; h < n; h *= 2) {
    const int p = inv ? h : n / 2 / h; // big -> small
    for (int j = 0, d = 0; j < n; j += 2 * p, d++) {
      const T w = W[d];
      For(k, j, j + p) {
        T &x = a[k], &y = a[k + p];
        if (!inv) y *= w; // twiddle, then add/sub
        tie(x, y) = pair(x + y, x - y);
        if (inv) y *= w; // inverse: add/sub, twiddle
      }
    }
  }
  if (inv) { // F^-1 = J F^T / n
    reverse(1 + ALL(a));
    for (T z = -T((T::mod - 1) / n); T& x : a) x *= z;
  }
}
friend Poly Pre(Poly p, int N) {
  p.resize(N); return p; }
friend Poly Rev(Poly p) { reverse(ALL(p)); return p; }
friend Poly operator*(Poly p, T c) {
  for (T& x : p) x *= c;
  return p; }
friend Poly Mul(Poly a, Poly b,
    int bound = infty<int>) {
  int m = size(a) + size(b) - 1;
  int n = bit_ceil(unsigned(m));
  a.resize(n), b.resize(n), ntt(a), ntt(b);
  For(i, 0, n) a[i] *= b[i];
  ntt<1>(a);
  return Pre(std::move(a), min(m, bound));
}
static Poly Newton(const Poly& p, T init, auto&& f) {
  Poly q{init};
  for (int s = 2; size(q) < size(p); s *= 2) {
    auto a = Pre(Pre(p, s), s * 2); q.resize(s * 2);
    f(q, a, s * 2); q.resize(s);
  }
  return Pre(std::move(q), size(p));
}
static void InvIter(Poly& g, Poly& f, int s) {
  // g = 2g' - fg'^2
  ntt(g), ntt(f);
  For(i, 0, s) g[i] *= T(2) - g[i] * f[i];
  ntt<1>(g);
}
Poly Inv() const {
  return Newton(*this, T(1) / (*this)[0], InvIter);
}
Poly Derivative() const { Poly r;
  for (int i = 1; i < ssize(*this); i++)
    r.push_back((*this)[i] * i);
  return r; }
Poly Integral() const { Poly r{0};
  for (int i = 0; T x : *this)
    r.push_back(x * B::Inv(++i));
  return r; }
Poly Log() const {
  assert((*this)[0] == 1);
  return Pre(Mul(Derivative(), Inv()).Integral(),
      size(*this)); }
Poly Exp() const { auto& p = *this; // p[0] == 0
  Poly h{1}; // 1/g
  return Newton(p, T(1), [&](auto& g, auto& f, int s) {
    const int m = s / 4; // g = exp(f) x^m -> x^2m
    auto a = Pre(g, 2 * m); h.resize(2 * m);
    InvIter(h, a, 2 * m); h.resize(m); // h = 1/g x^m
    auto r = Pre(Mul(Pre(g, m),
        Pre(f, m).Derivative()), 2 * m - 1);
    // (gf' - g') / g / x^(m-1)
    auto t = Mul(Poly(m - 1 + ALL(r)), h, m);
    For(i, 0, m) (t[i] *= B::Inv(m + i)) += f[m + i];
    t = Mul(Pre(g, m), t, m); // g (f - log g) / x^m
    copy(ALL(t), begin(g) + m);
  });
}
Poly Pow(i64 k) const { auto& p = *this;
  assert(k >= 0);
  int N = size(p), M = 0;
  if (!N || !k) return Pre(Poly{1}, N);
  while (M < N && p[M] == 0) M++;
  if (M && (k >= N || k * M >= N)) return Poly(N);
  // now M * k < N, but when M == 0, k may be big
  int S = M * k; Poly a(begin(p) + M, end(p) - S + M);
  a = ((a * (T(1) / a[0])).Log() * k).Exp()
      * a[0].pow(k);
  a.insert(begin(a), S, 0); return a;
}
optional<Poly> Sqrt() const { auto& p = *this;
  // q^2 = p mod x^n, nullopt if none
  const int N = size(p); int M = 0;
  while (M < N && p[M] == 0) M++;
  if (M == N) return Poly(N);
  const int z = QuadraticResidue(p[M].get(), T::mod);
  if (M % 2 || z == -1) return nullopt;
  Poly a(begin(p) + M, end(p)); a.resize(N - M / 2);
  // q = (q + f / q) / 2 mod x^(s/2)
  a = Newton(a, T(z), [](Poly& q, Poly& f, int s) {
    const int t = s / 2;
    auto c = Mul(Pre(f, t), Pre(q, t).Inv(), t);
    For(i, 0, t)
      q[i] = (q[i] + c[i]) * T((T::mod + 1) / 2);
  });
  a.insert(begin(a), M / 2, 0); return a;
}
friend Poly MulT(const Poly& a, const Poly& b, int k) {
  // c[i] = sum_j a[i+j] b[j], i < k
  assert(size(b) >= 1);
  auto r = Mul(a, Rev(b));
  return Pre(Poly(size(b) - 1 + ALL(r)), k);
}
friend pair<Poly, Poly> DivMod(
    const Poly& a, const Poly& b) {
  // a = bq + r, size(q) = max(0, n-m+1), size(r) = m-1
  int n = size(a), m = size(b), k = n - m + 1;
  assert(m && b.back() != 0);
  if (k <= 0) return {{}, Pre(a, m - 1)};
  Poly q = Rev(
      Mul(Pre(Rev(a), k), Pre(Rev(b), k).Inv(), k));
  Poly r = Mul(b, q, m - 1);
  For(i, 0, m - 1) r[i] = a[i] - r[i];
  return {q, r};
}
// Polynomial subsection members go here
};
#undef For
