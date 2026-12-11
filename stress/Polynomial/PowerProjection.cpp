#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
#include "../build/Poly_full.cpp"
#include "ph.h"
int main() {
  for (int t = 0; t < 300; t++) {
    int s = rnd(1, 40), m = rnd(0, 40);
    P w = rpoly(s), g = rpoly(s); if (t % 2) g[0] = 0;
    auto r = PowProj(w, g, m); P gk = Pre(P{1}, s);
    CHECK(ssize(r) == m);
    for (int k = 0; k < m; k++, gk = naive(gk, g, s)) {
      M v = 0; for (int i = 0; i < s; i++) v += w[i] * gk[i];
      CHECK(r[k] == v, << "t=" << t << " k=" << k);
    }
    P f = rpoly(rnd(1, 40)), h = rpoly(rnd(1, 40)); h[0] = t % 3 ? 0 : h[0];
    P want(size(h)); // f(h) mod x^size(h), Horner
    for (int i = ssize(f); i--; ) { want = naive(want, h, size(h)); want.resize(size(h)); want[0] += f[i]; }
    CHECK(Compose(f, h) == want, << "t=" << t);
    P u = rpoly(rnd(2, 40)); u[0] = 0; if (u[1] == 0) u[1] = 1;
    P iv = u.CompInv(), id(size(u)); if (ssize(u) > 1) id[1] = 1;
    CHECK(Compose(u, iv) == id, << "t=" << t);
  }
  return report();
}
