#include "../common.h"
#include "../../codebook/Math/Extgcd.cpp"
#include "../../codebook/Math/CRT.cpp"
int main() {
  for (int t = 0; t < 200000; t++) { // extgcd
    i64 a = rnd(0, 1e9), b = rnd(0, 1e9);
    auto [x, y] = extgcd(a, b);
    CHECK(i128(a) * x + i128(b) * y == gcd(a, b), << a << ' ' << b);
  }
  for (int t = 0; t < 100000; t++) {
    i64 m1 = rnd(1, 60), m2 = rnd(1, 60), x1 = rnd(0, m1 - 1), x2 = rnd(0, m2 - 1);
    i64 want = -1, l = lcm(m1, m2);
    for (i64 x = 0; x < l; x++) if (x % m1 == x1 && x % m2 == x2) { want = x; break; }
    auto [r, L] = CRT(x1, m1, x2, m2);
    if (want < 0) CHECK(r == -1);
    else CHECK(r == want && L == l, << x1 << ' ' << m1 << ' ' << x2 << ' ' << m2);
  }
  return report();
}
