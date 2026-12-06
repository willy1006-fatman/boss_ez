// set on [0, 2^N), top N > 6; insert/erase checked;
// next(x): >= x or 1 << 30; prev(x): < x or -1
template <int N, class = void> struct veb {
  static const int M = N >> 1, K = (1 << M) - 1;
  veb<M> ch[1 << (N - M)]; veb<N - M> aux;
  int mn = 1 << 30, mx = -1;
  bool empty() { return mx < 0; }
  int min() { return mn; } int max() { return mx; }
  bool have(int x) {
    return x == mn || ch[x >> M].have(x & K); }
  void insert_in(int x) { // x absent
    if (empty()) return void(mn = mx = x);
    if (x < mn) swap(x, mn);
    if (x > mx) mx = x;
    if (ch[x >> M].empty()) aux.insert_in(x >> M);
    ch[x >> M].insert_in(x & K);
  }
  void erase_in(int x) { // x present
    if (mn == mx) return mn = 1 << 30, mx = -1, void();
    if (x == mn)
      mn = x = aux.min() << M | ch[aux.min()].min();
    ch[x >> M].erase_in(x & K);
    if (ch[x >> M].empty()) aux.erase_in(x >> M);
    if (x == mx) mx = aux.empty() ? mn
        : aux.max() << M | ch[aux.max()].max();
  }
  void insert(int x) { if (!have(x)) insert_in(x); }
  void erase(int x) { if (have(x)) erase_in(x); }
  int next(int x) {
    if (x > mx) return 1 << 30;
    if (x <= mn) return mn;
    int i = x >> M, j = x & K;
    if (j > ch[i].max()) i = aux.next(i + 1), j = 0;
    return i << M | ch[i].next(j);
  }
  int prev(int x) {
    if (x <= mn) return -1;
    if (x > mx) return mx;
    int i = x >> M, j = x & K;
    if (j > ch[i].min()) return i << M | ch[i].prev(j);
    i = aux.prev(i);
    return i < 0 ? mn : i << M | ch[i].max();
  }
};
template <int N> struct veb<N, enable_if_t<N <= 6>> {
  u64 a = 0;
  bool empty() { return !a; }
  int min() { return countr_zero(a); }
  int max() { return bit_width(a) - 1; }
  bool have(int x) { return a >> x & 1; }
  void insert_in(int x) { a |= 1ull << x; }
  void erase_in(int x) { a &= ~(1ull << x); }
  int next(int x) { return countr_zero(a >> x << x); }
  int prev(int x) {
    return bit_width(a & ((1ull << x) - 1)) - 1; }
};
