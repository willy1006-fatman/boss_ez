// verify: number_theory/discrete_logarithm_mod
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/DiscreteLog.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int t; cin >> t; while (t--) { i64 x, y, m; cin >> x >> y >> m; cout << DiscreteLog(x, y, m) << '\n'; } }
