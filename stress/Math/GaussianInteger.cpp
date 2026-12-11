#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/MillerRabinPollardRho.cpp"
#include "../../codebook/Math/GaussianInteger.cpp"
int main() {
  for (u64 n = 1; n <= 20000; n++) {
    set<pair<i64, i64>> want, got;
    for (i64 x = 0; x * x <= i64(n); x++) {
      i64 y = sqrtl(n - x * x);
      while (y * y > i64(n - x * x)) y--;
      while ((y + 1) * (y + 1) <= i64(n - x * x)) y++;
      if (x * x + y * y == i64(n)) want.insert({x, y});
    }
    auto r = norm_eq(n);
    for (auto z : r) got.insert({i64(z.x), i64(z.y)});
    CHECK(got == want && ssize(r) == ssize(got), << n);
  }
  for (int t = 0; t < 300; t++) { // big primes p = 1 mod 4
    u64 p;
    do p = rng() >> 2; while (p % 4 != 1 || !is_prime(p));
    auto z = split_prime(p);
    CHECK(z.norm() == i128(p), << p);
  }
  for (int t = 0; t < 20000; t++) { // gcd divides both, euclid
    GI<> a{rnd(-1e6, 1e6), rnd(-1e6, 1e6)}, b{rnd(-1e6, 1e6), rnd(-1e6, 1e6)};
    if (b == GI<>{}) continue;
    GI<> r = a % b;
    CHECK(2 * r.norm() <= b.norm());
    auto g = gcd(a, b);
    CHECK(a % g == GI<>{} && b % g == GI<>{});
  }
  return report();
}
