template <int C = 26> struct AC { // build_fail!
  vec<array<int, C>> ch, to; vec<int> fail, cnt;
  // fail link tree: fail[i] -> i
  AC() { newnode(); }
  int newnode() {
    ch.push_back({}), to.push_back({});
    fail.push_back(0), cnt.push_back(0);
    return ssize(fail) - 1;
  }
  int insert(const auto& s) {
    int now = 0;
    for (auto c : s) {
      if (!ch[now][c - 'a'])
        ch[now][c - 'a'] = newnode();
      now = ch[now][c - 'a'];
    }
    cnt[now]++; return now;
  }
  void build_fail() {
    queue<int> q;
    for (int i = 0; i < C; i++) if (ch[0][i])
      q.push(ch[0][i]), to[0][i] = ch[0][i];
    while (!q.empty()) {
      int v = q.front(); q.pop();
      for (int i = 0; i < C; i++) {
        if (!ch[v][i]) to[v][i] = to[fail[v]][i];
        else {
          int u = ch[v][i], k = fail[v];
          while (k && !ch[k][i]) k = fail[k];
          if (ch[k][i]) k = ch[k][i];
          fail[u] = k, cnt[u] += cnt[k], to[v][i] = u;
          q.push(u);
        }
      }
    }
  }
  // int match(string &s) {
  //   int now = 0, ans = 0;
  //   for (char c : s) {
  //     now = to[now][c - 'a'];
  //     ans += cnt[now];
  //   }
  //   return ans;
  // }
};
