#include "../common.h"
#include "../../codebook/DataStructure/Treap.cpp"
template <class N> int chk(N* o) { // heap on pri, sizes, BST order checked via kth
  if (!o) return 0;
  CHECK((!o->l || o->l->pri <= o->pri) && (!o->r || o->r->pri <= o->pri));
  int s = 1 + chk(o->l) + chk(o->r); CHECK(s == o->size); return s;
}
int main() {
  for (int t = 0; t < 500; t++) {
    Treap<int> tr; multiset<int> s; int V = rnd(1, 30);
    for (int it = 0; it < 300; it++) {
      int op = rnd(0, 5), x = rnd(0, V);
      if (op <= 1) tr.insert(x), s.insert(x);
      else if (op == 2) {
        auto p = s.find(x); bool f = p != end(s); if (f) s.erase(p);
        CHECK(tr.erase(x) == f);
      } else if (op == 3 && size(s)) {
        int k = rnd(0, ssize(s) - 1); CHECK(tr.kth(k) == *next(begin(s), k));
      } else if (op == 4) {
        CHECK(tr.rank(x) == distance(begin(s), s.lower_bound(x)));
      } else if (size(s)) {
        int l = rnd(0, ssize(s)), r = rnd(l, ssize(s)); tr.interval(l, r);
      }
      CHECK(tr.size() == ssize(s), << "t=" << t);
    }
    CHECK(chk(tr.rt) == ssize(s));
    for (int k = 0; k < ssize(s); k++) CHECK(tr.kth(k) == *next(begin(s), k));
  }
  return report();
}
