// verify: tree/point_set_tree_path_composite_sum
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/StaticTopTree.cpp"
// edge e -> vertex n + e; Point = (sum of P, #original vertices); Path = hole (S, C) -> (b S + c C + s, C + k)
constexpr u64 M = 998244353;
struct Po { u64 s, k; };
struct Pa { u64 b, c, s, k; };
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, q; cin >> n >> q;
  int N = 2 * n - 1; vec<u64> A(N), B(N), Cc(N); vec<vec<int>> g(N);
  for (int i = 0; i < n; i++) cin >> A[i];
  for (int i = 0, u, v; i < n - 1; i++) cin >> u >> v >> B[n + i] >> Cc[n + i],
    g[u].push_back(n + i), g[n + i].push_back(u), g[v].push_back(n + i), g[n + i].push_back(v);
  auto av = [&](Po p, int v, int) -> Pa {
    if (v < n) return {1, 0, (p.s + A[v]) % M, p.k + 1};
    return {B[v], Cc[v], (B[v] * p.s + Cc[v] * p.k) % M, p.k}; };
  auto cp = [](const Pa &u, const Pa &d) -> Pa {
    return {u.b * d.b % M, (u.b * d.c + u.c) % M, (u.b * d.s + u.c * (d.k % M) + u.s) % M, u.k + d.k}; };
  auto ae = [](const Pa &f) -> Po { return {f.s, f.k}; };
  auto rk = [](Po a, Po b) -> Po { return {(a.s + b.s) % M, a.k + b.k}; };
  STT stt(av, cp, ae, rk, Po{0, 0}); stt.init(g, 0);
  for (int t; q--; ) { cin >> t;
    if (t == 0) { int w; u64 x; cin >> w >> x; A[w] = x; stt.update(w); }
    else { int e; u64 y, z; cin >> e >> y >> z; B[n + e] = y, Cc[n + e] = z; stt.update(n + e); }
    int r; cin >> r; cout << stt.query(r).s << '\n'; } }
