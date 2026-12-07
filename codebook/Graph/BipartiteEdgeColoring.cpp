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
  vec<int> ord(m); iota(ALL(ord), 0);
  mt19937 rng(random_device{}()); // random order and
  ranges::shuffle(ord, rng); // random free colours
  for (int e : ord) {
    int u = g[E[e].first], v = other(e, u), c, d;
    do c = rng() % k; while (adj[u][c] >= 0);
    for (d = c; adj[v][d] >= 0;) d = rng() % k;
    for (int t = d, x = u; x >= 0; t ^= c ^ d) {
      int f = adj[x][t]; // flip d/c path from u
      swap(adj[x][c], adj[x][d]);
      x = f < 0 ? -1 : other(f, x);
    }
    adj[u][d] = adj[v][d] = e;
  }
  for (int v = 0; v < n; v++)
    for (int c = 0; c < k; c++)
      if (adj[v][c] >= 0) col[adj[v][c]] = c;
  return col;
} // O(m) memory
