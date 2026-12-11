// verify: convolution/convolution_mod_1000000007
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
#include "../stress/build/Poly_full.cpp" // Poly with its subsection members (stress/gen.sh)
using M = Mint<998244353>; using P = Poly<M>;
void out(const P& p) { for (int i = 0; i < ssize(p); i++) cout << p[i] << " \n"[i + 1 == ssize(p)]; if (p.empty()) cout << "\n"; }
#include "../codebook/Polynomial/MulAnyMod.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; cin >> n >> m; vec<int> a(n), b(m); for (auto& x : a) cin >> x; for (auto& x : b) cin >> x;
  auto c = MulAnyMod(a, b, 1'000'000'007); for (int i = 0; i < ssize(c); i++) cout << u64(c[i]) << " \n"[i + 1 == ssize(c)]; }
