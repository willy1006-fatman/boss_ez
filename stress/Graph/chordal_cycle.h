#pragma once
// induced cycle from chordal()'s {v, p, w}, written as its comment says:
// BFS shortest p -> w in G - (N[v] \ {p, w}), then v, w, ..., p
inline vec<int> chordal_cycle(const vec<vec<int>> &g, int v, int p, int w) {
  int n = size(g); vec<int> pr(n, -1); pr[v] = v;
  for (int u : g[v]) pr[u] = u;
  pr[p] = p, pr[w] = -1;
  queue<int> q; q.push(p);
  while (pr[w] < 0) {
    assert(!q.empty());  // a path must exist
    int x = q.front(); q.pop();
    for (int y : g[x]) if (pr[y] < 0) pr[y] = x, q.push(y);
  }
  vec<int> c{v};
  for (int x = w; x != p; x = pr[x]) c.push_back(x);
  c.push_back(p);
  return c;
}
