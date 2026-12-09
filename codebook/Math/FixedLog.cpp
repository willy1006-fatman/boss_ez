// log_g x mod prime P, g = T::g primitive root
// build ~O(sqrt P), query O(log P); T = Mint<0> ok
template <class T, int S = 100> struct FixedLog {
  int P = T::mod, H = (P - 1) / 2;
  int M = min<i64>(sqrt(P) + 1, P - 1); // lg[<= M]
  vec<int> lg = vec<int>(M + 1), lp = lg, sm;
  int md(i64 v) const {
    v %= P - 1; return int(v < 0 ? v + P - 1 : v); }
  FixedLog() {
    for (int i = 2; i <= M; i++) if (!lp[i]) {
      if (i <= S) sm.push_back(i);
      for (int j = i; j <= M; j += i)
        if (!lp[j]) lp[j] = i;
    } // primes <= S: multi-target BSGS
    int B = sqrt(1.0 * P * size(sm)) + 1;
    vec<pair<int, int>> bs(B); T z = 1;
    for (int j = 0; j < B; j++, z *= T::g)
      bs[j] = {z.get(), j};
    ranges::sort(bs); const T gi = T(1) / z;
    for (int p : sm) {
      T y = p;
      for (i64 i = 0; ; i += B, y *= gi) {
        int v = y.get();
        auto it = lower_bound(ALL(bs), pair(v, 0));
        if (it != end(bs) && it->first == v) {
          lg[p] = md(i + it->second); break; }
      }
    } // other primes i: find smooth i g^k
    for (int i = 2; i <= M; i++) {
      if (int p = lp[i]; p != i) {
        lg[i] = md(i64(lg[p]) + lg[i / p]); continue; }
      if (i <= S) continue;
      T z = i;
      for (int k = 1; ; k++) {
        z *= T::g; int y = z.get(); i64 r = -k;
        for (int p : sm)
          while (y % p == 0) y /= p, r += lg[p];
        if (y > M) continue;
        while (y > 1 && lp[y] < i)
          r += lg[lp[y]], y /= lp[y];
        if (y == 1) { lg[i] = md(r); break; }
      }
    }
  }
  int operator()(T v) const { // v != 0
    int x = v.get(); i64 r = 0;
    while (x > M) { // P = a x + b, x a = -b
      int a = P / x, b = P % x; // x (a+1) = x - b
      if (2 * b <= x) r += H - lg[a], x = b;
      else r -= lg[a + 1], x -= b;
    }
    return md(r + lg[x]);
  }
};
