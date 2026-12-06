auto z_algo(const auto& s) {
  int n = size(s), l = 0, r = 0;
  vec<int> z(n);
  for (int i = 0; i < n; i++) {
    z[i] = max(min(z[i - l], r - i), 0);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
      l = i, r = i + z[i], z[i]++;
    }
  }
  return z;
}
