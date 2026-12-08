// max heap, nodes in a shared pool t (t[0] = empty);
// P = 1: persistent, merge copies (version = rt)
template <class T, bool P = false> struct LeftistTree {
  struct node { T x; int l, r, rk; };
  static inline vec<node> t{{T{}, 0, 0, -1}};
  int rt = 0;
  static int merge(int a, int b) {
    if (!a || !b) return a | b;
    if (t[a].x < t[b].x) swap(a, b);
    if (P) t.push_back(t[a]), a = ssize(t) - 1;
    int r = merge(t[a].r, b); auto &u = t[a]; u.r = r;
    if (t[u.l].rk < t[r].rk) swap(u.l, u.r);
    return u.rk = t[u.r].rk + 1, a;
  }
  void meld(LeftistTree &o) { // !P: o becomes empty
    if (this != &o) rt = merge(rt, o.rt), o.rt *= P; }
  void push(T x) { t.push_back({x, 0, 0, 0});
    rt = merge(rt, ssize(t) - 1); }
  void pop() { rt = merge(t[rt].l, t[rt].r); }
  T top() { return t[rt].x; }
  bool empty() { return !rt; }
};
