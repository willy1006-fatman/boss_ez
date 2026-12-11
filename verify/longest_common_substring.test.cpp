// verify: string/longest_common_substring
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/SAIS-C++20.cpp"
// SA of S + '$' + T: best lcp between adjacent suffixes from different sides
int main() { cin.tie(nullptr)->sync_with_stdio(false); string s, t; cin >> s >> t; int n = size(s);
  Suffix sf(s + '$' + t); array<int, 4> best{}; int bl = 0;
  for (int i = 1; i < sf.n; i++) { int a = sf.sa[i - 1], b = sf.sa[i]; if (a > b) swap(a, b);
    if (a < n && b > n && sf.lcp[i] > bl) bl = sf.lcp[i], best = {a, a + bl, b - n - 1, b - n - 1 + bl}; }
  cout << best[0] << ' ' << best[1] << ' ' << best[2] << ' ' << best[3] << '\n'; }
