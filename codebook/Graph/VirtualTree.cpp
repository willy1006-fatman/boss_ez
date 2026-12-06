// need lca, in, out
vec<pii> virtual_tree(vec<int> &v) {
  auto cmp = [&](int x, int y) {return in[x] < in[y];};
  sort(ALL(v), cmp);
  for (int i = 1, m = ssize(v); i < m; i++)
    v.push_back(lca(v[i - 1], v[i]));
  sort(ALL(v), cmp);
  v.resize(unique(ALL(v)) - v.begin());
  vec<int> stk(1, v[0]);
  vec<pii> res;
  for (int i = 1; i < ssize(v); i++) {
    int x = v[i];
    while (out[stk.back()] < out[x]) stk.pop_back();
    res.emplace_back(stk.back(), x), stk.push_back(x);
  }
  return res;
}