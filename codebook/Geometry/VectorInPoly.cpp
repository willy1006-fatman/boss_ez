// valid if ori(a, b, c) >= 0: strict angle a-b, a-c
bool btwangle(Pt a, Pt b, Pt c, Pt p, int s) {
  return ori(a, b, p) >= s && ori(a, p, c) >= s;
}
// is vector{cur, p} in CCW order prv, cur, nxt
bool inside(Pt prv, Pt cur, Pt nxt, Pt p, int s) {
  if (ori(cur, nxt, prv) >= 0)
    return btwangle(cur, nxt, prv, p, s);
  return !btwangle(cur, prv, nxt, p, !s);
}
// call "inside" not btwangle