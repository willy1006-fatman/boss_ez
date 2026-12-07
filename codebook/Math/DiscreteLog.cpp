// min x >= 0: a^x = b (mod m), -1 if none; m < 3e9
i64 DiscreteLog(i64 a, i64 b, i64 m) {
  i64 k = 1 % m, ans = 0, g, tot = 1;
  a %= m, b %= m;
  while ((g = gcd(a, m)) > 1) {
    if (b == k) return ans;
    if (b % g) return -1;
    b /= g, m /= g, ans++, k = (k * a / g) % m;
  }
  if (b == k) return ans;
  i64 B = sqrtl(m) + 1;
  unordered_map<i64, int> m1;
  for (int i = 0; i < B; i++)
    m1[tot * b % m] = i, tot = tot * a % m;
  i64 cur = k * tot % m;
  for (int i = 1; i <= B; i++, cur = cur * tot % m)
    if (m1.count(cur)) return i * B - m1[cur] + ans;
  return -1;
}
