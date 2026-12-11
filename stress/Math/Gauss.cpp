#include "../common.h"
#include "../../codebook/Math/ModInt.cpp"
#include "../../codebook/Math/Gauss.cpp"
template <int P> void test(int T) {
  using M = Mint<P>;
  for (int t = 0; t < T; t++) {
    int n = rnd(1, 4), m = rnd(1, 4);
    vec<vec<M>> a(n, vec<M>(m)); vec<M> b(n);
    for (auto& r : a) for (auto& x : r) x = rnd(0, P - 1) * (rnd(0, 2) > 0);
    for (auto& x : b) x = rnd(0, P - 1) * (rnd(0, 1));
    auto [x, h, det] = gauss(a, b);
    auto apply = [&](const vec<M>& v) {
      vec<M> r(n);
      for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) r[i] += a[i][j] * v[j];
      return r;
    };
    int cnt = 0, tot = 1; // brute: count solutions over GF(P)
    for (int k = 0; k < m; k++) tot *= P;
    for (int c = 0; c < tot; c++) {
      vec<M> v(m);
      for (int k = 0, z = c; k < m; k++, z /= P) v[k] = z % P;
      cnt += apply(v) == b;
    }
    CHECK((cnt > 0) == !x.empty(), << "t=" << t);
    if (!x.empty()) {
      CHECK(apply(x) == b);
      int sz = 1;
      for (auto& v : h) CHECK(apply(v) == vec<M>(n)), sz *= P;
      CHECK(sz == cnt, << "t=" << t); // h is a basis of the kernel
    }
    if (n == m) { // det by permutation expansion
      vec<int> p(n); iota(ALL(p), 0); M d = 0;
      do {
        M s = 1; int inv = 0;
        for (int i = 0; i < n; i++) { s *= a[i][p[i]]; for (int j = i + 1; j < n; j++) inv += p[i] > p[j]; }
        d += inv % 2 ? -s : s;
      } while (next_permutation(ALL(p)));
      CHECK(det == d, << "t=" << t);
    }
  }
}
int main() { test<2>(3000); test<3>(3000); test<5>(2000); test<7>(1000); return report(); }
