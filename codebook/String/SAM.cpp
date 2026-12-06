template <class Ch = array<int, 26>> struct SAM {
  vec<Ch> ch; // or map<int, int> for big alphabets
  vec<int> len, link, pos, cnt;
  // node -> strings with the same endpos set
  // length in range [len(link) + 1, len]
  // node's endpos set -> pos in the subtree of node
  // link -> longest suffix with different endpos set
  // len  -> longest suffix
  // pos  -> end position
  // cnt  -> size of endpos set
  SAM() { newnode(), link[0] = -1; }
  int newnode() {
    ch.push_back(Ch{}), len.push_back(0);
    link.push_back(0), pos.push_back(0);
    cnt.push_back(0); return ssize(len) - 1;
  }
  void build(const auto& s) {
    int lst = 0;
    for (int i = 0; i < ssize(s); i++) {
      auto c = s[i];
      int cur = newnode();
      len[cur] = len[lst] + 1, pos[cur] = i + 1;
      int p = lst;
      while (~p && !ch[p][c - 'a'])
        ch[p][c - 'a'] = cur, p = link[p];
      if (p == -1) link[cur] = 0;
      else {
        int q = ch[p][c - 'a'];
        if (len[p] + 1 == len[q]) {
          link[cur] = q;
        } else {
          int nxt = newnode();
          len[nxt] = len[p] + 1, link[nxt] = link[q];
          pos[nxt] = 0; ch[nxt] = ch[q];
          while (~p && ch[p][c - 'a'] == q)
            ch[p][c - 'a'] = nxt, p = link[p];
          link[q] = link[cur] = nxt;
        }
      }
      cnt[cur]++, lst = cur;
    }
  }
  // void build_count() {
  //   vec<int> p(ssize(len));
  //   iota(ALL(p), 0);
  //   sort(ALL(p),
  //     [&](int i, int j) {return len[i] > len[j];});
  //   for (int i = 0; i < ssize(p); i++)
  //     if (~link[p[i]]) cnt[link[p[i]]] += cnt[p[i]];
  // }
};
