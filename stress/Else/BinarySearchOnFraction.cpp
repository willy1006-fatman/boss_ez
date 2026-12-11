#include "../common.h"
#include "../../codebook/Else/BinarySearchOnFraction.cpp"
i64 A, B; bool strict; int calls;
bool pred(Q x) { calls++; i128 l = i128(x.p) * B, r = i128(A) * x.q; return strict ? l > r : l >= r; } // x >= A/B
int main() {
  for (int t = 0; t < 20000; t++) {
    i64 N = rnd(1, 40); A = rnd(0, 50), B = rnd(0, 50); strict = t % 2;
    if ((!A && !B) || (strict && !B)) B = 1; // pred(1/0) must hold
    // brute: smallest p/q >= (or >) A/B with 0 <= p, q <= N (1/0 = +inf always qualifies)
    pll best{1, 0};
    for (i64 q = 1; q <= N; q++) for (i64 p = 0; p <= N; p++) if (pred({p, q}) && p * best.ss < best.ff * q) best = {p / gcd(p, q), q / gcd(p, q)};
    calls = 0; Q r = frac_bs(N);
    CHECK(r.p == best.ff && r.q == best.ss, << "N=" << N << " A/B=" << A << '/' << B << " s=" << strict);
  }
  for (int t = 0; t < 20000; t++) { // large N: answer is A/B itself (non-strict)
    i64 N = rnd(1, 1e9); B = rnd(1, N), A = rnd(0, N); strict = 0; i64 g = gcd(A, B);
    calls = 0; Q r = frac_bs(N);
    CHECK(r.p == A / g && r.q == B / g, << A << '/' << B);
    CHECK(calls <= 300, << "calls=" << calls); // O(log N) pred calls
  }
  return report();
}
