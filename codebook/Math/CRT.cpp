pair<i64, i64> CRT(i64 x1, i64 m1, i64 x2, i64 m2) {
  i64 g = gcd(m1, m2);
  if ((x2 - x1) % g) return make_pair(-1, -1);// no sol
  m1 /= g, m2 /= g;
  pair<i64, i64> p = extgcd(m1, m2);
  i64 lcm = m1 * m2 * g;
  i64 res = p.first * (x2 - x1) * m1 + x1;
  // be careful with overflow
  return make_pair((res % lcm + lcm) % lcm, lcm);
}