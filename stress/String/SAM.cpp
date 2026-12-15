#include "../common.h"
#include "rs.h"
#include "../../codebook/String/SAM.cpp"
int main() {
  for (int t = 0; t < 3000; t++) {
    SAM<> sam;
    map<string, int> occ;
    for (int j = rnd(1, 6); j; j--) {
      string s = rstr(rnd(0, 12), 3);
      sam.build(s);
      for (int i = 0; i < ssize(s); i++)
        for (int k = 1; k <= i + 1; k++)
          occ[s.substr(i + 1 - k, k)]++;
    }
    sam.build_count();
    int count = 0;
    for (int i = 1; i < ssize(sam.len); i++)
      count += sam.len[i] - sam.len[sam.link[i]];
    CHECK(count == ssize(occ));
    for (auto &[s, c] : occ) {
      int v = 0;
      for (char x : s) v = sam.ch[v][x - 'a'];
      CHECK(v && sam.cnt[v] == c, << s);
    }
  }
  for (int t = 0; t < 5000; t++) {
    int k = rnd(1, 3); string s = rstr(rnd(1, 25), k), n = "";
    SAM<> sam; sam.build(s);
    int N = ssize(sam.len);
    vec<int> p(N); iota(ALL(p), 0); // cnt -> endpos sizes
    ranges::sort(p, [&](int i, int j) { return sam.len[i] > sam.len[j]; });
    for (int i : p) if (sam.link[i] >= 0) sam.cnt[sam.link[i]] += sam.cnt[i];
    set<string> sub;
    for (int i = 0; i < ssize(s); i++) for (int l = 1; i + l <= ssize(s); l++) sub.insert(s.substr(i, l));
    i64 d = 0;
    for (int v = 1; v < N; v++) d += sam.len[v] - sam.len[sam.link[v]];
    CHECK(d == ssize(sub), << s);
    for (int it = 0; it < 30; it++) { // walk: accepted iff substring
      string q = rstr(rnd(1, 6), k); int v = 0;
      for (char c : q) if (v >= 0) v = sam.ch[v][c - 'a'] ? sam.ch[v][c - 'a'] : -1;
      CHECK((v >= 0) == sub.count(q), << s << ' ' << q);
      if (v < 0) continue;
      int occ = 0;
      for (int i = 0; i + ssize(q) <= ssize(s); i++) occ += s.compare(i, size(q), q) == 0;
      CHECK(sam.cnt[v] == occ, << s << ' ' << q);
      CHECK(sam.len[sam.link[v]] < ssize(q) && ssize(q) <= sam.len[v]);
    }
  }
  return report();
}
