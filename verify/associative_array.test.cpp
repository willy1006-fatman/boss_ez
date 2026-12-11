// verify: data_structure/associative_array
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/Treap.cpp"
// map via Treap<pair<key, value>>: rank(k, 0) then kth to look the key up
int main() { cin.tie(nullptr)->sync_with_stdio(false); int q; cin >> q; Treap<pair<u64, u64>> t;
  auto find = [&](u64 k) -> optional<pair<u64, u64>> { int r = t.rank({k, 0});
    if (r < t.size()) if (auto p = t.kth(r); p.first == k) return p; return {}; };
  for (int c; q--; ) { u64 k, v; cin >> c >> k;
    if (c == 0) { cin >> v; if (auto p = find(k)) t.erase(*p); t.insert({k, v}); }
    else { auto p = find(k); cout << (p ? p->second : 0) << '\n'; } } }
