// O(p^k + log^2 n), pk = p^k
i64 prod[MAXP];
i64 fac_no_p(i64 n, i64 p, i64 pk) {
  prod[0] = 1;
  for (int i = 1; i <= pk; i++)
    if (i % p) prod[i] = prod[i - 1] * i % pk;
    else prod[i] = prod[i - 1];
  i64 rt = 1;
  for (; n; n /= p) {
    rt = rt * mpow(prod[pk], n / pk, pk) % pk;
    rt = rt * prod[n % pk] % pk;
  }
  return rt;
} // (n! without factor p) % p^k