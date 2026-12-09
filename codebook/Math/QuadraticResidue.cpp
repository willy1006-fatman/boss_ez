// 0 <= n < P, P prime, -1 if none. Pow: ModInt
int QuadraticResidue(int n, int P) {
  if (P == 2 || n == 0) return n;
  auto f = [P](i64 a, i64 b) { return a * b % P; };
  if (Pow<i64>(n, (P - 1) / 2, 1, f) != 1) return -1;
  static mt19937 rnd(7122); i64 z = 1, w;
  while (Pow<i64>(w = (z * z - n + P) % P,
          (P - 1) / 2, 1, f) != P - 1)
    z = rnd() % P;
  using T = pair<i64, i64>; // a + b sqrt(w)
  auto M = [P, &w](T u, T v) {
    auto [a, b] = u; auto [c, d] = v;
    return T((a * c + b * d % P * w) % P,
        (a * d + b * c) % P);
  };
  T r = Pow<T>({z, 1}, (P + 1LL) / 2, {1, 0}, M);
  return int(r.first);
}
