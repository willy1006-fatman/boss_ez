#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
template <class M> void test(u64 P) {
  for (int t = 0; t < 20000; t++) {
    u64 a = rng() % P, b = rng() % P; i64 k = rnd(0, 1e18);
    M x(a), y(b);
    CHECK((x + y).get() == (a + b) % P);
    CHECK((x - y).get() == (a + P - b) % P);
    CHECK((x * y).get() == u128(a) * b % P);
    CHECK((-x).get() == (P - a) % P);
    CHECK(M(i64(-a)).get() == (P - a) % P && M(i64(a) + i64(P) * 3).get() == a);
    if (b) CHECK((x / y * y).get() == a);
    u64 r = 1, base = a;
    for (i64 e = k; e; e /= 2, base = u128(base) * base % P)
      if (e & 1) r = u128(r) * base % P;
    CHECK(x.pow(k).get() == r % P);
  }
}
int main() {
  test<Mint<998244353>>(998244353);
  test<Mint<7>>(7);
  test<Mint<2>>(2);
  Mint<0>::mod = 1000000007; test<Mint<0>>(1000000007);
  Mint<0>::mod = 13; test<Mint<0>>(13);
  // generic Pow: matrix power of Fibonacci, custom op
  using A = array<u64, 4>;
  auto mul = [](A a, A b) { return A{a[0] * b[0] + a[1] * b[2], a[0] * b[1] + a[1] * b[3],
                                     a[2] * b[0] + a[3] * b[2], a[2] * b[1] + a[3] * b[3]}; };
  u64 f0 = 0, f1 = 1;
  for (int n = 0; n < 90; n++, f0 = exchange(f1, f0 + f1))
    CHECK(Pow(A{1, 1, 1, 0}, n, A{1, 0, 0, 1}, mul)[1] == f0, << n);
  CHECK(Pow<i64>(3, 13) == 1594323 && Pow<i64>(5, 0) == 1);
  // Binom vs Pascal triangle
  using B = Binom<Mint<998244353>>; vec<vec<u64>> c(300, vec<u64>(300));
  for (int n = 0; n < 300; n++) for (int k = 0; k <= n; k++)
    c[n][k] = k == 0 || k == n ? 1 : (c[n - 1][k - 1] + c[n - 1][k]) % 998244353;
  for (int n = 0; n < 300; n++) for (int k = -2; k <= n + 2; k++)
    CHECK(B::C(n, k).get() == (k < 0 || k > n ? 0 : c[n][k]));
  for (int n = 1; n < 5000; n++) CHECK((B::Inv(n) * n).get() == 1);
  return report();
}
