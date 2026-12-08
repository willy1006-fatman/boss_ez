// need lca, in; afterwards v = all virtual-tree
// vertices in dfs order (v[0] = root); returns
// edges {parent, child}
vec<pii> virtual_tree(vec<int> &v) {
  auto c = [&](int x, int y) { return in[x] < in[y]; };
  sort(ALL(v), c);
  for (int i = 1, m = ssize(v); i < m; i++)
    v.push_back(lca(v[i - 1], v[i]));
  sort(ALL(v), c), v.erase(unique(ALL(v)), end(v));
  vec<pii> res;
  for (int i = 1; i < ssize(v); i++)
    res.emplace_back(lca(v[i - 1], v[i]), v[i]);
  return res;
}
