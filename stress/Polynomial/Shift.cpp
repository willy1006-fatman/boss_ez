#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
#include "../build/Poly_full.cpp"
#include "ph.h"
int main() {
  for (int t = 0; t < 500; t++) {
    P p = rpoly(rnd(0, 50)); M c = rnd(0, 998244352);
    P s = p.TaylorShift(c), w(size(p)); // p(x + c) by Horner
    for (int i = ssize(p); i--; ) {
      P nw(size(p)); // w = w * (x + c) + p[i]
      for (int j = 0; j < ssize(p); j++) { if (j + 1 < ssize(p)) nw[j + 1] += w[j]; nw[j] += w[j] * c; }
      nw[0] += p[i], w = nw;
    }
    CHECK(s == w, << "t=" << t);
    int n = rnd(1, 40), m = rnd(1, 40); P f = rpoly(n); // values of f at 0..n-1
    P vals(n); for (int i = 0; i < n; i++) vals[i] = horner(f, i);
    i64 c2 = t % 2 ? rnd(0, 100) : rnd(0, 998244352 - 100);
    P got = SampleShift(vals, M(c2), m);
    for (int i = 0; i < m; i++) CHECK(got[i] == horner(f, M(c2 + i)), << "t=" << t);
  }
  return report();
}
