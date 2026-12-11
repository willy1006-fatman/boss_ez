#include "../common.h"
#include "../../codebook/Math/PiCount.cpp"
int main() {
  const int N = 3e7; vec<char> c(N + 1, 1); c[0] = c[1] = 0;
  for (int i = 2; i * i <= N; i++) if (c[i]) for (int j = i * i; j <= N; j += i) c[j] = 0;
  vec<int> pi(N + 1);
  for (int i = 1; i <= N; i++) pi[i] = pi[i - 1] + c[i];
  for (int n = 0; n <= 3000; n++) CHECK(pi_count(n) == pi[n], << n);
  for (int t = 0; t < 300; t++) { i64 n = rnd(0, N); CHECK(pi_count(n) == pi[n], << n); }
  CHECK(pi_count(1e10) == 455052511 && pi_count(1e11) == 4118054813LL);
  return report();
}
