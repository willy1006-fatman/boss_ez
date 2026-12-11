// verify: string/eertree
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/PalindromeTree.cpp"
// node x >= 2 is created in order of first occurrence -> number x - 1; 0 = EVEN, 1 = ODD (-1)
int main() { cin.tie(nullptr)->sync_with_stdio(false); string s; cin >> s; PAM<> t; t.build(s);
  int k = ssize(t.len); vec<int> par(k); auto id = [](int x) { return x >= 2 ? x - 1 : x == 0 ? 0 : -1; };
  for (int x = 0; x < k; x++) for (int y : t.ch[x]) if (y) par[y] = x;
  cout << k - 2 << '\n'; for (int x = 2; x < k; x++) cout << id(par[x]) << ' ' << id(t.fail[x]) << '\n';
  for (int i = 0, lst = 1; i < ssize(s); i++) { // same walk as build, on the finished tree
    auto ok = [&](int x) { int j = i - t.len[x] - 1; return j >= 0 && s[j] == s[i]; };
    while (!ok(lst)) lst = t.fail[lst];
    lst = t.ch[lst][s[i] - 'a']; cout << id(lst) << " \n"[i + 1 == ssize(s)]; } }
