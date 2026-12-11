#include "../common.h"
#include "../../codebook/Math/LinearFuncModMin.cpp"
int main() {
  for (int t = 0; t < 30000; t++) {
    i64 mod = rnd(1, 300), a = rnd(0, mod - 1), b = rnd(0, mod - 1);
    vec<i64> want; i64 mn = LLONG_MAX;
    for (i64 x = 0; x < mod; x++) // period divides mod
      if (i64 v = (a * x + b) % mod; v < mn) mn = v, want.push_back(x);
    auto [X, DX] = min_of_linear_segments(a, b, mod);
    CHECK(ssize(X) == ssize(DX) + 1);
    vec<i64> got{X[0]};
    for (int i = 0; i < ssize(DX); i++) {
      CHECK(DX[i] > 0 && (X[i + 1] - X[i]) % DX[i] == 0);
      for (i64 v = X[i] + DX[i]; v <= X[i + 1]; v += DX[i]) got.push_back(v);
    }
    CHECK(got == want, << a << ' ' << b << ' ' << mod);
  }
  return report();
}
