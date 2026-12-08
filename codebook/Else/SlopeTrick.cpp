// convex piecewise linear f, mn = min f; breakpoints
// in h[0] (x) and h[1] (-x), both max-heaps + offset o
template <class T> struct SlopeTrick {
  T mn = 0, o[2]{}; // sentinels at -inf / +inf
  vec<T> h[2]{{-infty<T>}, {-infty<T>}};
  T top(int d) { return h[d][0] + o[d]; }
  void push(int d, T x) {
    h[d].push_back(x - o[d]), push_heap(ALL(h[d])); }
  void add(int d, T p) { // += max(0, p - (d ? -x : x))
    if (T r = -top(!d); r >= p) push(d, p);
    else push(!d, -p), push(d, r), mn += p - r,
        pop_heap(ALL(h[!d])), h[!d].pop_back();
  }
  void add_left(T a) { add(0, a); }   // max(0, a - x)
  void add_right(T a) { add(1, -a); } // max(0, x - a)
  // f(x) = min f(y) for x - r <= y <= x + l
  void expand(T l, T r) { o[0] -= l, o[1] -= r; }
  T get_val(T x) { // O(size)
    T s = mn;
    for (int d : {0, 1}) for (T c : h[d])
      s += max(T(0), c + o[d] - (d ? -x : x));
    return s;
  }
};
