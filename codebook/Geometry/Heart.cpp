// triangle must be nondegenerate (not collinear)
Pt circenter(Pt p0, Pt p1, Pt p2) {
  // radius = abs(p0 - center)
  Pt b = p2 - p0, c = p1 - p0;
  return p0 +
      perp(b * abs2(c) - c * abs2(b)) / (b ^ c) / 2;
}
Pt incenter(Pt p1, Pt p2, Pt p3) {
  // radius = area / s * 2
  double a = abs(p2 - p3), b = abs(p1 - p3),
      c = abs(p1 - p2);
  return (p1 * a + p2 * b + p3 * c) / (a + b + c);
}
Pt masscenter(Pt p1, Pt p2, Pt p3) 
{ return (p1 + p2 + p3) / 3; }
Pt orthocenter(Pt p1, Pt p2, Pt p3) 
{ return masscenter(p1, p2, p3) * 3
    - circenter(p1, p2, p3) * 2; }