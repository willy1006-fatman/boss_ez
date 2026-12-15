// permutation of [0,n), n > 0; [l,r), {root, tree}
// d = +/-1: increasing/decreasing, 0: prime or leaf
struct Interval { int l, r, d; vec<int> ch; };
auto permutation_tree(const vec<int> &a) {
  struct Block { int k, lo, hi; };
  int n = size(a), m = 0;
  vec<Block> b(n + 1); vec<Interval> t(n);
  vec<int> len(n + 2), s;
  for (int i = 0; i < n; i++) {
    int u = i, x = a[i] + 1, lo = x, hi = x;
    int L = x - len[x - 1], R = x + len[x + 1];
    len[L] = len[R] = R - L + 1;
    t[i] = {i, i + 1, 0, {}};
    Block p{int(size(s)), x, x};
    while (m) {
      auto &q = b[m];
      q.lo = lo = min(lo, q.lo);
      q.hi = hi = max(hi, q.hi);
      if (lo < L || hi > R) break;
      m--;
      int v = s[q.k], l = t[v].l;
      if (hi - lo != i - l) continue;
      int d = p.k == q.k + 1 ?
          (a[i] > a[l] ? 1 : -1) : 0;
      if (!d || t[v].d != d) {
        v = size(t);
        t.push_back({l, i, d,
            {begin(s) + q.k, end(s)}});
      }
      t[v].ch.push_back(u), t[v].r = i + 1;
      s.resize(q.k), u = v, p = q;
    }
    b[++m] = p, s.push_back(u);
  }
  return pair{s.back(), std::move(t)};
}
