#include "../common.h"
#include "../../codebook/Polynomial/FFT.cpp"
int main() {
  for (int t = 0; t < 2000; t++) {
    int n = rnd(1, 300), m = rnd(1, 300); i64 V = t % 2 ? 1e5 : 1e3;
    vec<i64> a(n), b(m), c(n + m - 1);
    for (auto& x : a) x = rnd(-V, V);
    for (auto& x : b) x = rnd(-V, V);
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) c[i + j] += a[i] * b[j];
    CHECK(FFTMul(a, b) == c, << "t=" << t);
  }
  return report();
}
