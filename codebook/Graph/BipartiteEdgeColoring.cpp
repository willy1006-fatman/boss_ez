// edges (a, b), 0 <= a < L, 0 <= b < R, multi-edges
// ok; returns colour of each edge in [0, Delta)
vec<int> BipartiteEdgeColoring(int L, int R,
    const vec<pair<int, int>> &E) {
  int m = ssize(E), n = 0;
  vec<int> g(L + R), col(m); // g: vertex -> group
  for (auto [a, b] : E) g[a]++, g[L + b]++;
  int k = ranges::max(g);
  for (int i = 0, s = 0; i < L + R; i++) {
    // group degree sum <= k, so n <= 4m / k + 2
    if (!i || i == L || s + g[i] > k) n++, s = 0;
    s += g[i], g[i] = n - 1;
  }
  auto other = [&](int e, int v) {
    return g[E[e].first] ^ g[L + E[e].second] ^ v; };
  vec adj(n, vec<int>(k, -1)); // adj[v][c]: edge id
  vec<int> mex(n), ord(m); iota(ALL(ord), 0);
  // random order: no adversarial input
  ranges::shuffle(ord, mt19937(random_device{}()));
  for (int e : ord) {
    int u = g[E[e].first], v = other(e, u);
    int c = mex[u], d = mex[v], x = u, end = u;
    if (adj[v][c] < 0) d = c; // c free at v: no flip
    for (int t = d; x >= 0; t ^= c ^ d) { // flip path
      int f = adj[end = x][t]; // from u, d free at u
      swap(adj[x][c], adj[x][d]);
      x = f < 0 ? -1 : other(f, x);
    }
    adj[u][d] = adj[v][d] = e;
    for (int y : {u, v, end}) // any free colour works
      for (int &z = mex[y], t = k;
          t-- && adj[y][z] >= 0;) z = (z + 1) % k;
  }
  for (int v = 0; v < n; v++)
    for (int c = 0; c < k; c++)
      if (adj[v][c] >= 0) col[adj[v][c]] = c;
  return col;
} // O(m) memory; random order keeps paths short
