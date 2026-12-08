// min c: a_n = sum_j c_j a_{n-1-j} (0-based); T: a
// field, e.g. Mint<P>; O(n^2), exact if |a| >= 2|c|
template <class T> vec<T> berlekamp_massey(vec<T> a) {
  int n = size(a), L = 0, m = 1;
  vec<T> C(n + 1), B(C), t; C[0] = B[0] = 1; T b = 1;
  for (int i = 0; i < n; i++, m++) {
    T d = a[i];
    for (int j = 1; j <= L; j++) d += C[j] * a[i - j];
    if (d == 0) continue;
    T k = d / b; t = C;
    for (int j = m; j <= n; j++) C[j] -= k * B[j - m];
    if (2 * L <= i) L = i + 1 - L, B = t, b = d, m = 0;
  }
  C.resize(L + 1), C.erase(begin(C));
  for (T &x : C) x = -x;
  return C;
}
