#include "../common.h"
#include "rs.h"
#include "../../codebook/String/LyndonFactorization.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    string s = rstr(rnd(0, 25), rnd(1, 3)), cat;
    auto w = duval(s);
    for (int i = 0; i < ssize(w); i++) {
      cat += w[i];
      for (int k = 1; k < ssize(w[i]); k++) CHECK(w[i] < w[i].substr(k), << s);
      if (i) CHECK(w[i - 1] >= w[i], << s);
    }
    CHECK(cat == s, << s);
  }
  return report();
}
