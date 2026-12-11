#include "../common.h"
#include "../../codebook/Math/Montgomery.cpp"
#include "../../codebook/Polynomial/NTT_Mont.cpp"
// NTT<U>::multiply on raw (non-encoded) values vs naive convolution
template <class U> void test(U mod, U g, int T) {
  NTT<U> ntt(mod, g);
  auto mm = [&](U a, U b) { return U(u128(a) * b % mod); };
  // Mont: decode(mul(encode a, encode b)) == ab
  for (int t = 0; t < 1000; t++) {
    U a = U(rng()) % mod, b = U(rng()) % mod;
    U x = ntt.mul(ntt.mul(ntt.encode(a), ntt.encode(b)), 1);
    CHECK(x == mm(a, b));
    CHECK(ntt.add(a, b) == U((u128(a) + b) % mod) && ntt.sub(a, b) == U((u128(a) + mod - b) % mod));
  }
  for (int t = 0; t < T; t++) {
    int n = rnd(1, t < T / 2 ? 20 : 300), m = rnd(1, t < T / 2 ? 20 : 300);
    U lim = t % 3 ? mod : U(rnd(1, 3));
    vec<U> a(n), b(m), c(n + m - 1);
    for (U& x : a) x = U(rng()) % lim;
    for (U& x : b) x = U(rng()) % lim;
    for (int i = 0; i < n; i++)
      for (int j = 0; j < m; j++) c[i + j] = U((u128(c[i + j]) + mm(a[i], b[j])) % mod);
    CHECK(ntt.multiply(a, b) == c, << "mod=" << u64(mod) << " n=" << n << " m=" << m);
  }
  CHECK(ntt.multiply({}, {1}).empty());
}
// Mont alone on random odd moduli (NTT primes are 1 mod 2^k, which hides a short inv loop)
template <class U> void mont(int T) {
  for (int t = 0; t < T; t++) {
    U m = (U(rng()) >> rnd(0, sizeof(U) * 8 - 2)) | 1; if (m == 1) m = 3;
    Mont<U> M(m);
    for (int it = 0; it < 50; it++) {
      U a = U(rng()) % m, b = U(rng()) % m, ab = U(u128(a) * b % m);
      CHECK(M.mul(M.mul(M.encode(a), M.encode(b)), 1) == ab, << "m=" << u64(m));
      CHECK(M.add(a, m - a) == (a ? 0 : a) && M.add(a, b) == U((u128(a) + b) % m));
      CHECK(M.sub(a, a) == 0 && M.sub(a, b) == U((u128(a) + m - b) % m));
    }
  }
}
int main() {
  mont<unsigned>(3000), mont<u64>(3000);
  test<unsigned>(998244353, 3, 300);
  test<unsigned>(167772161, 3, 300);
  test<unsigned>(7340033, 3, 300);
  test<u64>(4179340454199820289ULL, 3, 300); // 29 * 2^57 + 1
  test<u64>(998244353, 3, 100);
  return report();
}
