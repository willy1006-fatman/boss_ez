template <typename T> // maximum perfect matching
struct KM { // 0-based, remember to init edge weight
  int n; vec<vec<T>> w;
  vec<T> hl, hr, slk;
  vec<int> fl, fr, vl, vr, pre;
  queue<int> q;
  bool check(int x) {
    if (vl[x] = 1, ~fl[x])
      return q.push(fl[x]), vr[fl[x]] = 1;
    while (~x) swap(x, fr[fl[x] = pre[x]]);
    return 0;
  }
  void bfs(int s) {
    vl.assign(n, 0), vr.assign(n, 0);
    slk.assign(n, infty<T>), pre.assign(n, 0);
    while (!q.empty()) q.pop();
    q.push(s), vr[s] = 1;
    while (true) {
      T d;
      while (!q.empty()) {
        int y = q.front(); q.pop();
        for (int x = 0; x < n; x++) {
          d = hl[x] + hr[y] - w[x][y];
          if (!vl[x] && slk[x] >= d) {
            if (pre[x] = y, d) slk[x] = d;
            else if (!check(x)) return;
          }
        }
      }
      d = infty<T>;
      for (int x = 0; x < n; x++)
        if (!vl[x] && d > slk[x]) d = slk[x];
      for (int x = 0; x < n; x++) {
        if (vl[x]) hl[x] += d;
        else slk[x] -= d;
        if (vr[x]) hr[x] -= d;
      }
      for (int x = 0; x < n; x++)
        if (!vl[x] && !slk[x] && !check(x)) return;
    }
  }
  T solve() {
    fl.assign(n, -1), fr.assign(n, -1);
    hl.assign(n, 0), hr.assign(n, 0);
    for (int i = 0; i < n; i++)
      hl[i] = *max_element(ALL(w[i]));
    for (int i = 0; i < n; i++) bfs(i);
    T res = 0;
    for (int i = 0; i < n; i++) res += w[i][fl[i]];
    return res;
  }
  void add_edge(int a, int b, T wei) { w[a][b] = wei; }
  KM(int _n) : n(_n), w(n, vec<T>(n, -infty<T>)) {}
};