// verify: other/kth_term_of_linearly_recurrent_sequence
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
#include "../stress/build/Poly_full.cpp" // Poly with its subsection members (stress/gen.sh)
using M = Mint<998244353>; using P = Poly<M>;
void out(const P& p) { for (int i = 0; i < ssize(p); i++) cout << p[i] << " \n"[i + 1 == ssize(p)]; if (p.empty()) cout << "\n"; }
int main() { cin.tie(nullptr)->sync_with_stdio(false); int d; i64 k; cin >> d >> k; P a(d), c(d); for (auto& x : a) cin >> x; for (auto& x : c) cin >> x;
  cout << LinearRec(a, c, k) << '\n'; }
