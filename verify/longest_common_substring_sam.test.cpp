// verify: string/longest_common_substring
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/SAM.cpp"
// SAM of S, walk T; clones have pos = 0, so push max pos up the link tree first
int main() { cin.tie(nullptr)->sync_with_stdio(false); string s, t; cin >> s >> t; SAM<> a; a.build(s);
  int k = ssize(a.len); vec<int> o(k); iota(ALL(o), 0); ranges::sort(o, greater{}, [&](int x) { return a.len[x]; });
  for (int x : o) if (a.link[x] >= 0) a.pos[a.link[x]] = max(a.pos[a.link[x]], a.pos[x]);
  int v = 0, l = 0, bl = 0, bs = 0, bt = 0;
  for (int i = 0; i < ssize(t); i++) { int c = t[i] - 'a';
    while (v && !a.ch[v][c]) v = a.link[v], l = a.len[v];
    if (a.ch[v][c]) v = a.ch[v][c], l++;
    if (l > bl) bl = l, bs = a.pos[v], bt = i + 1; }
  cout << bs - bl << ' ' << bs << ' ' << bt - bl << ' ' << bt << '\n'; }
