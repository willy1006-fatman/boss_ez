// get edge index: check (0, a), (0, b) first
// then after binary search, check (a, b)
bool point_in_convex(auto &C, Pt p, bool strict = 1) {
  // only works when no three points are collinear
  int a = 1, b = ssize(C) - 1, r = !strict;
  if (ssize(C) == 0) return false;
  if (ssize(C) < 3) return r && btw(C[0], C.back(), p);
  if (ori(C[0], C[a], C[b]) > 0) swap(a, b);
  if (ori(C[0], C[a], p) >= r ||
      ori(C[0], C[b], p) <= -r) return 0;
  while (abs(a - b) > 1) {
    int c = (a + b) / 2;
    (ori(C[0], C[c], p) > 0 ? b : a) = c;
  }
  return ori(C[a], C[b], p) < r;
} // 722991
// -1: out, 0: edge, 1: in
int point_in_poly(vec<Pt> poly, Pt o, int strict) {
  int cnt = 0;
  for (int i = 0; i < ssize(poly); i++) {
    Pt a = poly[i], b = poly[(i + 1) % ssize(poly)];
    if (btw(o, a, b)) return !strict;
    cnt ^= ((o.y < a.y) - o.y + b.y)
        * ori(o, a, b) > 0;
  }
  return cnt ? 1 : -1;
} // 94b56b
// q vs circumcircle of tri(p[0], p[1], p[2])
bool point_in_cc(array<Pt, 3> p, Pt q) {
  i128 det = 0;
  for (int i = 0; i < 3; i++) 
    det += i128(abs2(p[i]) - abs2(q)) *
        ((p[(i + 1) % 3] - q) ^ (p[(i + 2) % 3] - q));
  return det > 0; // in: >0, on: =0, out: <0
} // cc76d3