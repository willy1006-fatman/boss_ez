#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
#include "../build/Poly_full.cpp"
#include "ph.h"
int main() {
  for (int t = 0; t < 300; t++) {
    P f = rpoly(rnd(0, 60)), x = rpoly(rnd(0, 60));
    auto y = f.Eval(x);
    CHECK(ssize(y) == ssize(x));
    for (int i = 0; i < ssize(x); i++) CHECK(y[i] == horner(f, x[i]), << "t=" << t);
    int n = rnd(1, 60); set<unsigned> used; P xs, ys;
    while (ssize(xs) < n) if (unsigned v = rnd(0, 998244352); used.insert(v).second) xs.push_back(v);
    ys = rpoly(n);
    P g = Interpolate(xs, ys);
    CHECK(ssize(g) <= n);
    for (int i = 0; i < n; i++) CHECK(horner(g, xs[i]) == ys[i], << "t=" << t);
  }
  return report();
}
