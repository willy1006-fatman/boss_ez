// [l, r, len]: l <= p <= r => s[p, p + 2 len) tandem
// O(n log n) triples; you may need to merge them
auto main_lorentz(const string &s) {
  vec<array<int, 3>> rep;
  auto dfs = [&](auto &f, string t, int o) -> void {
    int n = size(t), nu = n / 2, nv = n - nu;
    if (n < 2) return;
    string u = t.substr(0, nu), v = t.substr(nu),
        ru(rbegin(u), rend(u)), rv(rbegin(v), rend(v));
    f(f, u, o), f(f, v, o + nu);
    auto z1 = z_algo(ru), z2 = z_algo(v + '#' + u),
        z3 = z_algo(ru + '#' + rv), z4 = z_algo(v);
    auto g = [](vec<int> &z, int i) {
      return 0 <= i && i < ssize(z) ? z[i] : 0; };
    for (int c = 0; c < n; c++) {
      bool lf = c < nu;
      int l = lf ? nu - c : c - nu + 1,
          k1 = lf ? g(z1, l) : g(z3, nu + nv - l + 1),
          k2 = lf ? g(z2, nv + 1 + c) : g(z4, l),
          L = max(1, l - k2), R = min(l - lf, k1),
          b = o + c - (lf ? 0 : l - 1);
      if (L <= R) rep.push_back({b - R, b - L, l});
    }
  };
  dfs(dfs, s, 0);
  return rep;
}
