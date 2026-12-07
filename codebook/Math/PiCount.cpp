// #primes <= n, O(n^(3/4) / log n): odd-only Lucy
// for p <= n^(1/4), then fix x = q * y, q, y > n^(1/4)
i64 pi_count(i64 n) {
  if (n < 2) return 0;
  i64 r = sqrtl(n), s = (r + 1) / 2, c = 0;
  vec<i64> lo(s), ro(s), hi(s); vec<char> out(r + 1);
  auto S = [&](i64 v) { return lo[(v - 1) / 2]; };
  for (i64 i = 0; i < s; i++) lo[i] = i,
    ro[i] = 2 * i + 1, hi[i] = (n / ro[i] - 1) / 2;
  for (i64 p = 3; p * p <= r; p += 2) if (!out[p]) {
    for (i64 i = p; i <= r; i += 2 * p) out[i] = 1;
    for (i64 k = 0, e = exchange(s, 0); k < e; k++)
      if (i64 m = ro[k], d = m * p; !out[m])
        hi[s] = hi[k] + c - (d <= r ? hi[S(d) - c]
            : S(n / d)), ro[s++] = m;
    for (i64 i = (r - 1) / 2, j = (r / p - 1) | 1;
        j >= p; j -= 2)
      for (i64 x = S(j) - c, e = j * p / 2; i >= e;)
        lo[i--] -= x;
    c++;
  }
  for (i64 l = 1; l < s; l++) {
    i64 m = n / ro[l], e = S(m / ro[l]) - c;
    hi[0] -= hi[l] - c - l + 1;
    for (i64 k = l + 1; k <= e; k++)
      hi[0] += S(m / ro[k]) - c - l + 1;
  }
  return hi[0] + 1;
}
