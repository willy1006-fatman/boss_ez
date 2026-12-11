// verify: convolution/min_plus_convolution_convex_arbitrary
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Else/Smawk.cpp"
#include "../codebook/Else/MinPlusConvolution.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; cin >> n >> m; vec<i64> a(n), b(m); for (auto& x : a) cin >> x; for (auto& x : b) cin >> x;
  auto c = min_plus_conv(a, b); for (int i = 0; i < ssize(c); i++) cout << c[i] << " \n"[i + 1 == ssize(c)]; }
