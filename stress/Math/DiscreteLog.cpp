#include "../common.h"
#include "../../codebook/Math/DiscreteLog.cpp"
int main() {
  for (int t = 0; t < 30000; t++) {
    i64 m = rnd(1, 300), a = rnd(0, 400), b = rnd(0, 400), want = -1, x = 1 % m;
    for (int k = 0; k <= 2 * m + 5; k++, x = x * a % m)
      if (x == b % m) { want = k; break; }
    CHECK(DiscreteLog(a, b, m) == want, << a << ' ' << b << ' ' << m);
  }
  return report();
}
