auto convex_hull(vec<Pt> pts) {
  sort(ALL(pts), [&](Pt a, Pt b)
    {return a.x == b.x ? a.y < b.y : a.x < b.x;});
  vec<Pt> ans = {pts[0]};
  for (int t = 0; t < 2; t++, reverse(ALL(pts))) {
    for (int i = 1, m = ssize(ans);
        i < ssize(pts); i++) {
      while (ssize(ans) > m &&
          ori(ans[ssize(ans) - 2], ans.back(),
          pts[i]) <= 0) ans.pop_back();
      ans.push_back(pts[i]);
    }
  }
  if (ssize(ans) > 1) ans.pop_back();
  return ans;
}