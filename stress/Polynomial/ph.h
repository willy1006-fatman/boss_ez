// shared helpers; include after common.h, ModInt and Poly
using M = Mint<998244353>; using P = Poly<M>;
inline P rpoly(int n) { P p(n); for (auto& x : p) x = rnd(0, 998244352); return p; }
inline P naive(const P& a, const P& b, int lim = INT_MAX) {
  if (a.empty() || b.empty()) return {};
  P r(min<i64>(ssize(a) + ssize(b) - 1, lim));
  for (int i = 0; i < ssize(a); i++) for (int j = 0; j < ssize(b) && i + j < ssize(r); j++)
    r[i + j] += a[i] * b[j];
  return r;
}
inline M horner(const P& f, M x) { M r = 0; for (int i = ssize(f); i--; ) r = r * x + f[i]; return r; }
