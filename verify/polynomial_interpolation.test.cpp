// verify: polynomial/polynomial_interpolation
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
#include "../stress/build/Poly_full.cpp" // Poly with its subsection members (stress/gen.sh)
using M = Mint<998244353>; using P = Poly<M>;
void out(const P& p) { for (int i = 0; i < ssize(p); i++) cout << p[i] << " \n"[i + 1 == ssize(p)]; if (p.empty()) cout << "\n"; }
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; P x(n), y(n); for (auto& v : x) cin >> v; for (auto& v : y) cin >> v; out(Interpolate(x, y)); }
