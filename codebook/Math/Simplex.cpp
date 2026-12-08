// max c^T x s.t. Ax <= b, x >= 0 (KACTL); returns
// -inf if infeasible, inf if unbounded; x: optimum
using T = long double;
const T eps = 1e-9, inf = 1 / .0;
struct LP {
  int m, n; vec<int> N, B; vec<vec<T>> D;
  LP(const vec<vec<T>> &A, const vec<T> &b,
      const vec<T> &c) : m(size(b)), n(size(c)),
      N(n + 1), B(m), D(m + 2, vec<T>(n + 2)) {
    for (int i = 0; i < m; i++)
      D[i] = A[i], D[i].insert(end(D[i]), {-1, b[i]});
    for (int j = 0; j < n; j++) D[m][j] = -c[j];
    iota(ALL(N), 0), iota(ALL(B), n);
    N[n] = -1, D[m + 1][n] = 1;
  }
  int pick(auto &X, int ban) { // argmin, ties by N
    int s = -1;
    for (int j = 0; j <= n; j++)
      if (N[j] != ban && (s < 0 || pair(X[j], N[j]) <
          pair(X[s], N[s]))) s = j;
    return s;
  }
  void pivot(int r, int s) {
    T v = 1 / D[r][s];
    for (int i = 0; i < m + 2; i++)
      if (i != r && abs(D[i][s]) > eps) {
        T k = D[i][s] * v;
        for (int j = 0; j < n + 2; j++)
          D[i][j] -= D[r][j] * k;
        D[i][s] = D[r][s] * k;
      }
    for (int j = 0; j < n + 2; j++) D[r][j] *= v;
    for (int i = 0; i < m + 2; i++) D[i][s] *= -v;
    D[r][s] = v, swap(B[r], N[s]);
  }
  bool simplex(int ph) {
    for (int x = m + ph - 1;;) {
      int s = pick(D[x], -ph), r = -1;
      if (D[x][s] >= -eps) return true;
      auto R = [&](int i) {
        return pair(D[i][n + 1] / D[i][s], B[i]); };
      for (int i = 0; i < m; i++)
        if (D[i][s] > eps && (r < 0 || R(i) < R(r)))
          r = i;
      if (r < 0) return false;
      pivot(r, s);
    }
  }
  T solve(vec<T> &x) {
    int r = 0;
    for (int i = 1; i < m; i++)
      if (D[i][n + 1] < D[r][n + 1]) r = i;
    if (D[r][n + 1] < -eps) {
      pivot(r, n);
      if (!simplex(2) || D[m + 1][n + 1] < -eps)
        return -inf;
      for (int i = 0; i < m; i++)
        if (B[i] == -1) pivot(i, pick(D[i], -2));
    }
    bool ok = simplex(1); x.assign(n, 0);
    for (int i = 0; i < m; i++)
      if (B[i] < n) x[B[i]] = D[i][n + 1];
    return ok ? D[m][n + 1] : inf;
  }
};
