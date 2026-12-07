double arg(Pt p, Pt q) {
  return atan2(p ^ q, p * q); }
double tri(Pt p, Pt q, double r) { // p, q rel. to O
  Pt d = q - p;
  if (sign(abs2(d)) == 0) return 0;
  double a = (d * p) / abs2(d),
      b = (abs2(p) - r * r) / abs2(d);
  double det = a * a - b;
  if (det <= 0) return arg(p, q) * r * r / 2;
  double s = max(0., -a - sqrt(det)),
      t = min(1., -a + sqrt(det));
  if (t < 0 || 1 <= s) return arg(p, q) * r * r / 2;
  Pt u = p + d * s, v = p + d * t;
  return arg(p, u) * r * r / 2 + (u ^ v) / 2
      + arg(v, q) * r * r / 2;
}
double area_poly_circle(vec<Pt> poly, Pt O, double r) {
  double S = 0; int n = ssize(poly);
  for (int i = 0; i < n; i++)
    S += tri(poly[i] - O, poly[(i + 1) % n] - O, r);
  return fabs(S);
}