#include "../common.h"
#include "rs.h"
#include "../../codebook/String/Z.cpp"
#include "../../codebook/String/MainLorentz.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    string s = rstr(rnd(1, 30), rnd(1, 3)); int n = size(s);
    set<pii> want, got; // (start p, half length)
    for (int p = 0; p < n; p++) for (int l = 1; p + 2 * l <= n; l++)
      if (s.compare(p, l, s, p + l, l) == 0) want.insert({p, l});
    for (auto [l, r, len] : main_lorentz(s))
      for (int p = l; p <= r; p++) got.insert({p, len});
    CHECK(got == want, << s);
  }
  return report();
}
