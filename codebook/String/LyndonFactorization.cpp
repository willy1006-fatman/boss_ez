// partition s = w[0] + w[1] + ... + w[k-1],
// w[0] >= w[1] >= ... >= w[k-1]
// each w[i] strictly smaller than all its suffix
vec<string> duval(const string &s) {
  vec<string> ans;
  for (int n = size(s), i = 0, j, k; i < n; ) {
    for (j = i + 1, k = i; j < n && s[k] <= s[j]; j++)
      k = (s[k] < s[j] ? i : k + 1);
    for (; i <= k; i += j - k)
      // s.substr(l, len)
      ans.push_back(s.substr(i, j - k));
  }
  return ans;
}