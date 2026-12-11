// verify: tree/frequency_table_of_tree_distance
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
#include "../stress/build/Poly_full.cpp" // Poly with its subsection members (stress/gen.sh)
#include "../codebook/Polynomial/MulAnyMod.cpp"
// exact conv for TreeDistFreq: naive when short, else MulAnyMod (values < 2^31, results < 7.8e25)
vec<i64> conv(const vec<i64> &a, const vec<i64> &b) {
  if (a.empty() || b.empty()) return {};
  if (min(size(a), size(b)) <= 32) { vec<i64> r(size(a) + size(b) - 1);
    for (int i = 0; i < ssize(a); i++) for (int j = 0; j < ssize(b); j++) r[i + j] += a[i] * b[j]; return r; }
  auto r = MulAnyMod(vec<int>(ALL(a)), vec<int>(ALL(b))); return vec<i64>(ALL(r)); }
#include "../codebook/Graph/TreeDistFreq.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec<vec<int>> g(n);
  for (int i = 1, a, b; i < n; i++) cin >> a >> b, g[a].push_back(b), g[b].push_back(a);
  auto r = tree_dist_freq(g); for (int k = 1; k < n; k++) cout << r[k] << " \n"[k == n - 1]; }
