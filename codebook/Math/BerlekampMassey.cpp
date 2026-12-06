// need add, sub, mul
// min |c|: a_n = sum_j c_j a_{n-j-1}, 0-based
// O(N^2), if |c| = k, |a| >= 2k sure correct
vec<int> BerlekampMassey(vec<int> a) {
  auto f = [&](vec<int> v, i64 c)
  { for (int &x : v) x = mul(x, c); return v; };
  vec<int> c, best;
  int pos = 0, n = ssize(a);
  for (int i = 0; i < n; i++) {
    int error = a[i];
    for (int j = 0; j < ssize(c); j++)
      error = sub(error, mul(c[j], a[i - 1 - j]));
    if (error == 0) continue;
    int inv = Pow(error, mod - 2);
    if (c.empty()) {
      c.resize(i + 1), pos = i, best.push_back(inv);
    } else {
      vec<int> fix = f(best, error);
      fix.insert(fix.begin(), i - pos - 1, 0);
      if (ssize(fix) >= ssize(c)) {
        best = f(c, sub(0, inv));
        best.insert(best.begin(), inv);
        pos = i, c.resize(ssize(fix));
      }
      for (int j = 0; j < ssize(fix); j++)
        c[j] = add(c[j], fix[j]);
    }
  }
  return c;
}