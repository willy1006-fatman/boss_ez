// verify: geo/sort_points_by_argument
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Geometry/Basic.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n; cin >> n; vec<Pt> p(n); for (auto& q : p) cin >> q.x >> q.y;
  // order: y < 0, then y = 0 & x >= 0 (incl. origin), then y > 0, then y = 0 & x < 0
  auto cls = [](Pt a) { return a.y < 0 ? 0 : a.y == 0 && a.x >= 0 ? 1 : a.y > 0 ? 2 : 3; };
  ranges::stable_sort(p, [&](Pt a, Pt b) { return cls(a) != cls(b) ? cls(a) < cls(b) : cmp(a, b); });
  for (Pt q : p) cout << q.x << ' ' << q.y << '\n'; }
