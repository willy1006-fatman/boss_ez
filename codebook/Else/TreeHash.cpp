u64 seed;
u64 shift(u64 x) { x ^= x << 13; x ^= x >> 7;
  x ^= x << 17; return x; }
u64 dfs(int u, int f) {
  u64 sum = seed;
  for (int i : G[u]) if (i != f)
    sum += shift(dfs(i, u));
  return sum;
}