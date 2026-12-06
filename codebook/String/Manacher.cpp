// ret[j] (0 <= j < 2N-1) = longest palindrome centered
// at t[j/2] (j even) or between its neighbors (j odd)
auto manacher(const auto& t) {
  vec<int> s(1, -1);
  for (auto c : t) s.push_back(c), s.push_back(-1);
  int l = 0, r = 0, n = size(s);
  vec<int> z(n);
  for (int i = 0; i < n; i++) {
    z[i] = r > i ? min(z[2 * l - i], r - i) : 1;
    while (i - z[i] >= 0 && i + z[i] < n &&
        s[i + z[i]] == s[i - z[i]]) {
      z[i]++;
    }
    if (z[i] + i > r) l = i, r = z[i] + i;
  }
  for (int i = 0; i < n; i++)
    z[i] = (z[i] - (i & 1)) / 2 * 2 + (i & 1);
  return vec<int>(begin(z) + 1, end(z) - !empty(t));
}
