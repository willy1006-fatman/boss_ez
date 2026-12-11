#include "../common.h"
#include "rs.h"
#include "../../codebook/String/AC.cpp"
int main() {
  for (int t = 0; t < 5000; t++) {
    int k = rnd(1, 3); AC<26> ac; vec<string> ps; map<int, string> name{{0, ""}};
    for (int i = 0, m = rnd(1, 6); i < m; i++) {
      ps.push_back(rstr(rnd(1, 5), k));
      int v = 0; string cur;
      for (char c : ps.back()) { // record node strings before build
        cur += c; v = ac.ch[v][c - 'a'] ? ac.ch[v][c - 'a'] : -1;
        if (v < 0) break;
      }
      ac.insert(ps.back());
    }
    for (int v = 0, sz = ssize(ac.cnt); v < sz; v++) // node -> string
      for (int c = 0; c < 26; c++) if (ac.ch[v][c]) name[ac.ch[v][c]] = name[v] + char('a' + c);
    ac.build_fail();
    for (auto& [v, str] : name) {
      int f = 0, cc = 0; // longest proper suffix that is a node
      for (auto& [u, x] : name)
        if (ssize(x) < ssize(str) && str.ends_with(x) && ssize(x) >= ssize(name[f])) f = u;
      if (v) CHECK(ac.fail[v] == f, << str);
      for (auto& p : ps) cc += str.ends_with(p);
      CHECK(ac.cnt[v] == cc, << str);
    }
    string s = rstr(rnd(0, 30), k); i64 got = 0, want = 0;
    for (int now = 0; char c : s) now = ac.ch[now][c - 'a'], got += ac.cnt[now];
    for (int i = 0; i < ssize(s); i++) for (auto& p : ps)
      want += s.compare(i, size(p), p) == 0 && i + ssize(p) <= ssize(s);
    CHECK(got == want, << s);
  }
  return report();
}
