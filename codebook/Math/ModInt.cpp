// r * a^k, f associative, k >= 0
template <class T, class F = multiplies<>>
T Pow(T a, u64 k, T r = 1, F f = {}) {
  for (; k; k /= 2, a = f(a, a))
    if (k & 1) r = f(r, a);
  return r; }
#define OP(o, e) \
    Mint& operator o##=(Mint b) { e; return *this; } \
    friend inline Mint operator o \
        (Mint a, Mint b) { return a o##= b; }
template <int P, int G> struct ModBase {
  static constexpr int mod = P, g = G; };
template <int Id> struct ModBase<0, Id> { // runtime
  static inline int mod = 2, g; }; // 2: Poly::W{1}
template <int P, int G = 3>
struct Mint : ModBase<P, G> {
  using ModBase<P, G>::mod;
  constexpr Mint(i64 x = 0)
      : v((x % mod + mod) % mod) {}
  OP(+, v = min(v + b.v, v + b.v - mod))
  OP(-, v = min(v - b.v, v - b.v + mod))
  OP(*, v = u64(v) * b.v % mod)
  OP(/, *this *= b.pow(mod - 2))
  Mint operator-() const { return 0 - *this; }
  Mint pow(u64 k) const { return Pow(*this, k); }
  bool operator==(Mint b) const { return v == b.v; }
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
