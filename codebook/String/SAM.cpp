template <class Ch = array<int, 26>> struct SAM {
  vec<Ch> ch = vec<Ch>(1); // or map<int, int>
  vec<int> len{0}, link{-1}, pos{0}, cnt{0};
  // State v covers lengths (len[link[v]], len[v]].
  int add(int p, int c) {
    int q = ch[p][c], new_len = len[p] + 1;
    if (len[q] == new_len) return q;
    int cur = size(len);
    if (q) ch.push_back(ch[q]); // clone q
    else ch.emplace_back();
    len.push_back(new_len), link.push_back(link[q]);
    pos.push_back(0), cnt.push_back(0);
    for (; p >= 0 && ch[p][c] == q; p = link[p])
      ch[p][c] = cur;
    if (q) link[q] = cur;
    else link[cur] = p < 0 ? 0 : add(p, c);
    return cur;
  }
  void build(const auto &s) { // once per string
    for (int p = 0, i = 0; i < ssize(s); i++)
      p = add(p, s[i] - 'a'), pos[p] = i + 1, cnt[p]++;
  }
  void build_count() { // once after all builds
    vec<int> ord(size(len)); iota(ALL(ord), 0);
    ranges::sort(ord, greater{}, [&](int x) {
      return len[x]; });
    for (int x : ord) if (x) cnt[link[x]] += cnt[x];
  }
};
