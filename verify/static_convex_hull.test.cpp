// verify: geo/static_convex_hull
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Geometry/Basic.cpp"
#include "../codebook/Geometry/ConvexHull.cpp"
int main() { cin.tie(nullptr)->sync_with_stdio(false); int t; cin >> t;
  while (t--) { int n; cin >> n; vec<Pt> p(n); for (auto& q : p) cin >> q.x >> q.y;
    if (!n) { cout << 0 << '\n'; continue; } // convex_hull needs n >= 1
    auto h = convex_hull(p);
    if (size(h) == 2 && h[0] == h[1]) h.pop_back(); // all points equal: hull returns it twice
    cout << size(h) << '\n'; for (Pt q : h) cout << q.x << ' ' << q.y << '\n'; } }
