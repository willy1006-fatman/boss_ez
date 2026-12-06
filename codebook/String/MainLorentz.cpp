// [l, r, len]: p in [l, r] => s[p, p + len * 2] tandem
// you might need to compress manually
auto main_lorentz(const string& _s) {
  vec<array<int, 3>> rep;
  auto dfs = [&](auto self, const string& s, int sft)
      -> void {
    int n = size(s);
    if (n < 2) return;
    int nu = n / 2, nv = n - nu;
    string u = s.substr(0, nu), v = s.substr(nu);
    string ru(u.rbegin(), u.rend()),
        rv(v.rbegin(), v.rend());
    self(self, u, sft), self(self, v, sft + nu);
    auto z1 = z_algo(ru), z2 = z_algo(v + '#' + u),
        z3 = z_algo(ru + '#' + rv), z4 = z_algo(v);
    auto get_z = [](vec<int>& z, int i) {
      return 0 <= i && i < ssize(z) ? z[i] : 0; };
    auto add_rep = [&](bool left, int c, int l, int k1,
        int k2) {
      int L = max(1, l - k2), R = min(l - left, k1);
      if (L > R) return;
      int b = sft + c - (left ? 0 : l - 1);
      rep.push_back({b - R, b - L, l});
    };
    for (int cntr = 0; cntr < n; cntr++) {
      int l, k1, k2;
      if (cntr < nu) {
        l = nu - cntr;
        k1 = get_z(z1, nu - cntr);
        k2 = get_z(z2, nv + 1 + cntr);
      } else {
        l = cntr - nu + 1;
        k1 = get_z(z3, nu + 1 + nv - 1 - (cntr - nu));
        k2 = get_z(z4, (cntr - nu) + 1);
      }
      if (k1 + k2 >= l) {
        add_rep(cntr < nu, cntr, l, k1, k2);
      }
    }
  };
  dfs(dfs, _s, 0);
  return rep;
}
