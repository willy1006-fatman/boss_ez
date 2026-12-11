#include "../common.h"
#include "rs.h"
#include "../../codebook/String/MinRotation.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    string s = rstr(rnd(1, 20), rnd(1, 3)), b = s;
    for (int i = 0; i < ssize(s); i++) b = min(b, s.substr(i) + s.substr(0, i));
    CHECK(rotate(s) == b, << s);
  }
  return report();
}
