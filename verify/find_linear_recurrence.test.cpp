// verify: other/find_linear_recurrence
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/BerlekampMassey.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec<Mint<998244353>> a(n); for (auto& x : a) cin >> x;
  auto c = berlekamp_massey(a); cout << size(c) << '\n';
  for (int i = 0; i < ssize(c); i++) cout << c[i] << (i + 1 == ssize(c) ? "" : " ");
  cout << '\n'; }
