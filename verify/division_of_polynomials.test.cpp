// verify: polynomial/division_of_polynomials
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
#include "../stress/build/Poly_full.cpp" // Poly with its subsection members (stress/gen.sh)
using M = Mint<998244353>; using P = Poly<M>;
void out(const P& p) { for (int i = 0; i < ssize(p); i++) cout << p[i] << " \n"[i + 1 == ssize(p)]; if (p.empty()) cout << "\n"; }
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; cin >> n >> m; P f(n), g(m); for (auto& x : f) cin >> x; for (auto& x : g) cin >> x;
  auto [q, r] = DivMod(f, g); while (size(q) && q.back() == 0) q.pop_back(); while (size(r) && r.back() == 0) r.pop_back();
  cout << size(q) << ' ' << size(r) << '\n'; out(q), out(r); }
