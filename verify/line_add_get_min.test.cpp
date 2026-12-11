// verify: data_structure/line_add_get_min
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Else/LineContainer.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, q; cin >> n >> q; DynamicHull h; // max hull of -lines
  for (i64 a, b; n--; ) cin >> a >> b, h.addline(-a, -b);
  for (int t; q--; ) { cin >> t; if (t == 0) { i64 a, b; cin >> a >> b; h.addline(-a, -b); } else { i64 p; cin >> p; cout << -h.query(p) << '\n'; } } }
