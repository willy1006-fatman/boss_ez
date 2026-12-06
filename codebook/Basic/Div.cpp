i64 floor(i64 a, i64 b) {
  return a / b - (a < 0 && a % b);
}
i64 ceil(i64 a, i64 b) {
  return a / b + (a > 0 && a % b);
}
a / b <  x -> floor(a, b) + 1 <= x
a / b <= x -> ceil(a, b) <= x
x <  a / b -> x <= ceil(a, b) - 1
x <= a / b -> x <= floor(a, b)