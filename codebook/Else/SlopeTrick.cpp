template<typename T>
struct slope_trick_convex {
  T minn = 0, ground_l = 0, ground_r = 0;
  priority_queue<T, vec<T>, less<T>> left;
  priority_queue<T, vec<T>, greater<T>> right;
  slope_trick_convex() {
    using lim = numeric_limits<T>;
    left.push(lim::min() / 2);
    right.push(lim::max() / 2);
  }
  void push_left(T x) {left.push(x - ground_l);}
  void push_right(T x) {right.push(x - ground_r);}
  // slope +1 to the right starting from x
  void add_right(T x) {
    T l = left.top() + ground_l;
    if (l <= x) push_right(x);
    else push_left(x), push_right(l),
        left.pop(), minn += l - x;
  }
  // slope -1 to the left starting from x
  void add_left(T x) {
    T r = right.top() + ground_r;
    if (r >= x) push_left(x);
    else push_right(x), push_left(r),
        right.pop(), minn += x - r;
  }
  // val[i] = min(val[j]) for i - r <= j <= i + l
  void expand(T l, T r) {ground_l -= l, ground_r += r;}
  void shift_up(T x) {minn += x;}
  T get_val(T x) {
    T l = left.top() + ground_l,
        r = right.top() + ground_r;
    if (l <= x && x <= r) return minn;
    vec<T> trash;
    T c = minn, slope = 1, res;
    auto gao = [&](auto &q, T gnd, T e, T s) {
      for (T t;; slope++) {
        trash.push_back(q.top()), q.pop();
        t = q.top() + gnd;
        if (s * t >= s * x) {
          res = c + slope * s * (x - e);
          break;
        }
        c += slope * s * (t - e), e = t;
      }
      for (T i : trash) q.push(i);
    };
    if (x < l) gao(left, ground_l, l, -1);
    else gao(right, ground_r, r, 1);
    return res;
  }
};