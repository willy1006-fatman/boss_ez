#include "../common.h"
#include "../../codebook/Else/Hilbert.cpp"
// bijection onto [0, n^2) and consecutive indices are adjacent cells
int main() {
  for (int k = 0; k <= 9; k++) {
    int n = 1 << k; vec<pii> at(i64(n) * n, {-1, -1});
    for (int x = 0; x < n; x++) for (int y = 0; y < n; y++) {
      i64 h = hilbert(n, x, y);
      CHECK(0 <= h && h < i64(n) * n && at[h].ff == -1, << "n=" << n);
      if (0 <= h && h < i64(n) * n) at[h] = {x, y};
    }
    for (i64 i = 0; i + 1 < i64(n) * n; i++)
      CHECK(abs(at[i].ff - at[i + 1].ff) + abs(at[i].ss - at[i + 1].ss) == 1, << "n=" << n << " i=" << i);
    if (n > 1) CHECK(at[0] == pii(0, 0));
  }
  CHECK(hilbert(1 << 30, (1 << 30) - 1, 0) == (1ll << 60) - 1);
  return report();
}
