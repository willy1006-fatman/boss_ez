// maximum weight matching (needn't be perfect)
template <typename T>
struct WeightGraph { // 1-based, w >= 0, w = 0 = absent
  struct edge { int u, v; T w; }; int n, nx, tick = 0;
  vec<T> lab; vec<vec<edge>> g;
  vec<int> slack, match, st, pa, S, vis;
  vec<vec<int>> flo, flo_from; queue<int> q;
  WeightGraph(int n_) : n(n_), nx(n * 2), lab(nx + 1),
      g(nx + 1, vec<edge>(nx + 1)), slack(nx + 1),
      flo(nx + 1), flo_from(nx + 1, vec(n + 1, 0)) {
    match = st = pa = S = vis = slack;
    for (int u = 1; u <= n; u++)
      for (int v = 1; v <= n; v++) g[u][v] = {u, v, 0};
  }
  T ed(edge e) {
    return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2; }
  void update_slack(int u, int x, int &s) {
    if (!s || ed(g[u][x]) < ed(g[s][x])) s = u; }
  void set_slack(int x) {
    slack[x] = 0;
    for (int u = 1; u <= n; u++)
      if (g[u][x].w > 0 && st[u] != x && S[st[u]] == 0)
        update_slack(u, x, slack[x]);
  }
  void q_push(int x) {
    if (x <= n) q.push(x);
    else for (int y : flo[x]) q_push(y);
  }
  void set_st(int x, int b) {
    st[x] = b;
    if (x > n) for (int y : flo[x]) set_st(y, b);
  }
  vec<int> split_flo(auto &f, int xr) {
    auto it = find(ALL(f), xr);
    if (auto pr = it - f.begin(); pr % 2 == 1)
      reverse(1 + ALL(f)), it = f.end() - pr;
    vec<int> res(f.begin(), it);
    return f.erase(f.begin(), it), res; }
  void set_match(int u, int v) {
    match[u] = g[u][v].v; if (u <= n) return;
    int xr = flo_from[u][g[u][v].u];
    auto &f = flo[u], z = split_flo(f, xr);
    for (int i = 0; i < ssize(z); i++)
      set_match(z[i], z[i ^ 1]);
    set_match(xr, v); f.insert(f.end(), ALL(z)); }
  void augment(int u, int v) {
    for (;;) {
      int xnv = st[match[u]]; set_match(u, v);
      if (!xnv) return;
      set_match(v = xnv, u = st[pa[xnv]]);
    }
  }
  int lca(int u, int v) {
    for (tick += 2; u || v; swap(u, v)) if (u) {
      if (vis[u] == tick) return u;
      vis[u] = tick; u = st[match[u]];
      if (u) u = st[pa[u]];
    }
    return 0; }
  void add_blossom(int u, int o, int v) {
    int b = int(find(n + 1 + ALL(st), 0) - begin(st));
    lab[b] = 0, S[b] = 0; match[b] = match[o];
    vec<int> f = {o};
    for (int x : {u, v}) {
      for (int y; x != o; x = st[pa[y]])
        f.push_back(x), f.push_back(y = st[match[x]]),
            q_push(y);
      reverse(1 + ALL(f));
    }
    flo[b] = f; set_st(b, b);
    for (int x = 1; x <= nx; x++)
      g[b][x].w = g[x][b].w = 0;
    for (int x = 1; x <= n; x++) flo_from[b][x] = 0;
    for (int xs : flo[b]) {
      for (int x = 1; x <= nx; x++)
        if (!g[b][x].w || ed(g[xs][x]) < ed(g[b][x]))
          g[b][x] = g[xs][x], g[x][b] = g[x][xs];
      for (int x = 1; x <= n; x++)
        if (flo_from[xs][x]) flo_from[b][x] = xs;
    }
    set_slack(b); }
  void expand_blossom(int b) {
    for (int x : flo[b]) set_st(x, x);
    int xr = flo_from[b][g[b][pa[b]].u], xs = -1;
    for (int x : split_flo(flo[b], xr)) {
      if (xs == -1) { xs = x; continue; }
      pa[xs] = g[x][xs].u; S[xs] = 1, S[x] = 0;
      slack[xs] = 0; set_slack(x); q_push(x); xs = -1;
    }
    for (int x : flo[b])
      if (x == xr) S[x] = 1, pa[x] = pa[b];
      else S[x] = -1, set_slack(x);
    st[b] = 0; }
  bool on_edge(const edge &e) {
    if (int u = st[e.u], v = st[e.v]; S[v] == -1) {
      int nu = st[match[v]]; pa[v] = e.u; S[v] = 1;
      slack[v] = slack[nu] = 0; S[nu] = 0; q_push(nu);
    } else if (S[v] == 0) {
      if (int o = lca(u, v)) add_blossom(u, o, v);
      else return augment(u, v), augment(v, u), true;
    }
    return false; }
  bool matching() {
    fill(ALL(S), -1), fill(ALL(slack), 0), q = {};
    for (int x = 1; x <= nx; x++) if (st[x] == x &&
        !match[x]) pa[x] = 0, S[x] = 0, q_push(x);
    if (q.empty()) return false;
    for (;;) {
      while (q.size()) {
        int u = q.front(); q.pop();
        if (S[st[u]] == 1) continue;
        for (int v = 1; v <= n; v++)
          if (g[u][v].w > 0 && st[u] != st[v]) {
            if (ed(g[u][v]) != 0)
              update_slack(u, st[v], slack[st[v]]);
            else if (on_edge(g[u][v])) return true;
          }
      }
      T d = infty<T>;
      for (int b = n + 1; b <= nx; b++) if (st[b] == b
          && S[b] == 1) d = min(d, lab[b] / 2);
      for (int x = 1; x <= nx; x++)
        if (int s = slack[x]; st[x] == x && s
            && S[x] <= 0)
          d = min(d, ed(g[s][x]) / (S[x] + 2));
      for (int u = 1; u <= n; u++)
        if (S[st[u]] == 1) lab[u] += d;
        else if (S[st[u]] == 0) {
          if (lab[u] <= d) return false;
          lab[u] -= d;
        }
      for (int b = n + 1; b <= nx; b++) if (st[b] == b
          && S[b] >= 0) lab[b] += d * (2 - 4 * S[b]);
      for (int x = 1; x <= nx; x++)
        if (int s = slack[x]; st[x] == x &&
            s && st[s] != x && ed(g[s][x]) == 0)
          if (on_edge(g[s][x])) return true;
      for (int b = n + 1; b <= nx; b++)
        if (st[b] == b && S[b] == 1 && lab[b] == 0)
          expand_blossom(b);
    }
  }
  pair<T, int> solve() { // {tot weight, #pairs}
    fill(ALL(match), 0);
    for (int u = 0; u <= n; u++)
      st[u] = u, flo[u].clear();
    T w_max = 0;
    for (int u = 1; u <= n; u++)
      for (int v = 1; v <= n; v++)
        flo_from[u][v] = (u == v ? u : 0),
            w_max = max(w_max, g[u][v].w);
    for (int u = 1; u <= n; u++) lab[u] = w_max;
    int n_matches = 0; T tot_weight = 0;
    while (matching()) ++n_matches;
    for (int u = 1; u <= n; u++)
      if (u > match[u]) tot_weight += g[u][match[u]].w;
    return {tot_weight, n_matches}; }
  void add_edge(int u, int v, T w) {
    g[u][v].w = g[v][u].w = w; }
};
