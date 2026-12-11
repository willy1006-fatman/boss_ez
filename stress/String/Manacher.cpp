#include "../common.h"
#include "rs.h"
#include "../../codebook/String/Manacher.cpp"
int main() {
  for (int t = 0; t < 20000; t++) {
    string s = rstr(rnd(0, 30), rnd(1, 3)); int n = size(s);
    auto r = manacher(s);
    CHECK(ssize(r) == max(0, 2 * n - 1), << s);
    for (int j = 0; j < 2 * n - 1; j++) {
      int l = j / 2, h = (j + 1) / 2, len = 0; // center t[l..h]
      while (l >= 0 && h < n && s[l] == s[h])
        len = h - l + 1, l--, h++;
      CHECK(r[j] == len, << s << " j=" << j);
    }
  }
  return report();
}
