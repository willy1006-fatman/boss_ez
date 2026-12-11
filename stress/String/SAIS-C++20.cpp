#include "../common.h"
#include "rs.h"
#include "../../codebook/String/SAIS-C++20.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    string s = rstr(rnd(1, 40), rnd(1, 4)); int n = size(s);
    Suffix sf(s);
    vec<int> sa(n); iota(ALL(sa), 0);
    ranges::sort(sa, {}, [&](int i) { return s.substr(i); });
    CHECK(sf.sa == sa, << s);
    for (int i = 0; i < n; i++) CHECK(sf.rk[sa[i]] == i);
    for (int i = 1; i < n; i++) {
      int k = 0;
      while (max(sa[i], sa[i - 1]) + k < n && s[sa[i] + k] == s[sa[i - 1] + k]) k++;
      CHECK(sf.lcp[i] == k, << s);
    }
    CHECK(sf.lcp[0] == 0);
  }
  return report();
}
