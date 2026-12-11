// verify: string/prefix_substring_lcs
#include "../codebook/Basic/DefaultCode.cpp"
// LCS(s[0, a], t[b, c]) = c - b + 1 - #{i <= c : h[i] >= b}; offline per a, sweep c with a BIT over h + 2
vec<vec<array<int, 3>>> Q; vec<int> ans;
void hook(int a, const vec<int> &h) {
  auto &qs = Q[a + 1]; ranges::sort(qs, {}, [](auto &x) { return x[1]; });
  int m = size(h); vec<int> bit(m + 3); int j = 0;
  auto qry = [&](int b) { int r = 0; for (int i = b; i > 0; i -= i & -i) r += bit[i]; return r; };
  for (int c = 0; c <= m; c++) { // queries with t[b, c): h[0 .. c - 1] added
    for (; j < ssize(qs) && qs[j][1] == c; j++) { auto [b, cc, id] = qs[j]; ans[id] = c - b - (c - qry(b + 1)); }
    if (c < m) for (int i = h[c] + 2; i <= m + 2; i += i & -i) bit[i]++; } } // h >= -1: index h + 2; qry(b + 1) counts h < b
#define ALL_LCS_HOOK(a, h) hook(a, h)
#include "../stress/build/All_LCS_hook.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int q; string s, t; cin >> q >> s >> t;
  Q.resize(size(s) + 1), ans.resize(q);
  for (int i = 0, a, b, c; i < q; i++) { cin >> a >> b >> c; if (a == 0 || b == c) ans[i] = 0; else Q[a].push_back({b, c, i}); }
  all_lcs(s, t); for (int x : ans) cout << x << '\n'; }
