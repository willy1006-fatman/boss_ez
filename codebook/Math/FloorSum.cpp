// sum_{i<n} floor((a*i+b)/m), O(log(n+m+a+b))
// only works for a, b >= 0!!!
i64 floor_sum(i64 n, i64 m, i64 a, i64 b) {
  i64 ans = 0;
  if (a >= m) ans += (n - 1) * n * (a / m) / 2, a %= m;
  if (b >= m) ans += n * (b / m), b %= m;
  i64 y_max = (a * n + b) / m, x_max = (y_max * m - b);
  if (y_max == 0) return ans;
  ans += (n - (x_max + a - 1) / a) * y_max;
  ans += floor_sum(y_max, a, m, (a - x_max % a) % a);
  return ans;
}