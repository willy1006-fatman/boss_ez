double factor = 100000;
const int base = 1e9; // remember to run ~ 10 times
for (int it = 1; it <= 1000000; it++) {
  // ans: answer, nw: cur value, rnd: mt19937
  if (exp((ans - nw) / factor) * base >= rnd() % base)
    ans = nw;
  factor *= 0.99995;
}