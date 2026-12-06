i64 f(int l, int r) { }
bool select(int r, int u, int v) {
  // if f(r, v) is better than f(r, u), return true
  return f(r, u) < f(r, v);
}
// For all 2x2 submatrix: (x < y => y is better than x)
// If M[1][0] < M[1][1], M[0][0] < M[0][1]
// If M[1][0] == M[1][1], M[0][0] <= M[0][1]
// M[i][ans_i] is the best value in the i-th row
vec<int> solve(vec<int> &r, vec<int> &c) {
  const int n = size(r);
  if (n == 0) return {};
  vec<int> c2;
  for (const int &i : c) {
    while (!c2.empty() && select(r[ssize(c2) - 1],
        c2.back(), i)) c2.pop_back();
    if (ssize(c2) < n) c2.push_back(i);
  }
  vec<int> r2;
  for (int i = 1; i < n; i += 2) r2.push_back(r[i]);
  const auto a2 = solve(r2, c2);
  vec<int> ans(n);
  for (int i = 0; i < ssize(a2); i++)
    ans[i * 2 + 1] = a2[i];
  int j = 0;
  for (int i = 0; i < n; i += 2) {
    ans[i] = c2[j];
    int end = i + 1 == n ? c2.back() : ans[i + 1];
    while (c2[j] != end) {
      j++;
      if (select(r[i], ans[i], c2[j])) ans[i] = c2[j];
    }
  }
  return ans;
}
vec<int> smawk(int n, int m) {
  vec<int> row(n), col(m);
  iota(ALL(row), 0), iota(ALL(col), 0);
  return solve(row, col);
}