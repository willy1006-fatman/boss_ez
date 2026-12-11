// verify: set_power_series/subset_convolution
#include "../codebook/Basic/DefaultCode.cpp"
#include "../stress/Polynomial/fwt_op.h" // or-Fwt filled in; subset_conv follows subs_conv's comment
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec<int> a(1 << n), b(1 << n);
  for (auto &x : a) cin >> x; for (auto &x : b) cin >> x;
  auto c = subset_conv(a, b); for (int i = 0; i < 1 << n; i++) cout << c[i] << " \n"[i + 1 == 1 << n]; }
