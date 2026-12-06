// max weight matching, rows n <= cols m, T = i64
// (int overflows); missing edge = -infty<T>
// solve: {weight, match[row] = col}, {-infty, {}} if
// some row can't be matched; e-maxx, O(n^2 m)
template <class T = i64> struct KM {
  int n, m; vec<vec<T>> w;
  void init(int n_, int m_) {
    w.assign(n = n_, vec<T>(m = m_, -infty<T>)); }
  void add_edge(int u, int v, T c) {
    w[u][v] = max(w[u][v], c); }
  pair<T, vec<int>> solve() {
    vec<T> u(n + 1), v(m + 1);
    vec<int> p(m + 1), way(m + 1);
    for (int i = 1; i <= n; i++) {
      p[0] = i; int j0 = 0, j1; vec<char> used(m + 1);
      vec<T> mn(m + 1, infty<T>);
      do {
        used[j0] = 1; int i0 = p[j0]; j1 = 0;
        T d = infty<T>;
        for (int j = 1; j <= m; j++) if (!used[j]) {
          T cur = -w[i0 - 1][j - 1] - u[i0] - v[j];
          if (cur < mn[j]) mn[j] = cur, way[j] = j0;
          if (mn[j] < d) d = mn[j], j1 = j;
        }
        if (d >= infty<T> / 2) return {-infty<T>, {}};
        for (int j = 0; j <= m; j++)
          if (used[j]) u[p[j]] += d, v[j] -= d;
          else mn[j] -= d;
      } while (p[j0 = j1]);
      for (; j0; j0 = j1) p[j0] = p[j1 = way[j0]];
    }
    vec<int> match(n);
    for (int j = 1; j <= m; j++)
      if (p[j]) match[p[j] - 1] = j - 1;
    return {v[0], match};
  }
};
