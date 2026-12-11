// verify: number_theory/two_square_sum
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/MillerRabinPollardRho.cpp"
#include "../codebook/Math/GaussianInteger.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int q; cin >> q;
  for (u64 n; q--; ) { cin >> n; if (!n) { cout << "1\n0 0\n"; continue; } // norm_eq needs n >= 1
    auto r = norm_eq(n); cout << size(r) << '\n'; for (auto z : r) cout << i64(z.x) << ' ' << i64(z.y) << '\n'; } }
