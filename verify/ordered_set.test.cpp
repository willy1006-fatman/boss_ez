// verify: data_structure/ordered_set
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/Treap.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, q; cin >> n >> q; Treap<int> t;
  auto has = [&](int x) { int r = t.rank(x); return r < t.size() && t.kth(r) == x; };
  for (int i = 0, a; i < n; i++) cin >> a, t.insert(a);
  for (int c, x; q--; ) { cin >> c >> x;
    if (c == 0) { if (!has(x)) t.insert(x); }
    else if (c == 1) t.erase(x);
    else if (c == 2) cout << (x <= t.size() ? t.kth(x - 1) : -1) << '\n';
    else if (c == 3) cout << t.rank(x + 1) << '\n';
    else if (c == 4) { int r = t.rank(x + 1); cout << (r ? t.kth(r - 1) : -1) << '\n'; }
    else { int r = t.rank(x); cout << (r < t.size() ? t.kth(r) : -1) << '\n'; } } }
