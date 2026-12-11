// verify: convolution/bitwise_xor_convolution
#include "../codebook/Basic/DefaultCode.cpp"
#include "../stress/Polynomial/fwt_op.h" // Fwt.cpp with "// do something" filled in (stress/gen.sh)
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec<int> a(1 << n), b(1 << n);
  for (auto &x : a) cin >> x; for (auto &x : b) cin >> x;
  auto c = bit_conv(a, b, 2); for (int i = 0; i < 1 << n; i++) cout << c[i] << " \n"[i + 1 == 1 << n]; }
