#include "../common.h"
#include "rs.h"
#include "../../codebook/String/Z.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    string s = rstr(rnd(0, 30), rnd(1, 3));
    auto z = z_algo(s);
    CHECK(ssize(z) == ssize(s));
    for (int i = 0; i < ssize(s); i++) {
      int k = 0;
      while (i + k < ssize(s) && s[k] == s[i + k]) k++;
      CHECK(z[i] == k, << s << " i=" << i);
    }
  }
  return report();
}
