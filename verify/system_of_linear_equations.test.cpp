// verify: linear_algebra/system_of_linear_equations
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/ModInt.cpp"
#include "../codebook/Math/Gauss.cpp"
using M = Mint<998244353>;
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; cin >> n >> m; vec a(n, vec<M>(m)); vec<M> b(n);
  for (auto& r : a) for (auto& x : r) cin >> x;
  for (auto& x : b) cin >> x;
  auto [x, h, det] = gauss(a, b);
  if (x.empty()) { cout << -1 << '\n'; return 0; }
  cout << size(h) << '\n';
  auto pr = [&](const vec<M>& v) { for (int i = 0; i < m; i++) cout << v[i] << " \n"[i + 1 == m]; };
  pr(x); for (auto& v : h) pr(v); }
