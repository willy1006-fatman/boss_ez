#include "../common.h"
vec<int> G[64];
#include "../../codebook/Else/TreeHash.cpp"
// rooted trees: equal hash <=> isomorphic (AHU canonical string)
string canon(int u, int f) {
  vec<string> c; for (int v : G[u]) if (v != f) c.push_back(canon(v, u));
  ranges::sort(c); string s = "("; for (auto& x : c) s += x; return s + ")";
}
int main() {
  map<string, u64> h2c; map<u64, string> c2h;
  for (int t = 0; t < 200000; t++) {
    int n = rnd(1, 9); for (int i = 0; i < n; i++) G[i].clear();
    for (int i = 1; i < n; i++) { int p = rnd(0, i - 1); G[i].push_back(p), G[p].push_back(i); }
    for (int i = 0; i < n; i++) shuffle(ALL(G[i]), rng);
    int r = rnd(0, n - 1); seed = 0x9e3779b97f4a7c15ull;
    u64 h = dfs(r, -1); string c = canon(r, -1);
    if (h2c.count(c)) CHECK(h2c[c] == h, << c); else h2c[c] = h;
    if (c2h.count(h)) CHECK(c2h[h] == c, << "collision " << c << ' ' << c2h[h]); else c2h[h] = c;
  }
  CHECK(size(h2c) >= 450, << size(h2c)); // of the 486 rooted trees with <= 9 nodes
  return report();
}
