#include "geo.h"
#include "gh.h"
#include "../build/PointInTriangle_decl.cpp"
// the user-filled pieces, implemented by brute force over the point set S as their comments say
vec<Pt> S;
bool lt(Pt a, Pt b) { return pair(a.x, a.y) < pair(b.x, b.y); }
int under(Pt a, Pt b) { int c = 0; for (Pt p : S) c += lt(a, p) && lt(p, b) && ori(p, a, b) < 0; return c; }
int edge(Pt a, Pt b) { int c = 0; for (Pt p : S) c += lt(a, p) && lt(p, b) && ori(p, a, b) == 0; return c; }
bool check(Pt p) { return ranges::any_of(S, [&](Pt q) { return same(p, q); }); }
int main() {
  for (int t = 0; t < 100000; t++) {
    i64 C = t % 2 ? 4 : 1000; S.clear();
    for (int i = rnd(0, 30); i--; ) { Pt p = rp(C); if (ranges::none_of(S, [&](Pt q) { return same(p, q); })) S.push_back(p); }
    array<Pt, 3> tr{rp(C), rp(C), rp(C)};
    if (t % 3 == 0 && size(S) >= 3) tr = {S[0], S[1], S[2]};
    int want = 0, o = orie(tr[0], tr[1], tr[2]);
    if (o) for (Pt p : S) { int a = orie(tr[0], tr[1], p) * o, b = orie(tr[1], tr[2], p) * o, c = orie(tr[2], tr[0], p) * o; want += a > 0 && b > 0 && c > 0; }
    CHECK(in_tri(tr) == want, << "t=" << t);
  }
  return report();
}
