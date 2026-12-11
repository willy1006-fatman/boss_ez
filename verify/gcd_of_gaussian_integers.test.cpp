// verify: number_theory/gcd_of_gaussian_integers
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/MillerRabinPollardRho.cpp"
#include "../codebook/Math/GaussianInteger.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int t; cin >> t;
  for (i64 a, b, c, d; t--; ) { cin >> a >> b >> c >> d; auto g = gcd(GI<>{a, b}, GI<>{c, d});
    cout << i64(g.x) << ' ' << i64(g.y) << '\n'; } }
