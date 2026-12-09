// log_g x mod prime P in O(1), g = T::g prim. root
// x = a/b: |a| <= 2P/n, b <= n (Farey neighbor)
// build ~O(P^(2/3)); T = Mint<0> for runtime P
template <class T> struct FixedLog {
  int P = T::mod, H = (P - 1) / 2, n = cbrt(P);
  int N2 = n * n, L = 2 * (P / n) + 2;
  vec<pair<int, int>> F; vec<int> id, lg;
  int md(i64 v) const {
    v %= P - 1; return int(v < 0 ? v + P - 1 : v); }
  FixedLog() {
    if (P < 1 << 21) { // small: brute force
      lg.resize(P); T z = 1;
      for (int i = 0; i < P - 1; i++, z *= T::g)
        lg[z.get()] = i;
      return; }
    for (int a = 0, b = 1, c = 1, d = n; ; ) {
      F.emplace_back(a, b); if (a == b) break;
      int k = (n + b) / d;
      tie(a, b, c, d) =
          tuple(c, d, k * c - a, k * d - b);
    }
    id.resize(N2 + 1); // id[k]: last j, F[j] <= k/n^2
    for (int k = 0, j = 0; k <= N2; id[k++] = j)
      for (; j + 1 < ssize(F); j++) {
        auto [c, b] = F[j + 1];
        if (i64(c) * N2 > i64(k) * b) break; }
    vec<int> lp(L), pr; lg.resize(L);
    for (int i = 2; i < L; i++) {
      if (!lp[i]) lp[i] = i, pr.push_back(i);
      for (int p : pr) {
        if (p > lp[i] || i64(i) * p >= L) break;
        lp[i * p] = p; }
    } // primes < R: BSGS; q >= R: q (P/q) = -(P%q)
    int R = sqrt(P) + 1;
    int Q = lower_bound(ALL(pr), R) - begin(pr);
    int B = sqrt(1.0 * P * Q) + 1;
    vec<pair<int, int>> bs(B); T z = 1;
    for (int j = 0; j < B; j++, z *= T::g)
      bs[j] = {z.get(), j};
    ranges::sort(bs); const T gi = T(1) / z; // g^-B
    for (int t = 0; t < Q; t++) {
      T y = pr[t];
      for (int i = 0; ; i++, y *= gi) {
        int v = y.get();
        auto it = lower_bound(ALL(bs), pair(v, 0));
        if (it != end(bs) && it->first == v) {
          lg[pr[t]] = md(i64(i) * B + it->second);
          break; }
      }
    }
    for (int i = 2; i < L; i++) {
      int p = lp[i];
      if (p != i) lg[i] = md(i64(lg[p]) + lg[i / p]);
      else if (i >= R)
        lg[i] = md(i64(H) + lg[P % i] - lg[P / i]);
    }
  }
  int operator()(T x) const { // x != 0
    if (F.empty()) return lg[x.get()];
    const i64 v = x.get();
    int j = id[v * N2 / P];
    if (auto [c, b] = F[j + 1]; i64(c) * P <= v * b)
      j++;
    auto [c1, b1] = F[j]; auto [c2, b2] = F[j + 1];
    if (b1 > b2) c1 = c2, b1 = b2;
    int a = b1 * v - i64(c1) * P;
    i64 r = a > 0 ? lg[a] : lg[-a] + H;
    return md(r - lg[b1]);
  }
};
