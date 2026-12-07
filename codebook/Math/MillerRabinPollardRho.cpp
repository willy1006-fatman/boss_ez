// Deterministic for all n < 2^64.
bool is_prime(u64 n) {
  if (n < 3 || n % 2 == 0) return n == 2;
  Mont<u64> mo(n); u64 one = -n % n, neg = n - one;
  for (u64 a : {2, 325, 9375, 28178, 450775,
      9780504, 1795265022}) if ((a = mo.encode(a))) {
    u64 s = countr_zero(n - 1), i = s, x = one;
    for (u64 e = n >> s; e; e >>= 1, a = mo.mul(a, a))
      if (e & 1) x = mo.mul(x, a);
    while (x != one && x != neg && --i)
      x = mo.mul(x, x);
    if (x != neg && i != s) return false;
  }
  return true;
}
// prime factors of n >= 1, sorted
vec<u64> factorize(u64 n) {
  if (n == 1 || is_prime(n)) return vec<u64>(n > 1, n);
  static mt19937_64 rng(random_device{}());
  u64 g = n % 2 ? n : 2; // g == n: retry
  for (Mont<u64> mo(n | 1); g == n && (g = 1);)
    for (u64 len = 1, y = rng() % n, c = rng() % n;
        g == 1; len *= 2)
      for (u64 i = 0, x = y, p = 1; i < len && g == 1;)
        y = mo.add(mo.mul(y, y), c),
        p = mo.mul(p, mo.sub(x, y)),
        g = ++i % 64 && i < len ? 1 : gcd(p, n);
  auto l = factorize(g), r = factorize(n / g);
  l.insert(end(l), ALL(r)), ranges::sort(l); return l;
}
