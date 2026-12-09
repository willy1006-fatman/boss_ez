template <class T> // field, e.g. Mint
auto gauss(vec<vec<T>> a, vec<T> b) {
  // solve ax = b; float: max |a| pivot, eps zero test
  int n = size(a), m = size(a[0]), rk = 0; T det = 1;
  vec<int> piv(m, -1); // piv[i]: pivot row of col i
  for (int i = 0; i < n; i++) a[i].push_back(b[i]);
  for (int i = 0; i < m && rk < n; i++) {
    int p = rk; while (p < n && a[p][i] == 0) p++;
    if (p == n) continue;
    if (p != rk) swap(a[p], a[rk]), det = -det;
    det *= a[rk][i]; const T inv = T(1) / a[rk][i];
    for (int k = i; k <= m; k++) a[rk][k] *= inv;
    for (int j = 0; j < n; j++) // det only: j > rk
      if (T x = a[j][i]; j != rk && x != 0)
        for (int k = i; k <= m; k++) // a[rk][<i] = 0
          a[j][k] -= x * a[rk][k];
    piv[i] = rk++;
  }
  if (rk < n) det = 0; // det(a) valid when n == m
  vec<T> x(m); vec<vec<T>> h;
  for (int i = rk; i < n; i++) if (a[i][m] != 0)
    return tuple(vec<T>(), h, det); // not consistent
  for (int i = 0; i < m; i++) if (piv[i] < 0) {
    h.emplace_back(m), h.back()[i] = 1;
    for (int j = 0; j < m; j++)
      if (piv[j] >= 0) h.back()[j] = -a[piv[j]][i];
  } else x[i] = a[piv[i]][m];
  return tuple(x, h, det); // solution = x + span(h)
}
