#include "../common.h"
#include "../../codebook/DataStructure/PermutationTree.cpp"
int main() {
  for (int n = 1; n <= 8; n++) {
    vec<int> a(n); iota(ALL(a), 0);
    do {
      auto [root, t] = permutation_tree(a);
      CHECK(t[root].l == 0 && t[root].r == n);
      vec<pii> all;
      for (int i = 0; i < n; i++) for (int j = i+1; j <= n; j++) {
        auto [l,r] = minmax_element(begin(a)+i,begin(a)+j);
        if (*r - *l == j-i-1) all.emplace_back(i,j);
      }
      set<pii> strong;
      for (auto [l,r] : all) {
        bool ok = true;
        for (auto [i,j] : all)
          if ((i < l && l < j && j < r) || (l < i && i < r && r < j)) ok = false;
        if (ok) strong.emplace(l,r);
      }
      for (auto &[l,r,d,ch] : t) {
        CHECK(strong.erase({l,r}));
        int x = l;
        for (int v : ch) { CHECK(t[v].l == x); x = t[v].r; }
        if (!ch.empty()) {
          CHECK(x == r && size(ch) >= 2);
          bool up = true, down = true;
          for (int i = 1; i < ssize(ch); i++) {
            int u = a[t[ch[i-1]].l], v = a[t[ch[i]].l];
            up &= u < v; down &= u > v;
          }
          CHECK(d == int(up) - int(down));
        } else CHECK(r == l+1);
      }
      CHECK(strong.empty());
    } while (next_permutation(ALL(a)));
  }
  return report();
}
