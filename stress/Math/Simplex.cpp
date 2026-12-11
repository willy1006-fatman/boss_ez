#include "../common.h"
#include "../../codebook/Math/Simplex.cpp"
// brute: best vertex of {Ax <= b, x >= 0, x <= BIG}
pair<bool, T> brute(const vec<vec<T>>& A, const vec<T>& b, const vec<T>& c, T BIG) {
  int n = size(c);
  vec<vec<T>> R(A); vec<T> rb(b);
  for (int j = 0; j < n; j++) {
    vec<T> e(n); e[j] = -1; R.push_back(e), rb.push_back(0);
    e[j] = 1; R.push_back(e), rb.push_back(BIG);
  }
  bool any = false; T best = -1e300; int K = size(R);
  for (int mask = 0; mask < 1 << K; mask++) if (popcount(unsigned(mask)) == n) {
    vec<vec<T>> M; for (int i = 0; i < K; i++) if (mask >> i & 1) { M.push_back(R[i]); M.back().push_back(rb[i]); }
    bool sing = false;
    for (int col = 0; col < n && !sing; col++) {
      int p = col;
      for (int r = col; r < n; r++) if (fabsl(M[r][col]) > fabsl(M[p][col])) p = r;
      if (fabsl(M[p][col]) < 1e-9) { sing = true; break; }
      swap(M[p], M[col]);
      for (int r = 0; r < n; r++) if (r != col) {
        T f = M[r][col] / M[col][col];
        for (int k = col; k <= n; k++) M[r][k] -= f * M[col][k];
      }
    }
    if (sing) continue;
    vec<T> x(n); for (int j = 0; j < n; j++) x[j] = M[j][n] / M[j][j];
    bool ok = true;
    for (int i = 0; i < K && ok; i++) { T s = 0; for (int j = 0; j < n; j++) s += R[i][j] * x[j]; ok = s <= rb[i] + 1e-6; }
    if (!ok) continue;
    T v = 0; for (int j = 0; j < n; j++) v += c[j] * x[j];
    any = true, best = max(best, v);
  }
  return {any, best};
}
int main() {
  int cnt[3]{};
  for (int it = 0; it < 3000; it++) {
    int m = rnd(1, 4), n = rnd(1, 3), R = it % 3 ? 5 : 2;
    vec<vec<T>> A(m, vec<T>(n)); vec<T> b(m), c(n);
    for (auto& r : A) for (auto& x : r) x = rnd(-R, R);
    for (auto& x : b) x = rnd(it % 4 ? 0 : -R, 3 * R);
    for (auto& x : c) x = rnd(-R, R);
    vec<T> x; T v = LP(A, b, c).solve(x);
    auto [f1, v1] = brute(A, b, c, 1e4);
    auto [f2, v2] = brute(A, b, c, 2e4);
    if (!f1) { CHECK(v == -inf, << "it=" << it); cnt[1]++; continue; }
    if (fabsl(v2 - v1) > 1e-6) { CHECK(v == inf, << "it=" << it); cnt[2]++; continue; }
    cnt[0]++;
    CHECK(fabsl(v - v1) < 1e-6, << "it=" << it << ' ' << double(v) << ' ' << double(v1));
    T cx = 0;
    for (int j = 0; j < n; j++) cx += c[j] * x[j], CHECK(x[j] > -1e-7);
    CHECK(fabsl(cx - v) < 1e-6);
    for (int i = 0; i < m; i++) { T s = 0; for (int j = 0; j < n; j++) s += A[i][j] * x[j]; CHECK(s <= b[i] + 1e-6); }
  }
  CHECK(cnt[0] > 100 && cnt[1] > 100 && cnt[2] > 100, << cnt[0] << ' ' << cnt[1] << ' ' << cnt[2]);
  return report();
}
