// verify: number_theory/sqrt_mod
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/QuadraticResidue.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int t; cin >> t; while (t--) { int y, p; cin >> y >> p; cout << QuadraticResidue(y, p) << '\n'; } }
