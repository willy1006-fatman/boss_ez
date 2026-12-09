template <class T> T Det(vec<vec<T>> a) { // field
  int n = size(a); T det = 1;
  for (int i = 0; i < n; i++) {
    int p = i;
    while (p < n && a[p][i] == 0) p++;
    if (p == n) return 0;
    if (p != i) swap(a[p], a[i]), det = -det;
    det *= a[i][i];
    const T inv = T(1) / a[i][i];
    for (int j = i + 1; j < n; j++)
      if (T t = a[j][i] * inv; t != 0)
        for (int k = i; k < n; k++)
          a[j][k] -= t * a[i][k];
  }
  return det;
}
