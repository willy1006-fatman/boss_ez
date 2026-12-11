// verify: linear_algebra/matrix_det
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/Gauss.cpp"
using M = Mint<998244353>;
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec a(n, vec<M>(n));
  for (auto& r : a) for (auto& x : r) cin >> x;
  cout << get<2>(gauss(a, vec<M>(n))) << '\n'; }
