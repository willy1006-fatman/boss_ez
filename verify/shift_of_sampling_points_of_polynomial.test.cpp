// verify: polynomial/shift_of_sampling_points_of_polynomial
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
#include "../stress/build/Poly_full.cpp" // Poly with its subsection members (stress/gen.sh)
using M = Mint<998244353>; using P = Poly<M>;
void out(const P& p) { for (int i = 0; i < ssize(p); i++) cout << p[i] << " \n"[i + 1 == ssize(p)]; if (p.empty()) cout << "\n"; }
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; M c; cin >> n >> m >> c; P f(n); for (auto& x : f) cin >> x; out(SampleShift(f, c, m)); }
