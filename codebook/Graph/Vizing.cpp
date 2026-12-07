// 0-based, simple graph; returns the colour of each
// edge in [0, Delta]; O(nm) time, O(n Delta) memory
vec<int> Vizing(int n, const vec<pii> &E) {
  vec<int> deg(n + 1), mex(n), fan(n + 1), col(n + 1);
  for (auto [u, v] : E) deg[u]++, deg[v]++;
  int k = ranges::max(deg) + 1; // number of colours
  vec adj(n, vec<int>(k, -1)); // u's neighbour by c
  vec<int> loc(k);
  for (auto [u, v] : E) {
    loc.assign(k, 0); // fan[i] gets col[i] on rotate
    int c = mex[u], d, x = u, end = u, i = 0, m = 0;
    fan[0] = v;
    while (d = mex[v], !loc[d] && adj[u][d] >= 0) {
      v = adj[u][d], loc[d] = ++m;
      col[m] = d, fan[m] = v;
    }
    col[loc[d]] = c; // flip c/d path from u
    for (int t = d; x >= 0; t ^= c ^ d, x = adj[x][t])
      swap(adj[x][t], adj[end = x][t ^ c ^ d]);
    while (adj[fan[i]][d] >= 0) {
      int l = fan[i], r = fan[++i], e = col[i];
      adj[u][e] = l, adj[l][e] = u;
      adj[r][e] = -1, mex[r] = e;
    }
    adj[u][d] = fan[i], adj[fan[i]][d] = u;
    for (int y : {fan[0], u, end}) // any free colour
      for (int &z = mex[y], t = k;
          t-- && adj[y][z] >= 0;) z = (z + 1) % k;
  }
  vec<vec<int>> out(n);
  vec<int> ans(size(E)), at(n);
  for (int i = 0; i < ssize(E); i++)
    out[E[i].first].push_back(i);
  for (int u = 0; u < n; u++) {
    for (int c = 0; c < k; c++)
      if (adj[u][c] >= 0) at[adj[u][c]] = c;
    for (int i : out[u]) ans[i] = at[E[i].second];
  }
  return ans;
}
