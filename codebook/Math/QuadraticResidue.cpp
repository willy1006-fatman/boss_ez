// 0 <= n < P, P prime, -1 if none
int QuadraticResidue(int n, int P) {
  if (P == 2 || n == 0) return n;
  auto pw = [P](i64 x, int e) {
    i64 r = 1;
    for (; e; e >>= 1, x = x * x % P)
      if (e & 1) r = r * x % P;
    return r;
  };
  if (pw(n, (P - 1) / 2) != 1) return -1;
  static mt19937 rnd(7122); i64 z = 1, w;
  while (pw(w = (z * z - n + P) % P,
          (P - 1) / 2) != P - 1)
    z = rnd() % P;
  const auto M = [P, w](auto &u, auto &v) {
    auto [a, b] = u; auto [c, d] = v;
    return make_pair((a * c + b * d % P * w) % P,
        (a * d + b * c) % P);
  };
  pair<i64, i64> r(1, 0), e(z, 1);
  for (int q = (P + 1ll) / 2; q; q >>= 1, e = M(e, e))
    if (q & 1) r = M(r, e);
  return int(r.first);
}
