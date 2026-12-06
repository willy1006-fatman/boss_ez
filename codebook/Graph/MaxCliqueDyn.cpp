template <int N> struct MaxClique { // n <= N
  bitset<N> a[N], cs[N];
  int ans, sol[N], q, cur[N], d[N], n;
  void init(int n_) { fill_n(a, n = n_, bitset<N>()); }
  void add_edge(int u, int v) {
    a[u][v] = a[v][u] = 1; }
  void dsort(vec<int> &v) { // by degree, descending
    sort(ALL(v),
        [&](int x, int y) { return d[x] > d[y]; }); }
  void csort(vec<int> &r, vec<int> &c) {
    int mx = 1, km = max(ans - q + 1, 1), t = 0,
        m = ssize(r);
    cs[1].reset(), cs[2].reset();
    for (int i = 0; i < m; i++) {
      int p = r[i], k = 1;
      while ((cs[k] & a[p]).any()) k++;
      if (k > mx) mx++, cs[mx + 1].reset();
      cs[k][p] = 1;
      if (k < km) r[t++] = p;
    }
    c.resize(m);
    if (t) c[t - 1] = 0;
    for (int k = km; k <= mx; k++)
      for (int p = cs[k]._Find_first(); p < N;
          p = cs[k]._Find_next(p))
        r[t] = p, c[t++] = k;
  }
  void dfs(vec<int> &r, vec<int> &c, int l,
      bitset<N> mask) {
    while (!r.empty()) {
      int p = r.back(); r.pop_back(), mask[p] = 0;
      if (q + c.back() <= ans) return;
      cur[q++] = p;
      vec<int> nr, nc; bitset<N> nm = mask & a[p];
      for (int i : r) if (a[p][i]) nr.push_back(i);
      if (!nr.empty()) {
        if (l < 4) {
          for (int i : nr) d[i] = (a[i] & nm).count();
          dsort(nr);
        }
        csort(nr, nc), dfs(nr, nc, l + 1, nm);
      } else if (q > ans) ans = q, copy_n(cur, q, sol);
      c.pop_back(), q--;
    }
  }
  int solve(bitset<N> mask = bitset<N>().set()) {
    vec<int> r, c; ans = q = 0; // sol[0, ans)
    for (int i = 0; i < n; i++) if (mask[i])
      r.push_back(i), d[i] = (a[i] & mask).count();
    dsort(r), csort(r, c), dfs(r, c, 1, mask);
    return ans;
  }
};
