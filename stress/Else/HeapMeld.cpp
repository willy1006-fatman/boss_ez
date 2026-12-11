#include "../common.h"
#include "../../codebook/Else/HeapMeld.cpp"
// random meld forest vs multiset; std push/pop_heap interop;
// comparison count of balanced melds must be O(n log n)
i64 cmp = 0;
struct C { int x; bool operator<(const C &o) const { return ++cmp, x < o.x; } };
int main() {
  for (int t = 0; t < 3000; t++) {
    int k = rnd(1, 8); vec<vec<int>> h(k); vec<multiset<int>> s(k);
    for (int it = 0; it < 60; it++) {
      int i = rnd(0, k - 1), j = rnd(0, k - 1), op = rnd(0, 3);
      if (op == 0) { int x = rnd(0, 20); h[i].push_back(x), push_heap(ALL(h[i])), s[i].insert(x); }
      else if (op == 1 && !h[i].empty()) {
        CHECK(h[i][0] == *s[i].rbegin(), << "t=" << t);
        pop_heap(ALL(h[i])), h[i].pop_back(), s[i].erase(prev(s[i].end())); }
      else if (op == 2 && i != j) {
        int big = rnd(0, 1);  // also build heaps of random size from scratch
        if (big) for (int c = rnd(0, 40); c--; ) { int x = rnd(0, 20); h[j].push_back(x), push_heap(ALL(h[j])), s[j].insert(x); }
        meld(h[i], h[j]); s[i].insert(ALL(s[j])), s[j].clear();
        CHECK(h[j].empty(), << "t=" << t);
      }
      for (int a = 0; a < k; a++) {
        CHECK(is_heap(ALL(h[a])), << "t=" << t << " a=" << a);
        CHECK(multiset<int>(ALL(h[a])) == s[a], << "t=" << t);
      }
    }
  }
  // complexity: balanced merge tree over n = 2^18 random items
  for (int sz : {1, 3}) {  // sz = 3: unequal sizes A = B / 3 too
    int n = 1 << 18; deque<vec<C>> q;
    for (int i = 0; i < n; i++) q.push_back({C{int(rng() % 1000000)}});
    cmp = 0;
    while (size(q) > 1) {
      auto a = q.front(); q.pop_front();
      if (sz == 3 && size(q) > 1) { auto c = q.front(); q.pop_front(); meld(a, c); }
      auto b = q.front(); q.pop_front();
      meld(a, b); CHECK(b.empty()); q.push_back(a);
    }
    CHECK(is_heap(ALL(q[0])));
    cerr << "sz=" << sz << " cmp/n=" << double(cmp) / n << '\n';
    CHECK(cmp < 8LL * n * 18, << cmp);
  }
  {  // singletons into a growing heap: O(log B) each, not O(B)
    int n = 1 << 16; vec<C> a; cmp = 0;
    for (int i = 0; i < n; i++) { vec<C> b{C{int(rng() % 1000000)}}; meld(b, a); swap(a, b); }
    CHECK(is_heap(ALL(a)) && size(a) == n);
    cerr << "single cmp/n=" << double(cmp) / n << '\n';
    CHECK(cmp < 4LL * n * 16, << cmp);
  }
  return report();
}
