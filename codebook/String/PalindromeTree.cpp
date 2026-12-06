template <class Ch = array<int, 26>> struct PAM {
  vec<Ch> ch; // or map<int, int> for big alphabets
  vec<int> cnt, fail, len;
  // 0 -> even root, 1 -> odd root
  PAM() {
    newnode(), newnode(), fail[0] = 1, len[1] = -1; }
  int newnode() {
    ch.push_back(Ch{}), cnt.push_back(0);
    fail.push_back(0), len.push_back(0);
    return ssize(len) - 1;
  }
  void build(const auto& s) {
    int lst = 1;
    for (int i = 0; i < ssize(s); i++) {
      auto ok = [&](int x) {
        int j = i - len[x] - 1;
        return j >= 0 && s[j] == s[i];
      };
      while (!ok(lst)) lst = fail[lst];
      if (!ch[lst][s[i] - 'a']) {
        int idx = newnode();
        len[idx] = len[lst] + 2;
        int now = fail[lst];
        while (!ok(now)) now = fail[now];
        fail[idx] = ch[now][s[i] - 'a'];
        ch[lst][s[i] - 'a'] = idx;
      }
      lst = ch[lst][s[i] - 'a'], cnt[lst]++;
    }
  }
  void build_count() {
    for (int i = ssize(fail) - 1; i > 1; i--)
      cnt[fail[i]] += cnt[i];
  }
};
