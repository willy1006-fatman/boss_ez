// needs floating-point Pt (p / d from lines_intersect)
vec<Pt> cut(const vec<Pt>& q, Pt s, Pt e) {
  vec<Pt> res;
  for (int i = 0; i < ssize(q); i++) {
    Pt cur = q[i], v = i ? q[i - 1] : q.back();
    bool side = ori(s, e, cur) < 0;
    if (side != (ori(s, e, v) < 0)) {
      auto [p, d] = lines_intersect({s, e}, {cur, v});
      res.push_back(p / d);
    }
    if (side) res.push_back(cur);
  }
  return res;
}