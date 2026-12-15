#include "../common.h"
#include "../../codebook/DataStructure/RMQ.cpp"
#include "../../codebook/String/SAIS-C++20.cpp"
int main() {
  for (int n = 1; n <= 260; n++) for (int mode = 0; mode < 5; mode++) {
    vec<i64> a(n);
    for (int i = 0; i < n; i++)
      a[i] = mode == 0 ? i : mode == 1 ? -i : mode == 2 ? 1 :
          mode == 3 ? rnd(-2, 2) : rnd(-10000000000LL, 10000000000LL);
    RMQ q(a);
    for (int i = 0; i < n; i++) {
      i64 best = a[i];
      for (int j = i; j < n; j++) {
        best = min(best, a[j]);
        CHECK(q.query(i, j + 1) == best);
      }
    }
  }
  for (int t = 0; t < 500; t++) {
    int n = rnd(1, 500);
    string s(n, 'a');
    for (char &c : s) c += rnd(0, t % 4);
    Suffix sf(s); RMQ q(sf.lcp);
    for (int it = 0; it < 500; it++) {
      int i = rnd(0, n - 1), j = rnd(0, n - 1), k = 0;
      while (max(i,j) + k < n && s[i+k] == s[j+k]) k++;
      auto [l, r] = minmax(sf.rk[i], sf.rk[j]);
      CHECK((i == j ? n - i : q.query(l + 1, r + 1)) == k);
    }
  }
  return report();
}
