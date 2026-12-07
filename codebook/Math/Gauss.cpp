auto gauss(vec<vec<int>> a, vec<int> b) {
  // solve ax = b; float: max |a| pivot, eps zero test
  int n = size(a), m = size(a[0]), rk = 0;
  vec<int> depv, free(m, true);
  for (int i = 0; i < m; i++) {
    int p = rk;
    while (p < n && !a[p][i]) p++;
    if (p == n) continue;
    swap(a[p], a[rk]), swap(b[p], b[rk]);
    int inv = Pow(a[rk][i], mod - 2);
    for (int k = i; k < m; k++)
      a[rk][k] = mul(a[rk][k], inv);
    b[rk] = mul(b[rk], inv);
    for (int j = 0; j < n; j++)
      if (int x = a[j][i]; j ^ rk && x) {
        for (int k = i; k < m; k++) // a[rk][<i] = 0
          a[j][k] = sub(a[j][k], mul(x, a[rk][k]));
        b[j] = sub(b[j], mul(x, b[rk]));
      }
    depv.push_back(i), free[i] = false, rk++;
  }
  vec<int> x; vec<vec<int>> h;
  for (int i = rk; i < n; i++) if (b[i] != 0)
    return make_pair(x, h); // not consistent
  x.resize(m);
  for (int i = 0; i < rk; i++) x[depv[i]] = b[i];
  for (int i = 0; i < m; i++) if (free[i]) {
    h.emplace_back(m), h.back()[i] = 1;
    for (int j = 0; j < rk; j++)
      h.back()[depv[j]] = sub(0, a[j][i]);
  }
  return make_pair(x, h); // solution = x + span(h[i])
}