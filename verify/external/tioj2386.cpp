// submit: https://tioj.ck.tp.edu.tw/problems/2386 (k-th smallest 2 * triangle area, no 3 collinear)
// When (u, v) swap, ord is sorted by the distance to line uv, so the w with |cross| <= X are contiguous on both
// sides of u, v (binary search); each triangle is counted 3 times. Events are sorted once.
// Fast path: bracket the answer in (lo, hi] from 1e6 random triangles, then ONE sweep counts <= lo, <= hi exactly
// and collects the areas in (lo, hi]; if CL / 3 < k <= CH / 3 (checked exactly) the answer is the right one of
// them, otherwise fall back to binary search with one sweep per step. Correctness never depends on the sample.
#include "../../codebook/Basic/DefaultCode.cpp"
#include "../../codebook/Geometry/Basic.cpp"
#include "../../codebook/Geometry/RotatingSweepLine.cpp"
int n; vec<Pt> p, q; // q[i] = p[ord[i]], kept in sync (no indirection in the binary searches)
template <bool C> void sweep(const auto &e, i64 lo, i64 hi, i64 &CL, i64 &CH, vec<i64> &got) {
  q.resize(n); vec<int> o0(n); iota(ALL(o0), 0);
  ranges::sort(o0, [&](int i, int j) { return pair(p[i].y, p[i].x) < pair(p[j].y, p[j].x); });
  for (int i = 0; i < n; i++) q[i] = p[o0[i]];
  rotating_sweepline(p, e, [&](int u, int v, auto &, auto &at) {
    int l = at[v], r = l + 2; swap(q[l], q[l + 1]); Pt a = p[u], d = p[v] - a;
    auto ar = [&](int t) { return abs(d ^ (q[t] - a)); };
    auto left = [&](i64 X) { int L = 0, H = l; while (L < H) { int m = (L + H) / 2; ar(m) <= X ? H = m : L = m + 1; } return L; };
    auto right = [&](i64 X) { int L = r - 1, H = n - 1; while (L < H) { int m = (L + H + 1) / 2; ar(m) <= X ? L = m : H = m - 1; } return L; };
    int a1 = left(hi), b1 = right(hi); CH += l - a1 + b1 - (r - 1);
    if constexpr (C) { int a0 = left(lo), b0 = right(lo); CL += l - a0 + b0 - (r - 1);
      for (int t = a1; t < a0; t++) got.push_back(ar(t));
      for (int t = b0 + 1; t <= b1; t++) got.push_back(ar(t)); } });
}
int main() { cin.tie(nullptr)->sync_with_stdio(false); i64 k; cin >> n >> k; p.resize(n);
  for (auto &[x, y] : p) cin >> x >> y;
  auto e = rotating_events(p); vec<i64> got;
  i64 mxx = 0, mxy = 0; for (auto a : p) for (auto b : {p[0]}) mxx = max(mxx, abs(a.x - b.x)), mxy = max(mxy, abs(a.y - b.y));
  const i64 INF = 8 * mxx * mxy + 1; // |cross| <= 2 * (2 mxx) * (2 mxy)
  i64 T = i64(n) * (n - 1) * (n - 2) / 6, lo = -1, hi = INF, CL = 0, CH = 0;
  if (T > 3'000'000) { mt19937 rng(7122); int m = 1'000'000; vec<i64> s(m);
    for (auto &x : s) { int i, j, t; do i = rng() % n, j = rng() % n, t = rng() % n; while (i == j || j == t || i == t);
      x = abs((p[j] - p[i]) ^ (p[t] - p[i])); }
    ranges::sort(s); double f = double(k) / T, dl = 6 * sqrt(f * (1 - f) / m) + 1e-6;
    int il = int((f - dl) * m), ih = int((f + dl) * m) + 1;
    lo = il >= 0 ? s[il] - 1 : -1, hi = ih < m ? s[ih] : INF; }
  sweep<1>(e, lo, hi, CL, CH, got);
  if (CL / 3 < k && k <= CH / 3) { auto it = begin(got) + (k - CL / 3 - 1) * 3; nth_element(begin(got), it, end(got));
    return cout << *it << '\n', 0; }
  lo = 0, hi = INF; // fallback
  while (lo < hi) { i64 X = (lo + hi) / 2, c = 0; sweep<0>(e, 0, X, CL, c, got); c / 3 >= k ? hi = X : lo = X + 1; }
  cout << lo << '\n'; }
