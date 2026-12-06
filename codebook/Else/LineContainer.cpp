// only works for integer coordinates!! maintain max
struct Line {
  mutable i64 a, b, p;
  bool operator<(Line o) const { return a < o.a; }
  bool operator<(i64 x) const { return p < x; }
};
struct DynamicHull : multiset<Line, less<>> {
  i64 Div(i64 a, i64 b) {
    return a / b - ((a ^ b) < 0 && a % b); }
  bool isect(iterator x, iterator y) {
    if (y == end()) { x->p = infty<i64>; return 0; }
    if (x->a == y->a)
      x->p = x->b > y->b ? infty<i64> : -infty<i64>;
    else x->p = Div(y->b - x->b, x->a - y->a);
    return x->p >= y->p;
  }
  void addline(i64 a, i64 b) { // ax + b
    auto z = insert({a, b, 0}), y = z++, x = y;
    while (isect(y, z)) z = erase(z);
    if (x != begin() && isect(--x, y))
      isect(x, y = erase(y));
    while ((y = x) != begin() && (--x)->p >= y->p)
      isect(x, erase(y));
  }
  i64 query(i64 x) {
    auto l = *lower_bound(x);
    return l.a * x + l.b;
  }
};