// verify: set_power_series/subset_convolution
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Polynomial/SubsetConv.cpp" // rank-inner version (not printed)
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec<U> a(1 << n), b(1 << n);
  for (auto &x : a) cin >> x; for (auto &x : b) cin >> x;
  auto c = subset_conv(a, b); for (int i = 0; i < 1 << n; i++) cout << c[i] << " \n"[i + 1 == 1 << n]; }
