// c_i = sum_{j | k = i, j & k = 0} a_j b_k mod P
// O(n^2 2^n); f[i][r]: rank r stored contiguously
using U = unsigned; constexpr U P = 998244353;
using R = array<U, 21>; // n <= 20
void ranked_zeta(R *f, int N, int n, bool inv) {
  if (N == 1) return; // recursive: cache friendly
  N /= 2, ranked_zeta(f, N, n, inv);
  ranked_zeta(f + N, N, n, inv);
  for (int j = 0; j < N; j++)
    for (int r = 0; r <= n; r++) {
      U &y = f[N + j][r], x = f[j][r];
      U t = inv ? y + P - x : y + x;
      y = min(t, t - P);
    }
}
vec<U> subset_conv(const vec<U> &a, const vec<U> &b) {
  int N = size(a), n = __lg(N); vec<R> f(N), g(N);
  for (int i = 0; i < N; i++)
    f[i][popcount(U(i))] = a[i],
    g[i][popcount(U(i))] = b[i];
  ranked_zeta(&f[0], N, n, 0);
  ranked_zeta(&g[0], N, n, 0);
  for (int i = 0; i < N; i++) {
    int p = popcount(U(i)); R h{};
    for (int s = p; s <= min(n, 2 * p); s++) {
      u64 v = 0, C = 16ULL * P * P;
      for (int k = max(0, s - p); k <= min(s, p); k++)
        if ((v += u64(f[i][k]) * g[i][s - k]) >= C)
          v -= C;
      h[s] = v % P;
    }
    f[i] = h;
  }
  ranked_zeta(&f[0], N, n, 1);
  vec<U> c(N);
  for (int i = 0; i < N; i++)
    c[i] = f[i][popcount(U(i))];
  return c;
}
