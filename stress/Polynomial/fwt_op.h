#pragma once
// needs DefaultCode (vec, i64); included by stress/Polynomial/Fwt.cpp and verify/
// FWT_OP filled in from the comments of Fwt.cpp (uses its x, y), mod 998244353;
// fwt_mode: 0 and, 1 or, 2 xor
constexpr int MD = 998244353, I2 = (MD + 1) / 2;
inline int fwt_mode = 0;
inline void fwt_op(int &x, int &y, bool inv) {
  int X = x, Y = y;
  if (fwt_mode == 0) x = (X + i64(inv ? MD - Y : Y)) % MD;      // x += y * (1, -1)
  else if (fwt_mode == 1) y = (Y + i64(inv ? MD - X : X)) % MD; // y += x * (1, -1)
  else {                                                        // (x+y, x-y) * (1, 1/2)
    x = (X + Y) % MD, y = (X - Y + MD) % MD;
    if (inv) x = i64(x) * I2 % MD, y = i64(y) * I2 % MD;
  }
}
#define FWT_OP fwt_op(x, y, inv), a[j ^ (1 << i)] = x, a[j] = y
#include "../build/Fwt_hook.cpp"
// c = a * b under and / or / xor; subs_conv done as its comment says
inline vec<int> bit_conv(vec<int> a, vec<int> b, int mode) {
  fwt_mode = mode; fwt(a), fwt(b);
  for (int i = 0; i < ssize(a); i++) a[i] = i64(a[i]) * b[i] % MD;
  fwt(a, true); return a;
}
inline vec<int> subset_conv(const vec<int> &a, const vec<int> &b) {
  int N = ssize(a), n = __lg(N); fwt_mode = 1;
  vec f(n + 1, vec<int>(N)), g = f, h = f;
  for (int i = 0; i < N; i++) f[popcount(unsigned(i))][i] = a[i], g[popcount(unsigned(i))][i] = b[i];
  for (int k = 0; k <= n; k++) fwt(f[k]), fwt(g[k]);
  for (int k = 0; k <= n; k++) for (int l = 0; k + l <= n; l++)
    for (int i = 0; i < N; i++) h[k + l][i] = (h[k + l][i] + i64(f[k][i]) * g[l][i]) % MD;
  vec<int> c(N);
  for (int k = 0; k <= n; k++) fwt(h[k], true);
  for (int i = 0; i < N; i++) c[i] = h[popcount(unsigned(i))][i];
  return c;
}
