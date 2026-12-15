struct BCC { // 0-based, remember to build
  int n, nbcc; // isolated vertex: no block
  vec<vec<int>> g, tr; // id >= n: bcc
  vec<int> pos, stk, pa2; // stack index, not dfn
  void link(int child, int par) {
    pa2[child] = par;
    tr[child].push_back(par), tr[par].push_back(child);
  }
  int dfs(int v, int p) {
    if (pos[v]) return pos[v];
    stk.push_back(v); int low = pos[v] = size(stk);
    for (int u : g[v]) low = min(low, dfs(u, v));
    if (p >= 0 && low == pos[p]) { // counts edge vp
      int block = n + nbcc++;
      while (ssize(stk) >= pos[v])
        link(stk.back(), block), stk.pop_back();
      link(block, p);
    }
    return low;
  }
  bool is_cut(int x) { return size(tr[x]) > 1; }
  vec<int> bcc(int id) { return tr[id + n]; }
  int bcc_id(int u, int v) { // non-loop edge only
    if (pos[u] < pos[v]) swap(u, v);
    return pa2[u] - n; } // deeper end's parent
  void build() {
    for (int i = 0; i < n; i++) dfs(i, -1); }
  void add_edge(int u, int v) {
    g[u].push_back(v), g[v].push_back(u); }
  void init(int n_) {
    n = n_, nbcc = 0, g.assign(n, {}), stk.clear();
    pos.assign(n, 0), pa2.assign(2 * n, -1);
    tr.assign(2 * n, {}); }
};
