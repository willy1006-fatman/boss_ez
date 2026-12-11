#pragma once
// shared by stress/<Section>/<Name>.cpp: include after nothing,
// then the template(s) under test via "../../codebook/..."
#include "../codebook/Basic/DefaultCode.cpp"
inline mt19937_64 rng(7122);
inline i64 rnd(i64 l, i64 r) { // uniform in [l, r]
  return l + i64(rng() % u64(r - l + 1)); }
inline int fails = 0;
#define CHECK(c, ...) ((c) ? void() : [&] { \
  cerr << "FAIL " << __FILE__ << ':' << __LINE__ \
       << "  " #c " " __VA_ARGS__ << '\n'; \
  if (++fails >= 10) exit(1); }())
inline int report() { return fails ? 1 : 0; }
