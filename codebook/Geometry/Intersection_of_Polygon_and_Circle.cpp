double _area(Pt pa, Pt pb, double r){ 
  if (abs(pa) < abs(pb)) swap(pa, pb);
  if (abs(pb) < eps) return 0;
  double S, h, theta;
  double a = abs(pb), b = abs(pa), c = abs(pb - pa);
  if (c < eps) return 0;
  double cosB = clamp(pb * (pb - pa) / a / c, -1., 1.),
      cosC = clamp((pa * pb) / a / b, -1., 1.);
  double B = acos(cosB), C = acos(cosC);
  if (a > r) {
    S = (C / 2) * r * r;
    h = a * b * sin(C) / c;
    if (h < r && B < PI / 2)
      S -= acos(clamp(h / r, -1., 1.)) * r * r
          - h * sqrt(max(0.0, r * r - h * h));
  } else if (b > r) {
    theta = PI - B
        - asin(clamp(sin(B) / r * a, -1., 1.));
    S = .5 * a * r * sin(theta)
        + (C - theta) / 2 * r * r;
  } else S = 0.5 * sin(C) * a * b;
  return S;
}
double area_poly_circle(vec<Pt> poly, Pt O, double r) {
  double S = 0; int n = size(poly);
  for (int i = 0; i < n; i++)
    S += _area(poly[i] - O, poly[(i + 1) % n] - O, r)
        * ori(O, poly[i], poly[(i + 1) % n]);
  return fabs(S);
}