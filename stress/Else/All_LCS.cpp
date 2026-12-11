#include "../common.h"
vec<vec<int>> H; // h after each row a
#define ALL_LCS_HOOK(a, h) H.push_back(h)
#include "../build/All_LCS_hook.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = rnd(1, 12), m = rnd(1, 12), k = rnd(1, 3);
    string s(n, 'a'), u(m, 'a');
    for (char& c : s) c += rnd(0, k - 1); for (char& c : u) c += rnd(0, k - 1);
    H.clear(); all_lcs(s, u); CHECK(ssize(H) == n);
    for (int a = 0; a < n; a++) for (int b = 0; b < m; b++) for (int c = b; c < m; c++) {
      string x = s.substr(0, a + 1), y = u.substr(b, c - b + 1); // brute LCS
      vec dp(size(x) + 1, vec<int>(size(y) + 1));
      for (int i = 1; i <= ssize(x); i++) for (int j = 1; j <= ssize(y); j++)
        dp[i][j] = x[i - 1] == y[j - 1] ? dp[i - 1][j - 1] + 1 : max(dp[i - 1][j], dp[i][j - 1]);
      int cnt = 0; for (int i = b; i <= c; i++) cnt += H[a][i] >= b;
      CHECK(c - b + 1 - cnt == dp[size(x)][size(y)], << "t=" << t);
    }
  }
  return report();
}
