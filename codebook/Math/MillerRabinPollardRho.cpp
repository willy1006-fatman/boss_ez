// Deterministic for all n < 2^64. Pow: ModInt
bool is_prime(u64 n) {
  if (n < 3 || n % 2 == 0) return n == 2;
  auto f = [n](u128 a, u64 b) -> u64 {
    return a * b % n; };
  u64 s = countr_zero(n - 1);
  for (u64 a : {2, 325, 9375, 28178, 450775,
      9780504, 1795265022}) if ((a %= n)) {
    u64 x = Pow<u64>(a, n >> s, 1, f), i = s;
    while (x != 1 && x != n - 1 && --i) x = f(x, x);
    if (x != n - 1 && i != s) return false;
  }
  return true;
}
// prime factors of n >= 1, sorted
vec<u64> factorize(u64 n) {
  if (n == 1 || is_prime(n)) return vec<u64>(n > 1, n);
  static mt19937_64 rng(random_device{}());
  u64 g = n % 2 ? n : 2; // g == n: retry
  while (g == n && (g = 1))
    for (u64 len = 1, y = rng() % n, c = rng() % n;
        g == 1; len *= 2)
      for (u64 i = 0, x = y, p = 1; i < len && g == 1;)
        y = (u128(y) * y + c) % n,
        p = u128(p) * (max(x, y) - min(x, y)) % n,
        g = ++i % 64 && i < len ? 1 : gcd(p, n);
  auto l = factorize(g), r = factorize(n / g);
  l.insert(end(l), ALL(r)), ranges::sort(l); return l;
}
