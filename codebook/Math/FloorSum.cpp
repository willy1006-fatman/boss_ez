// sum_{i<n} floor((a*i+b)/m), any sign of a, b
// 0 <= n < 2^32, 0 < m < 2^32, O(log m)
i64 floor_sum(i64 n, i64 m, i64 a, i64 b) {
  u64 r = 0;
  for (u64 y;; n = y / m, b = y % m, swap(a, m)) {
    i64 p = a / m - (a % m < 0),
        q = b / m - (b % m < 0);
    r += u64(n) * (n - 1) / 2 * p + u64(n) * q;
    a -= p * m, b -= q * m;
    if ((y = u64(a) * n + b) < u64(m)) return r;
  }
}
