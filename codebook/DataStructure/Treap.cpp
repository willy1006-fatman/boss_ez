// persistent / copy-paste: pick merge root by size,
// rng() % (sz(a) + sz(b)) < sz(a) takes a
template <class T> struct Treap {
  inline static mt19937 rng{unsigned(time(0))};
  struct node {
    T key; int size = 1; unsigned pri = rng();
    node *l = 0, *r = 0;
    node *up() {
      size = 1 + sz(l) + sz(r); return this; }
    void down() {} // lazy tag placeholder
  };
  node *rt = nullptr;
  static int sz(node *o) { return o ? o->size : 0; }
  static node *merge(node *a, node *b) {
    if (!a || !b) return a ? a : b;
    if (a->pri > b->pri)
      return a->down(), a->r = merge(a->r, b), a->up();
    return b->down(), b->l = merge(a, b->l), b->up();
  }
  static void split(node *o, node *&a, node *&b, T k) {
    if (!o) return void(a = b = 0);
    if (o->down(), o->key < k)
      a = o, split(o->r, a->r, b, k);
    else b = o, split(o->l, a, b->l, k);
    o->up();
  }
  static void split_kth(
      node *o, node *&a, node *&b, int k) {
    if (!o) return void(a = b = 0);
    if (int s = (o->down(), sz(o->l)); s < k)
      a = o, split_kth(o->r, a->r, b, k - s - 1);
    else b = o, split_kth(o->l, a, b->l, k);
    o->up();
  }
  int size() const { return sz(rt); }
  void insert(T k) {
    node *a, *b; split(rt, a, b, k);
    rt = merge(merge(a, new node{k}), b);
  }
  static bool erase(node *&o, T k) { // one copy
    if (!o) return false;
    if (o->down(), o->key == k) {
      node *t = o; o = merge(o->l, o->r);
      return delete t, true;
    }
    bool f = erase(k < o->key ? o->l : o->r, k);
    return o->up(), f;
  }
  bool erase(T k) { return erase(rt, k); }
  T kth(int k) { // 0-based, 0 <= k < size()
    node *a, *b, *c; split_kth(rt, a, b, k);
    split_kth(b, b, c, 1); T r = b->key;
    rt = merge(a, merge(b, c)); return r;
  }
  int rank(T k) { // number of keys < k
    node *a, *b; split(rt, a, b, k);
    int r = sz(a); rt = merge(a, b); return r;
  }
  void interval(int l, int r) { // [l, r)
    node *a, *b, *c;
    split_kth(rt, a, b, l), split_kth(b, b, c, r - l);
    // operate
    rt = merge(a, merge(b, c));
  }
};
