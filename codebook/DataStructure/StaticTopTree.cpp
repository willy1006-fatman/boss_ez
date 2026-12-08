// ABC351G editorial ops as lambdas: add_vertex(Point,
// v, rev), compress(up, down), add_edge(Path),
// rake(Point, Point), e: rake identity (vertex(v) =
// add_vertex(e, v)); rev = 1: hole on par[v] side;
// edges -> subdivided vertices; recursion depth O(n)
template <class AV, class CP, class AE, class RK,
    class Po> struct STT {
  AV add_vertex; CP compress; AE add_edge; RK rake;
  Po e; using Pa = decltype(add_vertex(e, 0, 0));
  STT(AV a, CP c, AE d, RK r, Po x) : add_vertex(a),
      compress(c), add_edge(d), rake(r), e(x) {}
  vec<int> par, pa, lc, rc, t, vid, id, W;
  vec<Pa> F, B; vec<Po> P; // t: order of ops above
  void pull(int k) {
    int l = lc[k], r = rc[k], v = vid[k];
    if (t[k] == 1) F[k] = compress(F[l], F[r]),
        B[k] = compress(B[r], B[l]);
    else if (t[k] == 2) P[k] = add_edge(F[l]);
    else if (t[k] == 3) P[k] = rake(P[l], P[r]);
    else for (int d : {0, 1})
      (d ? B : F)[k] = add_vertex(~l ? P[l] : e, v, d);
  }
  int node(int ty, int v, int l = -1, int r = -1) {
    int k = size(pa), w = !ty;
    for (int c : {l, r}) if (~c) pa[c] = k, w += W[c];
    pa.push_back(-1), lc.push_back(l), rc.push_back(r);
    t.push_back(ty), vid.push_back(v), W.push_back(w);
    F.resize(k + 1), B.resize(k + 1), P.resize(k + 1);
    return pull(k), k;
  }
  void init(const vec<vec<int>> &g, int root) {
    int n = size(g); vec<int> sz(n + 1); par = id = sz;
    auto sp = [&](auto &f, auto &&a, int ty, int l = 0,
        int r = 0) -> int { // a: deepest first
      if (r = r ? r : size(a); r - l == 1) return a[l];
      int s = 0, w = W[a[l]], k = l + 1;
      for (int i = l; i < r; i++) s += W[a[i]];
      while (k < r - 1 && 2 * (w + W[a[k]]) <= s)
        w += W[a[k++]];
      return node(ty, -1, f(f, a, ty, k, r),
          f(f, a, ty, l, k));
    };
    auto dfs = [&](auto &f, int u, int p) -> vec<int> {
      vec<int> a, b; int q = n; sz[u] = 1, par[u] = p;
      for (int v : g[u]) if (v != p) {
        auto c = f(f, v, u); sz[u] += sz[v];
        if (sz[v] > sz[q]) swap(a, c), swap(q, v);
        if (v < n)
          b.push_back(node(2, -1, sp(sp, c, 1)));
      }
      int x = size(b) ? sp(sp, b, 3) : -1;
      a.push_back(id[u] = node(0, u, x));
      return a;
    };
    sp(sp, dfs(dfs, root, -1), 1); // root: last node
  }
  void update(int v) {
    for (int k = id[v]; k >= 0; k = pa[k]) pull(k);
  }
  Po all() { return add_edge(F.back()); }
  Po query(int r) {
    Po p = e; optional<Pa> L, U, O;
    auto C = [&](auto &o, Pa x) {
      o = o ? compress(*o, x) : x; };
    int i = id[r], z = r; if (~lc[i]) p = P[lc[i]];
    auto fin = [&]() {
      if (L) p = rake(p, add_edge(*L));
      Pa R = add_vertex(p, z, 1);
      C(O, U ? compress(R, *U) : R), p = e, L = U = {};
    };
    for (int k; (k = pa[i]) >= 0; i = k) {
      int l = lc[k], q = rc[k];
      if (!t[k]) z = vid[k];
      else if (t[k] == 1)
        i == l ? C(L, F[q]) : C(U, B[l]);
      else if (t[k] == 2) fin();
      else p = rake(p, P[l ^ q ^ i]);
    }
    return fin(), add_edge(*O);
  }
};
