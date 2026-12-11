// verify: number_theory/primality_test
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/MillerRabinPollardRho.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int q; cin >> q; while (q--) { u64 n; cin >> n; cout << (is_prime(n) ? "Yes\n" : "No\n"); } }
