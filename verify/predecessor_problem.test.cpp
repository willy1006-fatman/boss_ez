// verify: data_structure/predecessor_problem
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/DataStructure/FastSet.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, q; string s; cin >> n >> q >> s; FastSet fs(n);
  for (int i = 0; i < n; i++) if (s[i] == '1') fs.insert(i);
  for (int c, k; q--; ) { cin >> c >> k;
    if (c == 0) fs.insert(k); else if (c == 1) fs.erase(k); else if (c == 2) cout << fs.has(k) << '\n';
    else if (c == 3) cout << fs.next(k) << '\n'; else cout << fs.prev(k) << '\n'; } }
