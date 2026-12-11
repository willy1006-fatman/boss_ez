// verify: tree/frequency_table_of_tree_distance
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
#include "../stress/build/Poly_full.cpp" // Poly with its subsection members (stress/gen.sh)
#include "../codebook/Polynomial/MulAnyMod.cpp"
#include "../codebook/Graph/CentroidDecomp.cpp"
#include "../codebook/Math/Extgcd.cpp"
#include "../codebook/Math/CRT.cpp"
// ordered pairs at distance k = sum_c (A_c * A_c)[k] - (B_c * B_c)[k], A_c: depths in c's component,
// B_c: distances to pa[c]; counts < 4e10 recovered by MulAnyMod mod 2 primes + CRT
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; CD cd; cd.init(n);
  for (int i = 1, a, b; i < n; i++) cin >> a >> b, cd.add_edge(a, b);
  cd.build(); vec<vec<int>> A(n), B(n);
  auto add = [](vec<int> &v, int d) { if (ssize(v) <= d) v.resize(d + 1); v[d]++; };
  for (int v = 0; v < n; v++) for (int c = v; c != -1; c = cd.pa[c]) {
    add(A[c], cd.dis[v][cd.dep[c]]); if (cd.pa[c] != -1) add(B[c], cd.dis[v][cd.dep[c] - 1]); }
  const int m1 = 200003, m2 = 200009; vec<i64> r1(n), r2(n);
  for (int c = 0; c < n; c++) for (int s : {1, -1}) { auto &a = s > 0 ? A[c] : B[c]; if (a.empty()) continue;
    for (auto [m, r] : {pair{m1, &r1}, pair{m2, &r2}}) { auto x = MulAnyMod(a, a, m);
      for (int k = 0; k < min<int>(ssize(x), n); k++) (*r)[k] = ((*r)[k] + s * x[k] + m) % m; } }
  for (int k = 1; k < n; k++) cout << CRT(r1[k], m1, r2[k], m2).first / 2 << " \n"[k == n - 1]; }
