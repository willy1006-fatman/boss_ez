// verify: tree/common_interval_decomposition_tree
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/PermutationTree.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n; cin >> n;
  vec<int> a(n); cin >> a;
  auto [root, t] = permutation_tree(a);
  vec<pii> q{{root, -1}};
  cout << size(t) << '\n';
  for (int i = 0; i < ssize(q); i++) {
    auto [u, p] = q[i];
    auto &[l, r, d, ch] = t[u];
    cout << p << ' ' << l << ' ' << r-1 << (d || ch.empty() ? " linear\n" : " prime\n");
    for (int v : ch) q.emplace_back(v, i);
  }
}
