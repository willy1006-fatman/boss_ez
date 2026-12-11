#include "../common.h"
#include "../../codebook/Else/CycTsearch.cpp"
// strictly decreasing then strictly increasing, cyclically shifted; pred(a, b) = f[a] < f[b]
int main() {
  for (int t = 0; t < 50000; t++) {
    int n = rnd(1, t < 25000 ? 8 : 1000), k = rnd(0, n - 1);
    set<int> vals; while (ssize(vals) < n) vals.insert(rnd(0, 3 * n));
    vec<int> v(ALL(vals)), f(n); // pick which go left of the min
    int mn = v[0]; vec<int> L, R; for (int i = 1; i < n; i++) (rnd(0, 1) ? L : R).push_back(v[i]);
    ranges::reverse(L); vec<int> u = L; u.push_back(mn); u.insert(end(u), ALL(R));
    for (int i = 0; i < n; i++) f[(i + k) % n] = u[i];
    int r = cyc_tsearch(n, [&](int a, int b) { CHECK(0 <= a && a < n && 0 <= b && b < n); return f[a] < f[b]; });
    CHECK(0 <= r && r < n && f[r] == mn, << "t=" << t << " n=" << n);
  }
  return report();
}
