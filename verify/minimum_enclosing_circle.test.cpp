// verify: geo/minimum_enclosing_circle
#include "../codebook/Basic/DefaultCode.cpp"
#define ll double
#include "../codebook/Geometry/Basic.cpp"
#undef ll
#include "../codebook/Geometry/Heart.cpp"
#include "../codebook/Geometry/Minimum_Enclosing_Circle.cpp"
// "on the circle" needs exact arithmetic: points far inside the template's circle are 0; the rest
// (candidates) get an exact i128 MEC, which is the same circle, and an exact on-circle test
struct EC { i128 nx, ny, d, R; }; // center (nx, ny) / d, R = (d * radius)^2
using IP = array<i64, 2>;
i128 dd(const EC &c, IP p) { i128 x = c.d * p[0] - c.nx, y = c.d * p[1] - c.ny; return x * x + y * y; }
EC fin(EC c, IP a) { c.R = dd(c, a); return c; }
EC c2(IP a, IP b) { return fin({a[0] + b[0], a[1] + b[1], 2, 0}, a); }
EC c3(IP a, IP b, IP c) {
  i128 bx = b[0] - a[0], by = b[1] - a[1], cx = c[0] - a[0], cy = c[1] - a[1];
  i128 B = bx * bx + by * by, C = cx * cx + cy * cy, D = 2 * (bx * cy - by * cx);
  i128 ux = cy * B - by * C, uy = bx * C - cx * B; if (D < 0) D = -D, ux = -ux, uy = -uy;
  return fin({a[0] * D + ux, a[1] * D + uy, D, 0}, a); }
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec<IP> q(n); vec<Pt> p(n);
  for (int i = 0; i < n; i++) cin >> q[i][0] >> q[i][1], p[i] = Pt(q[i][0], q[i][1]);
  Cir c = min_enclosing(p); vec<int> cand;
  for (int i = 0; i < n; i++) if (abs2(p[i] - c.o) >= c.r * c.r * (1 - 1e-6)) cand.push_back(i);
  shuffle(ALL(cand), mt19937(7122)); int k = size(cand);
  EC e{q[cand[0]][0], q[cand[0]][1], 1, 0};
  for (int i = 1; i < k; i++) if (dd(e, q[cand[i]]) > e.R) { e = c2(q[cand[i]], q[cand[0]]);
    for (int j = 0; j < i; j++) if (dd(e, q[cand[j]]) > e.R) { e = c2(q[cand[i]], q[cand[j]]);
      for (int l = 0; l < j; l++) if (dd(e, q[cand[l]]) > e.R) e = c3(q[cand[i]], q[cand[j]], q[cand[l]]); } }
  string s(n, '0'); for (int i : cand) if (dd(e, q[i]) == e.R) s[i] = '1'; cout << s << '\n'; }
