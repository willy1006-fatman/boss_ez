// verify: number_theory/factorize
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/MillerRabinPollardRho.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int q; cin >> q;
  while (q--) { u64 a; cin >> a; auto f = a == 1 ? vec<u64>{} : factorize(a); ranges::sort(f);
    cout << size(f); for (u64 x : f) cout << ' ' << x; cout << '\n'; } }
