// verify: number_theory/sum_of_floor_of_linear
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Math/FloorSum.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int t; cin >> t; while (t--) { i64 n, m, a, b; cin >> n >> m >> a >> b; cout << floor_sum(n, m, a, b) << '\n'; } }
