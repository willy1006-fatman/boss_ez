// a * b mod any m < 2^31: 3 NTT primes + Garner
// exact when size * max(a) * max(b) < 7.8e25
vec<int> MulAnyMod(vec<int> a, vec<int> b, int m) {
  using T1 = Mint<998244353>;
  using T2 = Mint<167772161>;
  using T3 = Mint<469762049>;
  auto go = [&]<class T>(T) {
    return Mul(Poly<T>(ALL(a)), Poly<T>(ALL(b))); };
  auto x = go(T1()); auto y = go(T2());
  auto z = go(T3());
  const u64 m1 = T1::mod, m12 = m1 * T2::mod % m;
  const T2 i1 = T2(1) / m1;
  const T3 i12 = T3(1) / (T3(m1) * T2::mod);
  vec<int> r(size(x));
  for (int i = 0; i < ssize(r); i++) {
    u64 s = x[i].get(); // s < m1, then s < m1 m2
    s += m1 * ((y[i] - s) * i1).get();
    r[i] = (s + m12 * ((z[i] - s) * i12).get()) % m;
  }
  return r;
}
