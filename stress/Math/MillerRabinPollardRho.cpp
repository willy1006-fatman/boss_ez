#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/MillerRabinPollardRho.cpp"
bool slow(u64 n) {
  if (n < 2) return false;
  for (u64 d = 2; d * d <= n; d++) if (n % d == 0) return false;
  return true;
}
int main() {
  for (u64 n = 0; n < 200000; n++) CHECK(is_prime(n) == slow(n), << n);
  for (u64 n : {3215031751ULL, 3825123056546413051ULL, 2152302898747ULL, 3474749660383ULL,
                561ULL, 341550071728321ULL, 4759123141ULL * 3, (1ULL << 61) - 1, 18446744073709551557ULL,
                18446744073709551615ULL, 999999999989ULL * 999983ULL, 4294967291ULL * 4294967279ULL})
    CHECK(is_prime(n) == (n == (1ULL << 61) - 1 || n == 18446744073709551557ULL), << n);
  vec<u64> ps; // random primes of mixed sizes
  while (ssize(ps) < 300) {
    u64 b = rnd(2, 62), p = rng() >> (64 - b) | 1;
    if (p > 1 && slow(p) == is_prime(p) && is_prime(p)) ps.push_back(p);
  }
  for (int t = 0; t < 2000; t++) {
    vec<u64> f; u128 n = 1;
    for (int k = rnd(1, 4); k--; ) {
      u64 p = ps[rnd(0, ssize(ps) - 1)];
      if (n * p >> 64) break;
      n *= p, f.push_back(p);
    }
    if (rnd(0, 3) == 0 && !(n * 4 >> 64)) n *= 4, f.push_back(2), f.push_back(2);
    ranges::sort(f);
    CHECK(factorize(u64(n)) == f, << u64(n));
  }
  CHECK(factorize(1).empty());
  return report();
}
