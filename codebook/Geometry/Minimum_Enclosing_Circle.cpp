Cir min_enclosing(vec<Pt> p) {
  shuffle(ALL(p), mt19937(random_device{}()));
  double r = 0.0, E = 1 + eps;
  Pt cent = p[0];
  for (int i = 1; i < ssize(p); i++) {
    if (abs2(cent - p[i]) <= r * E) continue;
    cent = p[i], r = 0.0;
    for (int j = 0; j < i; j++) {
      if (abs2(cent - p[j]) <= r * E) continue;
      cent = (p[i] + p[j]) / 2, r = abs2(p[j] - cent);
      for (int k = 0; k < j; k++) {
        if (abs2(cent - p[k]) <= r * E) continue;
        cent = circenter(p[i], p[j], p[k]);
        r = abs2(p[k] - cent);
      }
    }
  }
  return {cent, sqrt(r)};
}