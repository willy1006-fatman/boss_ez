struct Bits { // minimal bitset: Bits f(n + 1), ...
  vec<u64> a; Bits(int n = 0) : a(n / 64 + 1) {}
  void set(int i) { a[i >> 6] |= 1ULL << (i & 63); }
  void shiftLeftByOne() {
    for (int i = size(a) - 1; i >= 0; i--)
      a[i] = a[i] << 1 | (i ? a[i - 1] >> 63 : 0); }
#define OP(o) Bits &operator o##=(const Bits &b) { \
    for (int i = 0; auto &x : a) x o##= b.a[i++]; \
    return *this; }
  OP(|) OP(^) OP(&)
  Bits operator-(const Bits &b) const {
    Bits r = *this; u64 c = 0;
    for (int i = 0; i < size(a); i++) {
      u128 d = u128(a[i]) - b.a[i] - c;
      r.a[i] = u64(d), c = d >> 127; }
    return r; }
  int count() const { int s = 0;
    for (u64 x : a) s += popcount(x); return s; }
};
cin >> n >> m;
for (int i = 1, x; i <= n; i++)
  cin >> x, p[x].set(i);
for (int i = 1, x; i <= m; i++) {
  cin >> x, (g = f) |= p[x];
  f.shiftLeftByOne(), f.set(0);
  ((f = g - f) ^= g) &= g;
}
cout << f.count() << '\n';