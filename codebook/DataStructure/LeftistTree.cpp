template <class T> struct LeftistTree { // max heap
  struct node {
    T key; int rk = 0, size = 1; T sum = key;
    node *l = 0, *r = 0;
  };
  node *rt = nullptr;
  static int rk(node *p) { return p ? p->rk : -1; }
  static int sz(node *p) { return p ? p->size : 0; }
  static T sum(node *p) { return p ? p->sum : T(0); }
  static node *merge(node *a, node *b) {
    if (!a || !b) return a ? a : b;
    if (a->key < b->key) swap(a, b);
    a->r = merge(a->r, b);
    if (rk(a->r) > rk(a->l)) swap(a->r, a->l);
    a->rk = rk(a->r) + 1;
    a->size = sz(a->l) + sz(a->r) + 1;
    a->sum = sum(a->l) + sum(a->r) + a->key;
    return a;
  }
  void meld(LeftistTree &o) {
    if (this != &o) rt = merge(rt, exchange(o.rt, {}));
  }
  void push(T x) { rt = merge(rt, new node{x}); }
  void pop() { // requires non-empty
    delete exchange(rt, merge(rt->l, rt->r)); }
  T top() { return rt->key; }
  int size() { return sz(rt); }
  T sum() { return sum(rt); }
};
