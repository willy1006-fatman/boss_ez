// 64-ary bitset tree on [0, n), O(log_64 n) per op
// next(x): min >= x, prev(x): max <= x, -1 if none
struct FastSet {
  vec<vec<u64>> a;
  FastSet(int n) {
    do a.emplace_back(n = n / 64 + 1); while (n > 1);
  }
  bool has(int x) {
    return a[0][x >> 6] >> (x & 63) & 1; }
  void insert(int x) {
    for (auto &v : a)
      v[x >> 6] |= 1ull << (x & 63), x >>= 6;
  }
  void erase(int x) {
    for (auto &v : a)
      if (v[x >> 6] &= ~(1ull << (x & 63))) break;
      else x >>= 6;
  }
  int next(int x) {
    for (int h = 0; h < ssize(a); h++, x = x / 64 + 1)
      if (u64 d = a[h][x >> 6] >> (x & 63)) {
        for (x += countr_zero(d); h--;)
          x = x << 6 | countr_zero(a[h][x]);
        return x;
      }
    return -1;
  }
  int prev(int x) {
    for (int h = 0; h < ssize(a) && x >= 0;
        h++, x = (x >> 6) - 1)
      if (u64 d = a[h][x >> 6] << (63 - (x & 63))) {
        for (x -= countl_zero(d); h--;)
          x = x << 6 | (63 - countl_zero(a[h][x]));
        return x;
      }
    return -1;
  }
};
