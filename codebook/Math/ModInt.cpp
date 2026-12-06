#define OP(o, e) \
    Mint& operator o##=(Mint b) { e; return *this; } \
    friend inline Mint operator o \
        (Mint a, Mint b) { return a o##= b; }
template <int P, int G = 3> struct Mint {
  static constexpr int mod = P, g = G;
  constexpr Mint(i64 x = 0) : v((x % P + P) % P) {}
  OP(+, v = min(v + b.v, v + b.v - P))
  OP(-, v = min(v - b.v, v - b.v + P))
  OP(*, v = 1ULL * v * b.v % P)
  OP(/, *this *= b.pow(P - 2))
  Mint operator-() const { return 0 - *this; }
  Mint pow(i64 k) const { Mint r = 1, b = *this;
    for (; k; k /= 2, b *= b) if (k & 1) r *= b;
    return r; }
  bool operator==(const Mint&) const = default;
  constexpr unsigned get() const { return v; }
  friend ostream& operator<<(ostream& os, Mint a) {
    return os << a.v; }
  friend istream& operator>>(istream& is, Mint& a) {
    i64 x; is >> x; a = x; return is; }
private:
  unsigned v;
};
#undef OP
// n!, 1/n!, grown on demand, n < mod
template <class T> struct Binom {
  static inline vec<T> f{1}, g{1};
  static void Reserve(int n) {
    const int s = size(f); if (n < s) return;
    const int t = min<i64>(max(n + 1, 2 * s), T::mod);
    f.resize(t), g.resize(t);
    for (int i = s; i < t; i++) f[i] = f[i - 1] * i;
    g[t - 1] = T(1) / f[t - 1];
    for (int i = t; --i > s; ) g[i - 1] = g[i] * i;
  }
  static T Fac(int n) { Reserve(n); return f[n]; }
  static T IFac(int n) { Reserve(n); return g[n]; }
  static T Inv(int n) { // n >= 1
    Reserve(n); return g[n] * f[n - 1]; }
  static T C(int n, int k) {
    return k < 0 || k > n ? 0 : Fac(n) * IFac(k)
        * IFac(n - k); }
};
