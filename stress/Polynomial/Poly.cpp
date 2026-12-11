#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/QuadraticResidue.cpp"
#include "../../codebook/Polynomial/Poly.cpp"
#include "ph.h"
int main() {
  for (int t = 0; t < 400; t++) {
    int n = rnd(1, 70), m = rnd(1, 70);
    P a = rpoly(n), b = rpoly(m);
    CHECK(Mul(a, b) == naive(a, b));
    int bd = rnd(1, n + m); CHECK(Mul(a, b, bd) == naive(a, b, bd));
    if (a[0] == 0) a[0] = 1;
    CHECK(Mul(a, a.Inv(), n) == Pre(P{1}, n)); // inverse
    P l = a * (M(1) / a[0]); // log / exp round trip, p[0] = 1
    auto L = l.Log(); CHECK(L[0] == 0 && ssize(L) == n);
    // L' = l' / l  <=>  L' * l = l'
    CHECK(Mul(L.Derivative(), l, n - 1) == Pre(l.Derivative(), n - 1));
    CHECK(L.Exp() == l);
    P q = rpoly(n); q[0] = 0; // exp: naive recurrence e' = q' e
    P e(n); e[0] = 1;
    for (int i = 1; i < n; i++) {
      for (int j = 1; j <= i; j++) e[i] += q[j] * j * e[i - j];
      e[i] /= i;
    }
    CHECK(q.Exp() == e);
    // pow with leading zeros and huge k
    P z = rpoly(n); for (int i = 0, k = rnd(0, 3); i < min(k, n); i++) z[i] = 0;
    i64 k = t % 3 ? rnd(0, 10) : rnd(0, 1e18);
    P want = Pre(P{1}, n), base = z; // binary power with truncation
    int lead = 0; while (lead < n && z[lead] == 0) lead++;
    if (k > 0 && (lead == n || (lead > 0 && (k >= n || k * lead >= n)))) want = P(n);
    else for (i64 e2 = k; e2; e2 /= 2, base = naive(base, base, n)) if (e2 & 1) want = naive(want, base, n);
    CHECK(z.Pow(k) == want, << "t=" << t << " k=" << k);
    // sqrt: square of random series (with even shift) has a root
    P s = rpoly(n); int sh = 2 * rnd(0, 2); for (int i = 0; i < min(sh, n); i++) s[i] = 0;
    P s2 = naive(s, s, n), u = Pre(s2, n);
    auto r = u.Sqrt();
    CHECK(r.has_value() && naive(*r, *r, n) == u, << "t=" << t);
    // 4 is a QR, so only the "M odd" check rejects 4x
    P odd(n); if (n > 1) { odd[1] = 4; CHECK(!odd.Sqrt()); }
    // MulT and DivMod
    int k2 = rnd(1, n);
    P mt = MulT(a, b, k2), mw(k2);
    for (int i = 0; i < k2; i++) for (int j = 0; j < m; j++) if (i + j < n) mw[i] += a[i + j] * b[j];
    CHECK(mt == mw);
    P bb = rpoly(rnd(1, 40)); if (bb.back() == 0) bb.back() = 1;
    auto [qq, rr] = DivMod(a, bb);
    CHECK(ssize(qq) == max<i64>(0, n - ssize(bb) + 1) && ssize(rr) == ssize(bb) - 1);
    P back = naive(bb, qq); back.resize(max(ssize(back), ssize(rr)));
    for (int i = 0; i < ssize(rr); i++) back[i] += rr[i];
    back.resize(n); CHECK(back == a, << "t=" << t);
  }
  return report();
}
