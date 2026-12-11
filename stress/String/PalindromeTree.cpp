#include "../common.h"
#include "rs.h"
#include "../../codebook/String/PalindromeTree.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    string s = rstr(rnd(1, 30), rnd(1, 3));
    PAM<> pam; pam.build(s); pam.build_count();
    map<string, int> occ;
    for (int i = 0; i < ssize(s); i++) for (int l = 1; i + l <= ssize(s); l++) {
      string x = s.substr(i, l);
      if (x == string(x.rbegin(), x.rend())) occ[x]++;
    }
    CHECK(ssize(pam.len) - 2 == ssize(occ), << s);
    auto walk = [&](auto&& self, int v, string cur) -> void { // even/odd roots
      for (int c = 0; c < 26; c++) if (int u = pam.ch[v][c]) {
        string x = pam.len[v] < 0 ? string(1, 'a' + c) : char('a' + c) + cur + char('a' + c);
        CHECK(ssize(x) == pam.len[u] && occ.count(x) && occ[x] == pam.cnt[u], << s << ' ' << x);
        self(self, u, x);
      }
    };
    walk(walk, 0, ""), walk(walk, 1, "");
  }
  return report();
}
