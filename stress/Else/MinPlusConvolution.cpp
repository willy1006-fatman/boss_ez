#include "../common.h"
#include "../../codebook/Else/Smawk.cpp"
#include "../../codebook/Else/MinPlusConvolution.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    int n = rnd(0, t < 10000 ? 6 : 50), m = rnd(0, t < 10000 ? 6 : 50);
    vec<i64> a(n), b(m); i64 d = rnd(-1e9, 0), x = rnd(-1e12, 1e12);
    for (auto& y : a) y = x, x += d, d += rnd(0, t % 3 ? 3 : 1e9); // convex
    for (auto& y : b) y = rnd(-1e12, 1e12) / (t % 2 ? 1 : 1e11);
    vec<i64> c(n && m ? n + m - 1 : 0, infty<i64>);
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) c[i + j] = min(c[i + j], a[i] + b[j]);
    CHECK(min_plus_conv(a, b) == c, << "t=" << t);
  }
  return report();
}
