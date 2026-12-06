auto build_fail(const auto& s) {
  vec<int> f(ssize(s) + 1, 0);
  int k = 0;
  for (int i = 1; i < ssize(s); i++) {
    while (k && s[k] != s[i]) k = f[k];
    if (s[k] == s[i]) k++;
    f[i + 1] = k;
  }
  return f;
}
int match(const auto& s, const auto& t) { // |t| > 0
  vec<int> f = build_fail(t);
  int k = 0, ans = 0;
  for (int i = 0; i < ssize(s); i++) {
    while (k && s[i] != t[k]) k = f[k];
    if (s[i] == t[k]) k++;
    if (k == ssize(t)) ans++, k = f[k];
  }
  return ans;
}