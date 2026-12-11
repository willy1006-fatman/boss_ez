#include "../common.h"
#include "../../codebook/DataStructure/FastSet.cpp"
int main() {
  for (int n : {1, 2, 63, 64, 65, 127, 128, 4095, 4096, 4097, 262144, 262145}) {
    for (int t = 0; t < 20; t++) {
      FastSet fs(n); set<int> s; int ops = 3000, dense = rnd(0, 2);
      auto pick = [&] { // cluster around a random point sometimes
        return dense == 1 ? int(rnd(0, min(n - 1, 200))) : int(rnd(0, n - 1)); };
      for (int it = 0; it < ops; it++) {
        int op = rnd(0, 4), x = pick();
        if (op <= 1) fs.insert(x), s.insert(x);
        else if (op == 2) fs.erase(x), s.erase(x);
        else if (op == 3) {
          auto p = s.lower_bound(x);
          CHECK(fs.next(x) == (p == end(s) ? -1 : *p), << "n=" << n << " x=" << x);
        } else {
          auto p = s.upper_bound(x);
          CHECK(fs.prev(x) == (p == begin(s) ? -1 : *prev(p)), << "n=" << n << " x=" << x);
        }
        CHECK(fs.has(x) == s.count(x));
      }
    }
  }
  return report();
}
