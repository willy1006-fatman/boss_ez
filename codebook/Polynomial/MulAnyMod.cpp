// exact a * b as u128 if all < 7.8e25; m > 0: mod m
auto MulAnyMod(vec<int> a, vec<int> b, u64 m = 0) {
  using T1 = Mint<998244353>;
  using T2 = Mint<167772161>;
  using T3 = Mint<469762049>;
  auto go = [&]<class T>(T) {
    return Mul(Poly<T>(ALL(a)), Poly<T>(ALL(b))); };
  auto x = go(T1()); auto y = go(T2());
  auto z = go(T3());
  const u64 m1 = T1::mod, m12 = m1 * T2::mod;
  const T2 i1 = T2(1) / m1;
  const T3 i12 = T3(1) / (T3(m1) * T2::mod);
  vec<u128> r(size(x));
  for (int i = 0; i < ssize(r); i++) {
    u64 s = x[i].get(); // s < m1, then s < m1 m2
    s += m1 * ((y[i] - s) * i1).get();
    r[i] = s + u128(m12) * ((z[i] - s) * i12).get();
    if (m) r[i] %= m;
  }
  return r;
}