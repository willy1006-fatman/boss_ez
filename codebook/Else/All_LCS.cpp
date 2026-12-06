void all_lcs(const string& s, const string& t) { // 0b
  vec<int> h(ssize(t));
  iota(ALL(h), 0);
  for (int a = 0; a < ssize(s); a++) {
    int v = -1;
    for (int c = 0; c < ssize(t); c++)
      if (s[a] == t[c] || h[c] < v)
        swap(h[c], v);
    // LCS(s[0, a], t[b, c]) = 
    // c - b + 1 - sum([h[i] >= b] | i <= c)
    // h[i] might become -1 !!
  }
}