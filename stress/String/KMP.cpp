#include "../common.h"
#include "rs.h"
#include "../../codebook/String/KMP.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    string s = rstr(rnd(0, 30), rnd(1, 3)), p = rstr(rnd(1, 5), rnd(1, 3));
    auto f = build_fail(p);
    for (int i = 1; i <= ssize(p); i++) { // f[i]: border of p[0, i)
      int b = 0;
      for (int k = 1; k < i; k++) if (p.substr(0, k) == p.substr(i - k, k)) b = k;
      CHECK(f[i] == b, << p);
    }
    int c = 0;
    for (int i = 0; i + ssize(p) <= ssize(s); i++) c += s.substr(i, size(p)) == p;
    CHECK(match(s, p) == c, << s << ' ' << p);
  }
  return report();
}
