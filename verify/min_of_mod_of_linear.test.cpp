// verify: number_theory/min_of_mod_of_linear
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/LinearFuncModMin.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int t; cin >> t;
  while (t--) {
    i64 n, m, a, b; cin >> n >> m >> a >> b;
    auto [X, DX] = min_of_linear_segments(a, b, m); i64 x = X[0]; // last prefix-min update < n
    for (int i = 0; i < ssize(DX) && X[i] < n; i++) x = min(X[i + 1], X[i] + (n - 1 - X[i]) / DX[i] * DX[i]);
    cout << (i64)((i128(a) * x + b) % m) << '\n';
  } }
