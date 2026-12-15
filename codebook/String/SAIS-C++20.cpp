vec<int> sais(const auto &str) { // dense nonnegative
  vec<int> s(ALL(str)); int n = size(s);
  if (n <= 1) return vec<int>(n);
  vec<int> bucket(2 * ranges::max(s) + 3), id(n);
  vec<int> lms{n - 1}; s.push_back(-1);
  for (int i = n; i--;) { // low bit: 0 = L, 1 = S
    s[i] = 2 * s[i] + (2 * s[i] < s[i + 1]);
    bucket[s[i] + 1]++;
    if (!(s[i] & 1) && i + 1 < n && (s[i + 1] & 1))
      id[i + 1] = size(lms), lms.push_back(i + 1);
  }
  partial_sum(ALL(bucket), begin(bucket));
  auto induce = [&](const vec<int> &order) {
    vec<int> sa(n), head = bucket, tail = bucket;
    for (int x : order) sa[head[s[x]]++] = x;
    for (int i = 0; i < n; i++)
      if (int x = sa[i] - 1; x >= 0 && !(s[x] & 1))
        sa[head[s[x]]++] = x;
    for (int i = n; i--;)
      if (int x = sa[i] - 1; x >= 0 && (s[x] & 1))
        sa[--tail[s[x] + 1]] = x;
    return sa;
  };
  int m = ssize(lms) - 1, prev = n, rank = 0;
  if (!m) return induce(lms);
  vec<int> reduced(m + 1); // final rank 0
  for (int x : induce(lms)) if (id[x]) {
    int i = x, j = exchange(prev, x);
    while (s[i] == s[j] && (i == x || !id[i]))
      i++, j++;
    if (s[i] != s[j]) rank++;
    reduced[m - id[x]] = rank;
  }
  auto order = sais(reduced);
  for (int &i : order) i = lms[m - i];
  return induce(order);
}
struct Suffix {
  // RMQ q(lcp); lcp[i] = LCP(sa[i-1], sa[i])
  // ranks l <= r: l == r ? n-sa[l] : q.query(l+1,r+1)
  int n; vec<int> sa, lcp, rk;
  Suffix(const auto &str) : n(size(str)),
      sa(sais(str)), lcp(n), rk(n) {
    vec<int> s(ALL(str)); s.push_back(-1);
    for (int i = 0; i < n; i++) rk[sa[i]] = i;
    for (int i = 0, h = 0; i < n; i++) {
      if (!rk[i]) { h = 0; continue; }
      int j = sa[rk[i] - 1];
      while (s[i + h] == s[j + h]) h++;
      lcp[rk[i]] = h ? h-- : 0;
    }
  }
};
