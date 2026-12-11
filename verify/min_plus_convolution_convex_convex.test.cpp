// verify: convolution/min_plus_convolution_convex_convex
#include "../codebook/Basic/DefaultCode.cpp"
#include "../codebook/Geometry/Basic.cpp"
#include "../codebook/Geometry/MinkowskiSum_Linear.cpp"
// convex a -> CCW polygon (i, a_i) closed by (n-1, H), (0, H); c = lower chain of P + Q
// (edges going right; plus every vertex, for n = m = 1), read at each integer x by exact interpolation (collinear vertices merge)
const ll H = 3e9;
vec<Pt> poly(const vec<ll> &a) { vec<Pt> p; int n = size(a);
  for (int i = 0; i < n; i++) p.emplace_back(i, a[i]);
  p.emplace_back(n - 1, H), p.emplace_back(0, H); return p; }
int main() { cin.tie(nullptr)->sync_with_stdio(false); int n, m; cin >> n >> m; vec<ll> a(n), b(m);
  for (auto &x : a) cin >> x; for (auto &x : b) cin >> x;
  auto s = minkowski(poly(a), poly(b)); int k = size(s); vec<ll> c(n + m - 1, LLONG_MAX);
  for (int i = 0; i < k; i++) { Pt u = s[i], v = s[(i + 1) % k]; ll dx = v.x - u.x; c[u.x] = min(c[u.x], u.y);
    if (dx > 0) for (ll x = u.x; x <= v.x; x++) c[x] = u.y + (v.y - u.y) * (x - u.x) / dx; }
  for (int i = 0; i < n + m - 1; i++) cout << c[i] << " \n"[i + 2 == n + m]; }
