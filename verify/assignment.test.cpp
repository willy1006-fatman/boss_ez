// verify: graph/assignment
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/FlowMatching/KM.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n; cin >> n; KM<i64> km; km.init(n, n);
  for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) { i64 a; cin >> a; km.add_edge(i, j, -a); }
  auto [w, mt] = km.solve();
  cout << -w << '\n';
  for (int i = 0; i < n; i++) cout << mt[i] << " \n"[i == n - 1];
}
