// baluteshih, max weight, w > 0, n = dummy
// 0-based, match[u] = -1 if unmatched
template <class T> struct WeightGraph {
  int n, N, m; vec<int> top, match, src, side;
  vec<T> lab; vec<vec<T>> w;
  vec<vec<int>> endpt, cycle;
  WeightGraph(int z) : n(z), N(n + n / 2 + 1), lab(N),
      w(n + 1, vec<T>(n + 1)), endpt(N, vec<int>(N)),
      cycle(N) {
    for (int i = 0; i <= n; i++)
      fill_n(begin(endpt[i]), n + 1, i);
  }
  void add_edge(int x, int y, T c) {
    if (x != y) w[x][y] = w[y][x] = max(w[x][y], c); }
  T slack(int x, int y) {
    int u = endpt[x][y], v = endpt[y][x];
    return lab[u] + lab[v] - 2 * w[u][v]; }
  // src: best outer neighbor, or parent if inner
  void mark(int x, int a) { // outer 1, inner -1
    side[x] = a, src[x] = -1;
    for (int y = 0; y < m; y++)
      if (top[y] == y && x != y && a + side[y] > 0) {
        int u = a ? x : y, v = a ? y : x;
        if (src[v] < 0 || slack(u, v) <
            slack(src[v], v)) src[v] = u;
      }
  }
  void set_top(int x, int b) {
    top[x] = b; for (int y : cycle[x]) set_top(y, b); }
  int open(int x, int y) {
    auto &a = cycle[x]; top[x] = -1;
    for (int u : a) set_top(u, u);
    int k = find(ALL(a), top[endpt[x][y]]) - begin(a);
    if (k % 2) reverse(begin(a) + 1, end(a)),
        k = ssize(a) - k;
    return k;
  }
  void pair_up(vec<int> &a, int k) {
    for (int i = 0; i < k; i++)
      if (a[i] != n) pair_to(a[i], a[i ^ 1]); }
  void pair_to(int x, int y) {
    match[x] = y == n ? -1 : endpt[y][x];
    if (x < n) return;
    auto &a = cycle[x]; int k = open(x, y);
    pair_up(a, k), pair_to(a[k], y);
    rotate(begin(a), begin(a) + k, end(a));
    set_top(x, x);
  }
  int adjust() { // next tight edge or zero blossom
    int v = n; T delta = slack(src[n], n);
    for (int x = 0; x < m; x++) if (top[x] == x) {
      bool inner = side[x] < 0;
      if (inner ? x <= n : src[x] < 0) continue;
      T d = inner ? lab[x] :
          slack(src[x], x) / (1 + side[x]);
      // Ties: dummy first, then exposed vertices.
      bool prefer = v != n && !side[x] && match[x] < 0;
      if (d < delta || (d == delta && prefer))
        delta = d, v = x;
    }
    for (int x = 0; x < n; x++)
      lab[x] -= delta * side[top[x]];
    for (int x = n + 1; x < m; x++)
      if (top[x] == x) lab[x] += delta * side[x];
    return v;
  }
  void expand(int v) {
    int k = open(v, src[v]);
    auto &a = cycle[v];
    for (int i = 0; i < ssize(a); i++) {
      int x = a[i];
      if (i > k) mark(x, 0);
      else if (i % 2) mark(x, 1);
      else side[x] = -1, src[x] = i == k ? src[v]
          : a[i + 1];
    }
  }
  vec<int> path(int x) { // outer -> root
    vec<int> a{x};
    while (match[x] >= 0) {
      int y = top[match[x]];
      a.push_back(y), a.push_back(x = top[src[y]]);
    }
    return a;
  }
  void contract(int u, int v) {
    auto a = path(u), c = path(v);
    int base = -1;
    while (size(a) && size(c) && a.back() == c.back())
      base = a.back(), a.pop_back(), c.pop_back();
    reverse(ALL(a)), a.insert(end(a), ALL(c));
    int b = n + 1; while (top[b] >= 0) b++;
    m = max(m, b + 1), lab[b] = 0;
    match[b] = match[base], a.insert(begin(a), base);
    cycle[b].swap(a), set_top(b, b);
    for (int y = 0; y < m; y++) {
      int z = ranges::min(cycle[b], {},
          [&](int x) { return slack(x, y); });
      endpt[b][y] = endpt[z][y];
      endpt[y][b] = endpt[y][z];
    }
    mark(b, 1);
  }
  void grow(int r) {
    src.assign(N, -1), side.assign(N, 0), mark(r, 1);
    for (;;) {
      int v = adjust();
      if (side[v] < 0) expand(v);
      else if (side[v] > 0) contract(top[src[v]], v);
      else if (match[v] >= 0)
        side[v] = -1, mark(top[match[v]], 1);
      else { // augment to a free vertex or dummy
        auto a = path(top[src[v]]);
        reverse(ALL(a)), a.push_back(v);
        return pair_up(a, size(a));
      }
    }
  }
  pair<T, int> solve() { // {weight, #pairs}
    m = n + 1, top = match = vec<int>(N, -1);
    for (int i = 0; i < m; i++)
      top[i] = i, lab[i] = ranges::max(w[i]);
    for (int i = 0; i < n; i++)
      if (match[i] < 0 && lab[i]) grow(i);
    match.resize(n); T ans = 0; int cnt = 0;
    for (int i = 0; i < n; i++) if (i < match[i])
      ans += w[i][match[i]], cnt++;
    return {ans, cnt};
  }
};
