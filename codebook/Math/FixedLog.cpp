// log_{T::g} x mod P; O(sqrt P) build, O(log) query
template <class T> struct FixedLog {
  int P = T::mod, Q = P - 1, M = sqrt(P - 2) + 1;
  vec<int> lg = vec<int>(M + 1), lp = lg;
  int md(i64 v) const { return (v % Q + Q) % Q; }
  FixedLog() {
    int B = sqrt(25.0 * P) + 1; T z = 1;
    unordered_map<int, int> bs; // BSGS for p < 100
    for (int j = 0; j < B; j++, z *= T::g)
      bs.emplace(z.get(), j);
    for (int i = M; i > 1; i--) // lp: min prime factor
      for (int j = i; j <= M; j += i) lp[j] = i;
    for (int i = 2; i <= M; i++) if (lp[i] < i)
      lg[i] = md(i64(lg[lp[i]]) + lg[i / lp[i]]);
    else if (i < 100) { T y = i, gi = 1 / z; i64 k = 0;
      for (; !bs.count(y.get()); k += B) y *= gi;
      lg[i] = md(k + bs[y.get()]);
    } else { // i g^k = (p < 100)^e * y, y < i
      T z = i; i64 k = 0, r, y;
      do { y = (z *= T::g).get(), r = --k;
        for (int p = 2; p < 100; p++)
          while (y % p == 0) y /= p, r += lg[p];
      } while (y >= i);
      lg[i] = md(r + lg[y]);
    }
  }
  int operator()(T v) const { // v != 0
    i64 x = v.get(), r = 0;
    while (x > M) { // P = a x + b: x a = -b
      int a = P / x, b = P % x; // x (a + 1) = x - b
      if (2 * b <= x) r += Q / 2 - lg[a], x = b;
      else r -= lg[a + 1], x -= b;
    }
    return md(r + lg[x]);
  }
};
