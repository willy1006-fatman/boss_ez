#include "../common.h"
#include "../../codebook/Else/SlopeTrick.cpp"
// brute: f on integers [-R, R]; expansions only read within a window, so
// boundary error moves inward by at most the total expansion
int main() {
  const int R = 3000, Q = 500;
  for (int t = 0; t < 2000; t++) {
    SlopeTrick<i64> st; vec<i64> f(2 * R + 1);
    for (int it = 0; it < 40; it++) {
      int op = rnd(0, 4);
      if (op == 0) { i64 a = rnd(-50, 50); st.add_left(a); for (int x = -R; x <= R; x++) f[x + R] += max<i64>(0, a - x); }
      else if (op == 1) { i64 a = rnd(-50, 50); st.add_right(a); for (int x = -R; x <= R; x++) f[x + R] += max<i64>(0, x - a); }
      else if (op == 2 && it % 2) {
        i64 l = rnd(0, 10), r = rnd(0, 10); st.expand(l, r); auto g = f;
        for (int x = -R; x <= R; x++) {
          i64 m = infty<i64>; for (int y = max(-R, int(x - r)); y <= min(R, int(x + l)); y++) m = min(m, g[y + R]);
          f[x + R] = m;
        }
      } else {
        int x = rnd(-Q, Q); CHECK(st.get_val(x) == f[x + R], << "t=" << t << " x=" << x);
      }
      CHECK(st.mn == *min_element(begin(f) + R - Q, begin(f) + R + Q + 1), << "t=" << t);
    }
  }
  return report();
}
