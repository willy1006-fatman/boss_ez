#include "../common.h"
#include "../../codebook/Math/FloorSum.cpp"
int main() {
  for (int t = 0; t < 100000; t++) {
    i64 n = rnd(0, 200), m = rnd(1, 50), a = rnd(-1e9, 1e9), b = rnd(-1e9, 1e9);
    if (t % 2) a = rnd(-100, 100), b = rnd(-100, 100);
    i64 s = 0;
    for (i64 i = 0; i < n; i++) { i64 v = a * i + b; s += v / m - (v % m < 0); }
    CHECK(floor_sum(n, m, a, b) == s, << n << ' ' << m << ' ' << a << ' ' << b);
  }
  return report();
}
