// members of struct Poly
static vec<Poly> Tree(const Poly& x, int n) {
  // leaves 1 - x_i X (x_i=0 past size(x)); q[1] = prod
  vec<Poly> q(2 * n);
  For(i, 0, n)
    q[n + i] = {1, -(i < ssize(x) ? x[i] : T())};
  for (int i = n; --i; )
    q[i] = Mul(q[2 * i], q[2 * i + 1]);
  return q;
}
Poly Eval(const Poly& x, vec<Poly> q = {}) const {
  auto& f = *this; // q = Tree(x, n), n >= size(f)
  if (empty(x)) return {};
  if (empty(q)) q = Tree(x, max(ssize(x), ssize(f)));
  const int n = size(q) / 2;
  q[1] = MulT(f, q[1].Inv(), n);
  For(i, 1, n) {
    auto &L = q[2 * i], &R = q[2 * i + 1], l = L;
    L = MulT(q[i], R, size(L));
    R = MulT(q[i], l, size(R));
  }
  Poly ans(size(x));
  for (int i = 0; T& v : ans) v = q[n + i++][0];
  return ans;
}
friend Poly Interpolate(const Poly& x, const Poly& y) {
  // distinct x, returns deg < n
  const int n = size(x);
  if (n == 0) return {};
  // r: sum w_i q / (1 - x_i X) = rev(answer)
  auto q = Tree(x, n); vec<Poly> r(2 * n);
  auto w = Rev(q[1]).Derivative().Eval(x, q); // M'(x)
  For(i, 0, n) r[n + i] = {y[i] / w[i]};
  for (int i = n; --i; ) {
    r[i] = Mul(r[2 * i], q[2 * i + 1]);
    auto b = Mul(r[2 * i + 1], q[2 * i]);
    for (int j = 0; T x : b) r[i][j++] += x;
  }
  return Rev(r[1]);
}
