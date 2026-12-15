// verify: data_structure/staticrmq
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/RMQ.cpp"
int main() {
  cin.tie(nullptr)->sync_with_stdio(false);
  int n, q; cin >> n >> q;
  vec<int> a(n); cin >> a;
  RMQ rmq(std::move(a));
  while (q--) {
    int l, r; cin >> l >> r;
    cout << rmq.query(l, r) << '\n';
  }
}
