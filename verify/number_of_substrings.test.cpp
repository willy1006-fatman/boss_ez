// verify: string/number_of_substrings
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/String/SAIS-C++20.cpp"
int main() { string s; cin >> s; Suffix sf(s); i64 n = size(s), r = n * (n + 1) / 2;
  for (int x : sf.lcp) r -= x;
  cout << r << '\n'; }
