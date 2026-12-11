#include "../common.h"
#include "../build/BitsetLCS_bits.cpp"
// printed file split by stress/gen.sh: Bits at top level, the snippet pasted into a function (cin / cout shadowed) vs O(nm) DP
int bitset_lcs(const vec<int> &A, const vec<int> &B, int sigma) {
  stringstream in; ostringstream out;
  in << size(A) << ' ' << size(B) << '\n';
  for (int x : A) in << x << ' ';
  for (int x : B) in << x << ' ';
  int N = size(A) + 1; vec<Bits> p(sigma, Bits(N)); Bits f(N), g(N);
  int n, m; auto &cin = in; auto &cout = out;
#include "../build/BitsetLCS_body.cpp"
  return stoi(out.str());
}
int dp_lcs(const vec<int> &A, const vec<int> &B) {
  int n = size(A), m = size(B); vec d(n + 1, vec<int>(m + 1));
  for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++)
    d[i][j] = A[i - 1] == B[j - 1] ? d[i - 1][j - 1] + 1 : max(d[i - 1][j], d[i][j - 1]);
  return d[n][m];
}
int main() {
  for (int t = 0; t < 3000; t++) {
    int n = t < 2000 ? rnd(0, 70) : rnd(100, 600), m = rnd(0, t < 2000 ? 70 : 600), s = rnd(1, t % 3 ? 4 : 50);
    vec<int> A(n), B(m); for (auto &x : A) x = rnd(0, s - 1); for (auto &x : B) x = rnd(0, s - 1);
    CHECK(bitset_lcs(A, B, s) == dp_lcs(A, B), << "t=" << t << " n=" << n << " m=" << m);
  }
  {  // borrow chain across many words: all-equal strings
    vec<int> A(1000, 0), B(700, 0); CHECK(bitset_lcs(A, B, 1) == 700);
  }
  for (int t = 0; t < 100000; t++) {  // Bits ops vs reference on 3 words; LCS never hits b word = ~0 with borrow-in
    auto w = [] { int k = rnd(0, 3); return k == 0 ? 0 : k == 1 ? ~0ULL : k == 2 ? 1ULL << rnd(0, 63) : u64(rng()); };
    Bits x(191), y(191); x.a = {w(), w(), w()}, y.a = {w(), w(), w()};
    vec<u64> d(3), sh(3); u64 c = 0;
    for (int i = 0; i < 3; i++) { u128 r = u128(x.a[i]) - y.a[i] - c; d[i] = u64(r); c = u64(r >> 64) & 1; }
    for (int i = 0; i < 3; i++) sh[i] = x.a[i] << 1 | (i ? x.a[i - 1] >> 63 : 0);
    CHECK((x - y).a == d, << "t=" << t);
    Bits z = x; z.shiftLeftByOne(); CHECK(z.a == sh);
    for (int o = 0; o < 3; o++) { z = x; o == 0 ? z |= y : o == 1 ? z ^= y : z &= y;
      for (int i = 0; i < 3; i++) CHECK(z.a[i] == (o == 0 ? x.a[i] | y.a[i] : o == 1 ? x.a[i] ^ y.a[i] : x.a[i] & y.a[i])); }
    CHECK(x.count() == popcount(x.a[0]) + popcount(x.a[1]) + popcount(x.a[2]));
  }
  return report();
}
