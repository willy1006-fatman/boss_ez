template <int C = 26> struct AC { // build_fail!
  vec<array<int, C>> ch; vec<int> fail, cnt;
  // fail link tree: fail[i] -> i
  // after build_fail, ch[v][c] is the goto edge
  AC() { newnode(); }
  int newnode() {
    ch.push_back({}), fail.push_back(0);
    cnt.push_back(0); return ssize(cnt) - 1;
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
    for (int i = 0; i < C; i++)
      if (ch[0][i]) q.push(ch[0][i]);
    while (!q.empty()) {
      int v = q.front(); q.pop();
      for (int i = 0; i < C; i++) {
        int &u = ch[v][i], f = ch[fail[v]][i];
        if (!u) u = f;
        else fail[u] = f, cnt[u] += cnt[f], q.push(u);
      }
    }
  }
  // int match(string &s) {
  //   int now = 0, ans = 0;
  //   for (char c : s) {
  //     now = ch[now][c - 'a'];
  //     ans += cnt[now];
  //   }
  //   return ans;
  // }
};
