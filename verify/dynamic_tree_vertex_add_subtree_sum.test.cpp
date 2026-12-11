// verify: tree/dynamic_tree_vertex_add_subtree_sum
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/LinkCutTree.cpp"
struct Sum { using value_type = i64; static i64 unit() { return 0; } static i64 op(i64 a, i64 b) { return a + b; } static i64 weight(i64 x) { return x; } };
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, q; cin >> n >> q; LCT<Sum> lc(n); vec<i64> a(n);
  for (int i = 0; i < n; i++) cin >> a[i], lc.set_vertex(i, a[i]);
  for (int i = 1, u, v; i < n; i++) cin >> u >> v, lc.link(u, v);
  for (int t; q--; ) { cin >> t;
    if (t == 0) { int u, v, w, x; cin >> u >> v >> w >> x; lc.cut(u, v), lc.link(w, x); }
    else if (t == 1) { int p; i64 x; cin >> p >> x; lc.set_vertex(p, a[p] += x); }
    else { int v, p; cin >> v >> p; cout << lc.subtree_sum(p, v) << '\n'; } } }
