void reorder(vec<Pt> &P) {
  rotate(P.begin(), min_element(ALL(P), [&](Pt a, Pt b)
    { return make_pair(a.y, a.x) < make_pair(b.y, b.x);
  }), P.end());
}
auto minkowski(vec<Pt> P, vec<Pt> Q) {
  // P, Q: convex polygon, CCW order
  reorder(P), reorder(Q); int n = size(P), m = size(Q);
  P.push_back(P[0]), P.push_back(P[1]);
  Q.push_back(Q[0]), Q.push_back(Q[1]);
  vec<Pt> ans;
  for (int i = 0, j = 0; i < n || j < m; ) {
    ans.push_back(P[i] + Q[j]);
    auto val = (P[i + 1] - P[i]) ^ (Q[j + 1] - Q[j]);
    if (val >= 0) i++;
    if (val <= 0) j++;
  }
  return ans;
}