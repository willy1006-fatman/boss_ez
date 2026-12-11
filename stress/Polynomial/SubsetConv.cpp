#include "../common.h"
// vs O(4^n) brute, n = 0..10; also all values P - 1
#include "../../codebook/Polynomial/SubsetConv.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = t % 11, N = 1 << n; vec<U> a(N), b(N), e(N);
    for (auto &x : a) x = rng() % (t % 2 ? P : 3); for (auto &x : b) x = rng() % (t % 2 ? P : 3);
    if (t % 7 == 0) fill(ALL(a), P - 1), fill(ALL(b), P - 1);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (!(i & j)) e[i | j] = (e[i | j] + u64(a[i]) * b[j]) % P;
    CHECK(subset_conv(a, b) == e, << "t=" << t << " n=" << n);
  }
  return report();
}
