// submit: https://atcoder.jp/contests/abc372/tasks/abc372_g
// HPI is integer-only: Ax + By <= C - 1 is tightened to a multiple of g = gcd(A, B) (same lattice points), so the
// line has an integer point (extgcd, 0 <= x0 < B / g, |coords| <= 1e9); bounds x >= 0, y >= 0 keep the area
// positive. Envelope lines from HPI sorted by A / B switch at exact integer thresholds; each piece is a floor_sum
#include "../../codebook/Basic/DefaultCode.cpp"
#include "../../codebook/Geometry/Basic.cpp"
#include "../../codebook/Geometry/HalfPlaneIntersection.cpp"
#include "../../codebook/Math/FloorSum.cpp"
#include "../../codebook/Math/Extgcd.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int t; cin >> t;
  for (int n; t--; ) { cin >> n; vec<array<i64, 3>> L(n); i64 xm = LLONG_MAX; vec<Line> h;
    for (auto &[a, b, c] : L) { cin >> a >> b >> c; i64 g = gcd(a, b); c = (c - 1) / g * g;
      xm = min(xm, c - b >= 0 ? (c - b) / a : -1);
      i64 A = a / g, B = b / g, C = c / g, u = extgcd(A, B).first;
      i64 x0 = i64((i128(u) * C % B + B) % B), y0 = (C - A * x0) / B;
      h.push_back({Pt(x0, y0), Pt(x0 - B, y0 + A)}); }
    if (xm < 1) { cout << "0\n"; continue; }
    auto key = [](const Line &l) { return array{l.a.x, l.a.y, l.b.x, l.b.y}; }; // HPI returns copies of input lines
    map<array<i64, 4>, int> id; for (int i = 0; i < n; i++) id[key(h[i])] = i;
    vec<int> env; vec<Line> all = h; all.push_back({Pt(0, 0), Pt(0, -1)}), all.push_back({Pt(0, 0), Pt(1, 0)});
    for (auto &l : halfplane_intersection(all)) if (auto it = id.find(key(l)); it != end(id)) env.push_back(it->second);
    ranges::sort(env, [&](int i, int j) { return i128(L[i][0]) * L[j][1] < i128(L[j][0]) * L[i][1]; });
    i64 ans = 0, cur = 1;
    for (int k = 0; k < ssize(env) && cur <= xm; k++) { auto [a, b, c] = L[env[k]]; i64 hi = xm;
      if (k + 1 < ssize(env)) { auto [a2, b2, c2] = L[env[k + 1]];
        i128 D = i128(b) * a2 - i128(b2) * a, N = i128(b) * c2 - i128(b2) * c; // D > 0
        i128 th = N >= 0 ? N / D : -((-N + D - 1) / D); hi = min<i128>(hi, th); }
      if (hi >= cur) ans += floor_sum(hi - cur + 1, b, -a, c - a * cur), cur = hi + 1; }
    cout << ans << '\n'; } }
