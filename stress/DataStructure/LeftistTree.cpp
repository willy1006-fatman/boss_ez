#include "../common.h"
#include "../../codebook/DataStructure/LeftistTree.cpp"
// leftist + heap invariants from node u; returns subtree size
template <class H> int inv(int u) {
  auto& t = H::t;
  if (!u) return 0;
  auto [x, l, r, rk] = t[u];
  CHECK(t[l].rk >= t[r].rk && rk == t[r].rk + 1);
  CHECK((!l || !(x < t[l].x)) && (!r || !(x < t[r].x)));
  return 1 + inv<H>(l) + inv<H>(r);
}
template <class H> multiset<int> dump(H h) { // h is a copy (persistent only)
  multiset<int> s;
  while (!h.empty()) s.insert(h.top()), h.pop();
  return s;
}
int main() {
  using H = LeftistTree<int>;
  for (int t = 0; t < 300; t++) {
    int K = rnd(1, 5); vec<H> h(K); vec<multiset<int>> s(K);
    for (int it = 0; it < 300; it++) {
      int i = rnd(0, K - 1), op = rnd(0, 3);
      if (op <= 1) { int x = rnd(-5, 5); h[i].push(x), s[i].insert(x); }
      else if (op == 2) { if (size(s[i])) h[i].pop(), s[i].erase(prev(end(s[i]))); }
      else {
        int j = rnd(0, K - 1); h[i].meld(h[j]);
        if (i != j) s[i].insert(ALL(s[j])), s[j].clear();
      }
      for (int k = 0; k < K; k++) {
        CHECK(h[k].empty() == s[k].empty(), << "t=" << t);
        if (size(s[k])) CHECK(h[k].top() == *rbegin(s[k]), << "t=" << t);
        CHECK(inv<H>(h[k].rt) == ssize(s[k]));
      }
    }
  }
  using PH = LeftistTree<int, true>;
  for (int t = 0; t < 100; t++) {
    vec<PH> v(1); vec<multiset<int>> s(1);
    for (int it = 0; it < 200; it++) {
      int i = rnd(0, ssize(v) - 1), op = rnd(0, 3);
      PH h = v[i]; auto c = s[i];
      if (op <= 1) { int x = rnd(-5, 5); h.push(x), c.insert(x); }
      else if (op == 2) { if (size(c)) h.pop(), c.erase(prev(end(c))); }
      else { int j = rnd(0, ssize(v) - 1); PH o = v[j]; h.meld(o); c.insert(ALL(s[j])); CHECK(o.rt == v[j].rt); }
      v.push_back(h), s.push_back(c);
    }
    for (int i = 0; i < ssize(v); i++) {
      CHECK(dump(v[i]) == s[i], << "t=" << t << " i=" << i);
      CHECK(inv<PH>(v[i].rt) == ssize(s[i]));
    }
  }
  return report();
}
