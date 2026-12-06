// s.back() must be the unique minimum
auto sais(const auto& s) {
  const int n = size(s), z = ranges::max(s) + 1;
  if (n == 1) return vec{0};
  vec<int> c(z); for (int x : s) c[x]++;
  partial_sum(ALL(c), begin(c));
  vec<int> sa(n); auto I = views::iota(0, n);
  vec<bool> t(n, true);
  for (int i = n - 1; i--; ) {
    t[i] = s[i] == s[i + 1] ? t[i + 1]
        : s[i] < s[i + 1];
  }
  auto is_lms = views::filter([&t](int x) {
    return x && t[x] && !t[x - 1]; });
  auto induce = [&] {
    for (auto x = c; int y : sa)
      if (y-- && !t[y]) sa[x[s[y] - 1]++] = y;
    for (auto x = c; int y : sa | views::reverse)
      if (y-- && t[y]) sa[--x[s[y]]] = y;
  };
  vec<int> lms, q(n); lms.reserve(n);
  for (auto x = c; int i : I | is_lms)
    q[i] = size(lms), lms.push_back(sa[--x[s[i]]] = i);
  induce(); vec<int> ns(size(lms));
  for (int j = n - 1, k = 0;
      int i : sa | views::drop(1) | is_lms) {
    int len = min({n - i, n - j, lms[q[i] + 1] - i});
    ns[q[i]] = k += lexicographical_compare(
        begin(s) + j, begin(s) + j + len,
        begin(s) + i, begin(s) + i + len);
    j = i;
  }
  fill(ALL(sa), 0); auto nsa = sais(ns);
  for (auto x = c; int y : nsa | views::reverse)
    y = lms[y], sa[--x[s[y]]] = y;
  return induce(), sa;
}
struct Suffix {
  // lcp[i] = LCP(sa[i - 1], sa[i])
  int n; vec<int> sa, lcp, rk;
  Suffix(const auto& str)
      : n(size(str)), lcp(n), rk(n) {
    vec<int> s(n + 1); // s[n] = 0;
    for (int i = 0; i < n; i++) s[i] = str[i] + 1;
    sa = sais(s), sa.erase(begin(sa));
    for (int i = 0; i < n; i++) rk[sa[i]] = i;
    for (int i = 0, h = 0; i < n; i++) {
      if (!rk[i]) { h = 0; continue; }
      int j = sa[rk[i] - 1];
      while (s[i + h] == s[j + h]) h++; // s[n] = 0
      lcp[rk[i]] = h ? h-- : 0;
    }
  }
//int queryLCP(int i, int j) {
//  auto [l, r] = minmax({rk[i] + 1, rk[j] + 1});
//  return lcp_range_min(l, r);
//}
};
