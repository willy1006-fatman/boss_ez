i64 next_perm(i64 v) { i64 t = v | (v - 1);
  return (t + 1) |
    (((~t & -~t) - 1) >> (__builtin_ctzll(v) + 1)); }