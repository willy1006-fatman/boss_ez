// n! = p^e * r, p !| r; F(n) = {r % pk, e}, pk = p^k
// build O(p^k), query O(log_p n)
auto fac_no_p(i64 p, i64 pk) {
  vec<i64> f(pk + 1, 1);
  for (i64 i = 1; i <= pk; i++)
    f[i] = i % p ? f[i - 1] * i % pk : f[i - 1];
  return [=](i64 n) { // f[pk] = +-1
    i64 r = 1, e = 0;
    for (; n; n /= p, e += n) {
      r = r * f[n % pk] % pk;
      if (n / pk % 2) r = r * f[pk] % pk;
    }
    return pair{r, e};
  };
}
