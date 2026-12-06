// x + yi; T must hold products of norms
template <class T = i128> struct GI {
  T x, y;
  T norm() const { return x * x + y * y; }
  GI conj() const { return {x, -y}; }
  bool operator==(const GI&) const = default;
  friend GI operator+(GI a, GI b) {
    return {a.x + b.x, a.y + b.y}; }
  friend GI operator-(GI a, GI b) {
    return {a.x - b.x, a.y - b.y}; }
  friend GI operator*(GI a, GI b) {
    return {a.x * b.x - a.y * b.y,
        a.x * b.y + a.y * b.x}; }
  friend GI operator/(GI a, GI b) { // nearest
    GI c = a * b.conj(); T n = b.norm();
    auto f = [&](T v) {
      return (v < 0 ? v - n / 2 : v + n / 2) / n; };
    return {f(c.x), f(c.y)}; }
  friend GI operator%(GI a, GI b) {
    return a - a / b * b; } // norm <= norm(b) / 2
  friend GI gcd(GI a, GI b) {
    return b == GI{} ? a : gcd(b, a % b); }
};
// p = 2 or prime p % 4 = 1: pi with norm(pi) = p
GI<> split_prime(u64 p) {
  if (p == 2) return {1, 1};
  static mt19937_64 rng(7122);
  auto pw = [p](u128 a, u64 e) {
    u128 r = 1;
    for (; e; e >>= 1, a = a * a % p)
      if (e & 1) r = r * a % p;
    return r; };
  u128 x; // x^2 = -1, then pi = gcd(p, x + i)
  do x = pw(rng() % p, p / 4);
  while (x * x % p != p - 1);
  return gcd(GI<>{p, 0}, GI<>{i128(x), 1});
}
// all z: norm(z) = n >= 1, x > 0, y >= 0, one per
// associate class); for a, b >= 0 add (0, x) if y = 0
vec<GI<>> norm_eq(u64 n) {
  vec<GI<>> r{{1, 0}};
  auto f = factorize(n);
  for (size_t i = 0, j = 0; i < size(f); i = j) {
    u64 p = f[i];
    while (j < size(f) && f[j] == p) j++;
    int e = j - i, lo = 0;
    GI<> q{p, 0};
    if (p % 4 == 3) {
      if (e % 2) return {};
      e /= 2, lo = e;
    } else {
      q = split_prime(p), lo = p == 2 ? e : 0;
    }
    vec<GI<>> qk{{1, 0}}, nr;
    for (int k = 0; k < e; k++)
      qk.push_back(qk.back() * q);
    for (auto c : r) { // c = z * conj(q)^(e-k)
      for (int k = e; k >= lo; k--) {
        nr.push_back(c * qk[k]), c = c * q.conj();
      }
    }
    swap(r, nr);
  }
  for (auto& z : r) {
    while (z.x <= 0 || z.y < 0) z = z * GI<>{0, 1};
  }
  return r;
}
