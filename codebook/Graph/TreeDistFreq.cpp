// r[d] = #pairs at distance d in O(n log n); conv must
// be exact (MulAnyMod). Long paths v_0..v_{L-1}, E_i =
// 1 + x sum_{light c} D_c, D = sum x^i E_i (subtree)
using V = vec<i64>;
V tree_dist_freq(const vec<vec<int>> &g) {
  int n = size(g); vec<int> o{0}, pa(n, -1), h(n, 1),
      hv(n, -1); V r(n + 1); vec<V> D(n);
  for (int k = 0; k < ssize(o); k++)
    for (int v : g[o[k]])
      if (v != pa[o[k]]) pa[v] = o[k], o.push_back(v);
  for (int k = n; --k; ) if (int v = o[k], p = pa[v];
      h[v] >= h[p]) h[p] = h[v] + 1, hv[p] = v;
  auto upd = [&](const V &q, int s, int c) {
    for (int t = max(s, 0); t < ssize(q); t++)
      if (t - s <= n) r[t - s] += c * q[t]; };
  for (int k = n; k--; ) {
    int hd = o[k]; vec<int> ch;
    if (~pa[hd] && hv[pa[hd]] == hd) continue;
    for (int v = hd; ~v; v = hv[v]) ch.push_back(v);
    int L = size(ch); vec<V> E(L, V{1});
    V F(L), B(2 * L);
    for (int i = 0; i < L; i++) {
      for (int v = ch[i]; int c : g[v])
        if (c != pa[v] && c != hv[v]) {
          E[i].resize(max(size(E[i]), size(D[c]) + 1));
          for (int t = 0; t < ssize(D[c]); t++)
            E[i][t + 1] += D[c][t];
          upd(conv(D[c], D[c]), -2, -1);
          V().swap(D[c]);
        }
      for (int t = 0; t < ssize(E[i]); t++)
        F[i + t] += E[i][t], B[L-1-i + t] += E[i][t];
    }
    upd(conv(F, B), L - 1, 2);
    // A = 2 sum_{j done} x^-|i-j| E_j: Fenwick per key
    // t + j (j < i), t - j + 2L (j > i); - (A+E_i) E_i
    vec<vec<int>> P(3 * L); vec<V> T(3 * L);
    auto key = [&](int t, int j) {
      return array{t + j, t - j + 2 * L}; };
    for (int j = 0; j < L; j++)
      for (int t = 0; t < ssize(E[j]); t++)
        for (int x : key(t, j)) P[x].push_back(j);
    for (int x = 0; x < 3 * L; x++)
      T[x].resize(size(P[x]));
    auto pre = [&](int x, int i) { // sum over j < i
      i64 z = 0; int p = ranges::lower_bound(P[x], i)
          - P[x].begin();
      for (; p; p -= p & -p) z += T[x][p - 1];
      return z; };
    vec<int> io(L); iota(ALL(io), 0);
    ranges::sort(io, {}, [&](int i) {
      return pair(size(E[i]), i); });
    for (int i : io) {
      int d = ssize(E[i]) - 1; V A(2 * d + 1);
      for (int a = -d; a < d; a++) {
        int x = a + i, y = a - i + 2 * L;
        A[a + d] = 2 * ((x >= 0 ? pre(x, i) : 0) +
            pre(y, L) - pre(y, i + 1));
      }
      for (int t = 0; t <= d; t++) {
        A[d + t] += E[i][t];
        for (int x : key(t, i)) {
          int p = ranges::lower_bound(P[x], i)
              - P[x].begin() + 1;
          for (; p <= ssize(T[x]); p += p & -p)
            T[x][p - 1] += E[i][t];
        }
      }
      upd(conv(A, E[i]), d, -1);
    }
    D[hd] = std::move(F);
  }
  for (auto &x : r) x /= 2;
  return r;
}
