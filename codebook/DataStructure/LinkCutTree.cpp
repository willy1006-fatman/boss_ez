// 0-based, null n; M: value_type unit op(l, r)
// (l then r) weight(T)->S; S{} + - += abelian, no max
// c[0] rootward, t[0] rootward->deep, vir virtual
// fold/sum(r, u): reroot r, need r, u connected
template <class M> struct LCT {
  using T = M::value_type;
  using S = decltype(M::weight(M::unit()));
  int n; vec<int> p, rev; vec<array<int, 2>> c;
  vec<T> x; vec<array<T, 2>> t; vec<S> vir, sum;
  LCT(int n_) : n(n_), p(n + 1, n), rev(n + 1),
      c(n + 1, {n, n}), x(n + 1, M::unit()),
      t(n + 1, {x[n], x[n]}), vir(n + 1),
      sum(n + 1, M::weight(x[n])) { sum[n] = S{}; }
  int dir(int u) const {
    return (u == c[p[u]][1]) - (u == c[p[u]][0]); }
  void pull(int u) {
    for (int d : {0, 1})
      t[u][d] = M::op(M::op(t[c[u][d]][d], x[u]),
          t[c[u][!d]][d]);
    sum[u] = sum[c[u][0]] + sum[c[u][1]] + vir[u] +
        M::weight(x[u]);
  }
  void flip(int u) { reverse(ALL(c[u])), rev[u] ^= 1;
    reverse(ALL(t[u])); } // u = n is harmless
  void push(int u) { if (exchange(rev[u], 0))
    for (int v : c[u]) flip(v); }
  void rot(int u) {
    int v = p[u], d = dir(u) > 0, e = dir(v);
    if (p[u] = p[v], e) c[p[u]][e > 0] = u;
    p[c[v][d] = exchange(c[u][!d], v)] = v, p[v] = u;
    sum[u] = sum[v]; t[u] = std::move(t[v]); pull(v);
  }
  void splay(int u) {
    for (push(u); dir(u); rot(u)) {
      int v = p[u], e = dir(v);
      if (e) push(p[v]);
      push(v); push(u);
      if (e) rot(dir(u) == e ? v : u);
    }
  }
  int access(int u) {
    int v = n;
    for (int y = u; y < n; v = y, y = p[y]) {
      splay(y), vir[y] += sum[c[y][1]] - sum[v];
      c[y][1] = v; pull(y);
    }
    splay(u); return v;
  }
  void make_root(int u) { access(u); flip(u); }
  void split(int u, int v) { make_root(u); access(v); }
  bool link(int u, int v) {
    if (split(u, v), u == v || p[u] < n) return false;
    p[u] = v; vir[v] += sum[u]; pull(v); return true;
  }
  bool cut(int u, int v) {
    split(u, v);
    if (c[v][0] != u || c[u][1] != n) return false;
    c[v][0] = p[u] = n; pull(v); return true;
  }
  T path_fold(int u, int v) {
    split(u, v); return t[v][0]; }
  S subtree_sum(int r, int u) {
    split(r, u); return M::weight(x[u]) + vir[u]; }
  void set_vertex(int u, const T& a) {
    access(u); x[u] = a; pull(u); }
  // optional below
  int find_root(int u) {
    for (access(u); push(u), c[u][0] < n; u = c[u][0]);
    splay(u); return u;
  }
  int lca(int u, int v) {
    access(u); return access(v); }
  bool connected(int u, int v) {
    return find_root(u) == find_root(v); }
  void build_prod(auto f) {
    vec<int> deg(n + 1);
    for (int u = 0; u < n; u++)
      ++deg[p[u]], vir[u] = {};
    for (int i = 0; i < n; i++) {
      x[i] = f(i); // rebuild when all children ready
      for (int u = i; !deg[u]--; u = p[u]) {
        push(u); pull(u);
        if (p[u] == n) break;
        if (!dir(u)) vir[p[u]] += sum[u];
      }
    }
  }
};
