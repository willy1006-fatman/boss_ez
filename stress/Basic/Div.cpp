#include "../common.h"
#include "../build/Div_code.cpp"
// floor / ceil for b > 0, and the four rewrite rules listed under the code
int main() {
  auto chk = [](i64 a, i64 b) {
    i128 f = a / b; if (i128(f) * b > a) f--; // exact floor via i128
    while (f * b > a) f--; while ((f + 1) * b <= a) f++;
    i128 c = f + (f * b != a);
    CHECK(floor(a, b) == f && ceil(a, b) == c, << a << ' ' << b);
    i128 F = floor(a, b), C = ceil(a, b); // rules in i128 to avoid +-1 overflow
    for (i128 x : {f - 1, f, f + 1, c - 1, c, c + 1}) {
      i128 xb = x * b; // a / b vs x as rationals, b > 0
      CHECK((a < xb) == (F + 1 <= x));
      CHECK((a <= xb) == (C <= x));
      CHECK((xb < a) == (x <= C - 1));
      CHECK((xb <= a) == (x <= F));
    }
  };
  for (i64 a = -60; a <= 60; a++) for (i64 b = 1; b <= 20; b++) chk(a, b);
  for (int t = 0; t < 200000; t++) {
    i64 b = rnd(1, t % 2 ? 1000 : infty<i64>), a = rnd(-infty<i64>, infty<i64>);
    chk(a, b);
  }
  chk(LLONG_MIN + 1, 1), chk(LLONG_MAX, 1), chk(LLONG_MIN + 1, LLONG_MAX), chk(LLONG_MAX, 2);
  return report();
}
