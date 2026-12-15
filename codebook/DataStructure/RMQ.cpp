// min [l,r), l < r; 32-bit stack, ST on 16-blocks
template <class T> struct RMQ {
  vec<T> a, t[32]; vec<unsigned> s;
  T query(int l, int r) const {
    if (int d = r - l; d <= 32)
      return a[l + countl_zero(s[r - 1] << (32 - d))];
    int x = l / 16 + 1, y = (r - 1) / 16;
    int k = bit_width(unsigned(y - x)) - 1;
    return min({query(l, l + 32), query(r - 32, r),
        t[k][x], t[k][y - (1 << k)]});
  }
  RMQ(vec<T> v) : a(std::move(v)), s(size(a)) {
    unsigned x = 0;
    for (int i = 0; i < ssize(a); i++) {
      while (x && a[i - 1 - countr_zero(x)] >= a[i])
        x &= x - 1;
      s[i] = x = 2 * x + 1;
      if (int r = i + 1; r % 16 == 0)
        for (int k = 0; (16LL << k) <= r; k++)
          t[k].push_back(query(r - (16 << k), r));
    }
  }
};
