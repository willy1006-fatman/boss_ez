struct Event {
  Pt d; int u, v;
  bool operator < (const Event &o) {
    return sign(d ^ o.d) > 0; }
};
void rotating_sweepline(vec<Pt> pts) {
  int n = size(pts);
  vec<int> ord(n), pos(n);
  vec<Event> e;
  for (int i = 0; i < n; i++) 
    for (int j = i + 1; j < n; j++)
      e.push_back({ref(pts[i] - pts[j]), i, j});
  sort(ALL(e));
  iota(ALL(ord), 0);
  sort(ALL(ord), [&](int i, int j) {
    return (sign(pts[i].y - pts[j].y) == 0 ?
        pts[i].x < pts[j].x : pts[i].y < pts[j].y); });
  for (int i = 0; i < n; i++) pos[ord[i]] = i;
  auto makeReverse = [](auto v) {
    sort(ALL(v)), v.resize(unique(ALL(v)) - v.begin());
    vec<pii> segs;
    for (int i = 0, j = 0; i < ssize(v); i = j) {
      for (;j < ssize(v) && v[j] - v[i] <= j - i; j++);
      segs.emplace_back(v[i], v[j - 1] + 1 + 1);
    }
    return segs;
  };
  for (int i = 0, j = 0; i < ssize(e); i = j) {
    vec<int> tmp;
    for (; j < ssize(e) && !(e[i] < e[j]); j++)
      tmp.push_back(min(pos[e[j].u], pos[e[j].v]));
    for (auto [l, r] : makeReverse(tmp)) {
      reverse(ord.begin() + l, ord.begin() + r);
      for (int t = l; t < r; t++) pos[ord[t]] = t;
      // update value here
    }
  }
}