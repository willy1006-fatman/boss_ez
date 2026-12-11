#include "geo.h"
#include "gh.h"
// after the events of direction d, ord is sorted by (d ^ p) asc, then (d * p) desc
void rot_hook(Pt d, int l, int r, const vec<int>& ord, const vec<int>& pos);
#define ROT_HOOK(d, l, r, ord, pos) rot_hook(d, l, r, ord, pos)
#include "../build/RotatingSweepLine_hook.cpp"
vec<Pt> PS; Pt lastd; bool have; vec<int> lastord; int t, hooks;
bool sorted_for(Pt d, const vec<int>& o) {
  for (int i = 0; i + 1 < ssize(o); i++) {
    Pt a = PS[o[i]], b = PS[o[i + 1]]; i64 ka = cr(d, a), kb = cr(d, b);
    if (ka > kb || (ka == kb && d * a < d * b)) return false;
  }
  return true;
}
void rot_hook(Pt d, int l, int r, const vec<int>& ord, const vec<int>& pos) {
  hooks++;
  for (int i = 0; i < ssize(ord); i++) CHECK(pos[ord[i]] == i);
  CHECK(0 <= l && l + 2 <= r && r <= ssize(ord));
  for (int i = l; i + 1 < r; i++) CHECK(cr(d, PS[ord[i + 1]] - PS[ord[i]]) == 0, << "t=" << t); // collinear along d
  if (have && cr(lastd, d) != 0) { // first segment of a new direction: undo it, check the last one
    CHECK(cr(lastd, d) > 0, << "t=" << t); // directions increase
    auto o = ord; reverse(begin(o) + l, begin(o) + r);
    CHECK(sorted_for(lastd, o), << "t=" << t);
  }
  have = true, lastd = d, lastord = ord;
}
int main() {
  for (t = 0; t < 20000; t++) {
    i64 C = t % 2 ? 3 : 1e6; int n = rnd(2, t % 2 ? 12 : 30); PS.clear();
    while (ssize(PS) < n) { Pt p = rp(C); if (ranges::none_of(PS, [&](Pt q) { return same(p, q); })) PS.push_back(p); }
    have = false, hooks = 0; rotating_sweepline(PS);
    CHECK(hooks > 0 && sorted_for(lastd, lastord), << "t=" << t);
  }
  return report();
}
