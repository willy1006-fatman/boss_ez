#include "../common.h"
#include "fwt_op.h"
// and / or / xor convolution vs brute; subs_conv done as its comment says
int main() {
  for (int t = 0; t < 600; t++) {
    int n = rnd(0, 9), N = 1 << n;
    vec<int> a(N), b(N);
    for (auto &x : a) x = rnd(0, MD - 1);
    for (auto &x : b) x = rnd(0, MD - 1);
    vec<int> e[3] = {vec<int>(N), vec<int>(N), vec<int>(N)}, s(N);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) {
      i64 p = i64(a[i]) * b[j] % MD;
      e[0][i & j] = (e[0][i & j] + p) % MD, e[1][i | j] = (e[1][i | j] + p) % MD;
      e[2][i ^ j] = (e[2][i ^ j] + p) % MD;
      if (!(i & j)) s[i | j] = (s[i | j] + p) % MD;
    }
    for (int m = 0; m < 3; m++) CHECK(bit_conv(a, b, m) == e[m], << "t=" << t << " mode=" << m);
    CHECK(subset_conv(a, b) == s, << "t=" << t);
    for (int m = 0; m < 3; m++) {  // inverse undoes forward
      auto c = a; fwt_mode = m; fwt(c), fwt(c, true); CHECK(c == a, << "t=" << t << " inv mode=" << m);
    }
  }
  return report();
}
